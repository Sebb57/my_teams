#include "commands/subscribed.hpp"
#include "server/TeamRepo.hpp"
#include "server/UserRepo.hpp"
#include "server/utils.hpp"
#include "macros.h"

const std::string SubscribedCommand::getName() const {
    return "subscribed";
}

std::string SubscribedCommand::execute(const commandContext &ctx,
    const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    try {
        if (args.empty() || args[0].empty()) {
            auto teams = TeamRepo::findByUser(
                *ctx.DBConnection,
                ctx.clientSession->userUuid);
            
            for (const auto &t : teams)
                ctx.clientSession->send(
                    "200|TEAM|" + t.uuid + "|" + t.name + "|" + t.description
                );
            return "200|END";
        }

        const std::string &teamUuid = args[0];
        if (!isValidUuid(teamUuid))
            return UNKNOWN_TEAM + teamUuid;

        auto team = TeamRepo::findByUuid(*ctx.DBConnection, teamUuid);
        if (!team)
            return UNKNOWN_TEAM + teamUuid;

        auto users = TeamRepo::findSubscribers(*ctx.DBConnection, teamUuid);
        for (const auto &u : users)
            ctx.clientSession->send(
                "200|USER|" + u.uuid + "|" + u.name + "|" +
                (u.is_online ? "online" : "offline")
            );
        return "200|END";

    } catch (const pqxx::data_exception &) {
        return args.empty() ? INTERNAL_ERROR : UNKNOWN_TEAM + args[0];
    } catch (const std::exception &) {
        return INTERNAL_ERROR;
    }
}

extern "C" SubscribedCommand *getInstance() {
    return new SubscribedCommand();
}