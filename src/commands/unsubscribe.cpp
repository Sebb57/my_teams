#include "commands/unsubscribe.hpp"
#include "server/utils.hpp"
#include "macros.h"

extern "C" {
    #include "logging_server.h"
}

const std::string UnsubscribeCommand::getName() const {
    return "unsubscribe";
}

std::string UnsubscribeCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;
    if (args.empty() || args[0].empty())
        return BAD_REQUEST;

    const std::string &teamUuid = args[0];
    if (!isValidUuid(teamUuid))
        return UNKNOWN_TEAM + teamUuid;

    if (!ctx.store->findTeamByUuid(teamUuid))
        return UNKNOWN_TEAM + teamUuid;
    if (!ctx.store->isSubscribed(ctx.clientSession->userUuid, teamUuid))
        return UNAUTHORIZED;

    ctx.store->unsubscribe(ctx.clientSession->userUuid, teamUuid);
    server_event_user_unsubscribed(teamUuid.c_str(), ctx.clientSession->userUuid.c_str());

    return "200|UNSUBSCRIBED|" + ctx.clientSession->userUuid + "|" + teamUuid;
}
extern "C" UnsubscribeCommand *getInstance() {
    return new UnsubscribeCommand();
}