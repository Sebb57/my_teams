#include "commands/users.hpp"
#include "macros.h"
#include "server/Store.hpp"

const std::string UsersCommand::getName() const
{
    return "users";
}

std::string UsersCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;
    if (!args.empty())
        return BAD_REQUEST;

    for (const auto &u : ctx.store->getAllUsers())
        ctx.clientSession->send("200|USER|" + u.uuid + "|" + u.name + "|" +
            (u.is_online ? "online" : "offline"));
    return END;
}

extern "C" {
    UsersCommand *getInstance() {
        return new UsersCommand();
    }
}