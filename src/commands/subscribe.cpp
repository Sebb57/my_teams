#include "commands/subscribe.hpp"
#include "server/utils.hpp"
#include "macros.h"

extern "C" {
    #include "logging_server.h"
}

const std::string SubscribeCommand::getName() const {
    return "subscribe";
}

std::string SubscribeCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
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

    ctx.store->subscribe(ctx.clientSession->userUuid, teamUuid);
    server_event_user_subscribed(teamUuid.c_str(), ctx.clientSession->userUuid.c_str());

    return "200|SUBSCRIBED|" + ctx.clientSession->userUuid + "|" + teamUuid;
}
extern "C" SubscribeCommand *getInstance() {
    return new SubscribeCommand();
}