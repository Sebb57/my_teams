#include "commands/user.hpp"
#include "macros.h"
#include "server/Store.hpp"
#include "utils.hpp"

const std::string UserCommand::getName() const
{
    return "user";
}

std::string UserCommand::execute(const commandContext &ctx, const std::vector<std::string> &args)
{
    if (!ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;
    if (args.empty() || args[0].empty())
        return BAD_REQUEST;

    const std::string &uuid = args[0];
    if (!isValidUuid(uuid))
        return UNKNOWN_USER + uuid;

    auto user = ctx.store->findUserByUuid(uuid);
    if (!user)
        return UNKNOWN_USER + uuid;
    return "200|USER|" + user->uuid + "|" + user->name + "|" +
           (user->is_online ? "online" : "offline");
}

extern "C" {
    UserCommand *getInstance() {
        return new UserCommand();
    }
}