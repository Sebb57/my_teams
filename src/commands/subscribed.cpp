#include "commands/subscribed.hpp"
#include "server/utils.hpp"
#include "macros.h"

const std::string SubscribedCommand::getName() const {
    return "subscribed";
}

std::string SubscribedCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    if (args.empty() || args[0].empty()) {
        for (const auto &t : ctx.store->getTeamsByUser(ctx.clientSession->userUuid))
            ctx.clientSession->send("200|TEAM|" + t.uuid + "|" + t.name + "|" + t.description);
        return END;
    }

    const std::string &teamUuid = args[0];
    if (!isValidUuid(teamUuid))
        return UNKNOWN_TEAM + teamUuid;
    if (!ctx.store->findTeamByUuid(teamUuid))
        return UNKNOWN_TEAM + teamUuid;

    for (const auto &u : ctx.store->getSubscribers(teamUuid))
        ctx.clientSession->send("200|USER|" + u.uuid + "|" + u.name + "|" + (u.is_online ? "online" : "offline"));
    return END;
}

extern "C" SubscribedCommand *getInstance() {
    return new SubscribedCommand();
}