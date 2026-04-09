#include "commands/unsubscribe.hpp"
#include "server/TeamRepo.hpp"
#include "server/utils.hpp"
#include "macros.h"

extern "C" {
    #include "logging_server.h"
}

const std::string UnsubscribeCommand::getName() const {
    return "unsubscribe";
}

std::string UnsubscribeCommand::execute(const commandContext &ctx,
    const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;
    if (args.empty() || args[0].empty())
        return BAD_REQUEST;

    const std::string &teamUuid = args[0];
    if (!isValidUuid(teamUuid))
        return UNKNOWN_TEAM + teamUuid;

    try {
        auto team = TeamRepo::findByUuid(*ctx.DBConnection, teamUuid);
        if (!team)
            return UNKNOWN_TEAM + teamUuid;

        bool removed = TeamRepo::unsubscribe(
            *ctx.DBConnection,
            ctx.clientSession->userUuid,
            teamUuid);
        if (!removed)
            return UNAUTHORIZED;

        server_event_user_unsubscribed(teamUuid.c_str(),
            ctx.clientSession->userUuid.c_str());

        return "200|UNSUBSCRIBED|" + ctx.clientSession->userUuid + "|" + teamUuid;

    } catch (const pqxx::data_exception &) {
        return UNKNOWN_TEAM + teamUuid;
    } catch (const std::exception &) {
        return INTERNAL_ERROR;
    }
}

extern "C" UnsubscribeCommand *getInstance() {
    return new UnsubscribeCommand();
}