#include "commands/send.hpp"
#include "macros.h"
#include "utils.hpp"

extern "C" {
    #include "logging_server.h"
}

const std::string SendCommand::getName() const {
    return "send";
}

std::string SendCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;
    if (args.size() < 2 || args[0].empty() || args[1].empty())
        return BAD_REQUEST;

    const std::string &receiverUuid = args[0];
    const std::string &body = args[1];

    if (!isValidUuid(receiverUuid))
        return UNKNOWN_USER + receiverUuid;
    if (body.size() > MAX_BODY_LENGTH)
        return BAD_REQUEST;

    auto receiver = ctx.store->findUserByUuid(receiverUuid);
    if (!receiver)
        return UNKNOWN_USER + receiverUuid;

    ctx.store->createMessage(ctx.clientSession->userUuid, receiverUuid, body);
    server_event_private_message_sended(
        ctx.clientSession->userUuid.c_str(),
        receiverUuid.c_str(),
        body.c_str()
    );

    return OK;
}
extern "C" {
    SendCommand *getInstance() {
        return new SendCommand();
    }
}