#include "commands/messages.hpp"
#include "macros.h"
#include "utils.hpp"


const std::string MessagesCommand::getName() const {
    return "messages";
}

std::string MessagesCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;
    if (args.empty() || args[0].empty())
        return BAD_REQUEST;

    const std::string &userUuid = args[0];
    if (!isValidUuid(userUuid))
        return UNKNOWN_USER + userUuid;

    auto other = ctx.store->findUserByUuid(userUuid);
    if (!other)
        return UNKNOWN_USER + userUuid;

    for (const auto &msg : ctx.store->getConversation(ctx.clientSession->userUuid, userUuid))
        ctx.clientSession->send("200|MSG|" + msg.sender_uuid + "|" + std::to_string(msg.created_at) + "|" + msg.body);
    return END;
}

extern "C" {
    MessagesCommand *getInstance() {
        return new MessagesCommand();
    }
}