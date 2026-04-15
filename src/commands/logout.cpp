#include "commands/logout.hpp"
#include "server/UserRepo.hpp"
#include "macros.h"

extern "C" {
    #include "logging_server.h"
}

// we set the User Id to logout in order to check it
// in the next check of Connection Manager iteration to disconnect the user.
std::string Logout::execute(const commandContext &ctx, const std::vector<std::string>& args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    if (!args.empty())
        return BAD_REQUEST;

    const std::string uuid = ctx.clientSession->userUuid;
    const std::string name = ctx.clientSession->userName;

    try {
        UserRepo::setOnline(*ctx.DBConnection, uuid, false);
    } catch (const std::exception &) {

    }
    server_event_user_logged_out(uuid.c_str());
    ctx.clientSession->isAuthenticated = false;
    ctx.clientSession->userUuid = "";
    ctx.clientSession->userName = "";
    ctx.clientSession->teamUuid = "";
    ctx.clientSession->channelUuid = "";
    ctx.clientSession->threadUuid = "";
    return "200|LOGOUT|" + uuid + "|" + name;
}

extern "C" {
    Logout *getInstance() {
        return new Logout();
    }
}
