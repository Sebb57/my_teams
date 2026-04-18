#include "commands/login.hpp"
#include "macros.h"

extern "C" {
    #include "logging_server.h"
}

const std::string LoginCommand::getName() const
{
    return "login";
}

std::string LoginCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;
    if (args.empty() || args[0].empty())
        return BAD_REQUEST;

    auto &store = *ctx.store;
    auto existing = store.findUserByName(args[0]);
    User user;

    if (!existing) {
        user = store.createUser(args[0]);
        server_event_user_created(user.uuid.c_str(), user.name.c_str());
    } else {
        user = *existing;
        server_event_user_loaded(user.uuid.c_str(), user.name.c_str());
    }

    store.setOnline(user.uuid, true);
    server_event_user_logged_in(user.uuid.c_str());

    ctx.clientSession->userUuid = user.uuid;
    ctx.clientSession->userName = user.name;
    ctx.clientSession->isAuthenticated = true;

    return "200|LOGIN|" + user.uuid + "|" + user.name;
}

extern "C" {
    ICommand *getInstance() {
        return new LoginCommand();
    }
}