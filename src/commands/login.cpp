#include "commands/login.hpp"
#include "macros.h"
#include "server/UserRepo.hpp"
#include <iostream>
#include <pqxx/pqxx>

extern "C" {
    #include "logging_server.h"
}

const std::string LoginCommand::getName() const
{
    return "login";
}

std::string LoginCommand::execute(const commandContext &ctx,const std::vector<std::string> &args)
{
    if (ctx.clientSession->isAuthenticated)
        return UNAUTHORIZED;

    if (args.empty() || args[0].empty())
        return BAD_REQUEST;

    const std::string &name = args[0];
    if (name.size() > MAX_NAME_LENGTH)
        return BAD_REQUEST;

    auto *conn = ctx.DBConnection;
    if (!conn)
        return INTERNAL_ERROR;
    try {
        auto existing = UserRepo::findByName(*conn, name);
        User user;

        if (!existing) {
            user = UserRepo::create(*conn, name);
            server_event_user_created(user.uuid.c_str(), user.name.c_str());
        } else {
            user = *existing;
            server_event_user_loaded(user.uuid.c_str(), user.name.c_str());
        }

        UserRepo::setOnline(*conn, user.uuid, true);
        server_event_user_logged_in(user.uuid.c_str());

        ctx.clientSession->userUuid = user.uuid;
        ctx.clientSession->userName = user.name;
        ctx.clientSession->isAuthenticated = true;

        return "200|LOGIN|" + user.uuid + "|" + user.name;

    } catch (const pqxx::unique_violation &) {
        return ALREADY_EXISTS;
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return INTERNAL_ERROR;
    }
}

extern "C" {
    ICommand *getInstance() {
        return new LoginCommand();
    }
}