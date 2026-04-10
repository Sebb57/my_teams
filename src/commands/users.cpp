#include "commands/users.hpp"
#include "server/UserRepo.hpp"
#include <iostream>
#include "macros.h"
#include <vector>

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

    auto *conn = ctx.DBConnection;
    if (!conn)
        return INTERNAL_ERROR;
    try {
        std::vector<User> users = UserRepo::findAll(*conn);
        
        for (const auto &user : users) {
            ctx.clientSession->send(
                "200|USER|" +
                user.uuid + "|" +
                user.name + "|" +
                (user.is_online ? "online" : "offline")
            );
        }
        return END;

    } catch (const pqxx::unique_violation &) {
        return ALREADY_EXISTS;
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return INTERNAL_ERROR;
    }
}

extern "C" {
    UsersCommand *getInstance() {
        return new UsersCommand();
    }
}