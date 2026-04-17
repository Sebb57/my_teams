#include "commands/user.hpp"
#include "server/UserRepo.hpp"
#include <iostream>
#include "macros.h"
#include "utils.hpp"
#include <vector>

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
    auto *conn = ctx.DBConnection;
    if (!conn)
        return INTERNAL_ERROR;
    try {
        auto existing = UserRepo::findByUuid(*conn, uuid);
        User user;

        if (!existing)
            return UNKNOWN_USER + uuid;
        else {
            user = *existing;
            return "200|USER|" + user.uuid + "|" + user.name + "|" + (user.is_online ? "online" : "offline");
        }        
    } catch (const pqxx::data_exception &) {
        return UNKNOWN_USER + uuid;
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return INTERNAL_ERROR;
    }
}

extern "C" {
    UserCommand *getInstance() {
        return new UserCommand();
    }
}