#include "commands/messages.hpp"
#include "macros.h"
#include "server/UserRepo.hpp"
#include "server/MessageRepo.hpp"
#include "utils.hpp"



const std::string MessagesCommand::getName() const {
    return "messages";
}

std::string MessagesCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    if (args.size() < 1 || args[0].empty())
        return BAD_REQUEST;

    const std::string &userUuid = args[0];

    if (!isValidUuid(userUuid))
        return UNKNOWN_USER + userUuid;
    try {
        auto other = UserRepo::findByUuid(*ctx.DBConnection, userUuid);

        if (!other)
            return UNKNOWN_USER + userUuid;

        auto messages = MessageRepo::findConversation(
            *ctx.DBConnection,
            ctx.clientSession->userUuid,
            userUuid
        );

        for (const auto &msg : messages) {
            ctx.clientSession->send(
                "200|MSG|" +
                msg.sender_uuid + "|" +
                std::to_string(msg.created_at) + "|" +
                msg.body
            );
        }
        return END;

    } catch (const std::exception &) {
        return INTERNAL_ERROR;
    }
}

extern "C" {
    MessagesCommand *getInstance() {
        return new MessagesCommand();
    }
}