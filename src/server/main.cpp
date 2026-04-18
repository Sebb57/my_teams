// #include "Database.hpp"
#include "Server.hpp"
// #include "UserRepo.hpp"
#include "macros.h"
#include <iostream>
#include "parser.hpp"
#include <csignal>

static TeamsServer::Server *teamsServer = nullptr;

static void sigHandler(int)
{
    if (teamsServer)
        teamsServer->stop();
}

int main(const int ac, const char * const av[])
{
    TeamsServer::Parser parser;
    signal(SIGINT, sigHandler);

    // try {
    //     Database::init("host=db port=5432 dbname=myteams user=myteams password=myteams");
    //     Database::initSchema("./schema.sql");
    // } catch (const Database::DatabaseException &e) {
    //     std::cerr << e.what() << "\n";
    // }
    if (!parser.parse(ac, av))
        _exit(parser.getReturnValue());
    try {
        TeamsServer::Server server(parser.getPort());
        teamsServer = &server;
        server.run();
    } catch (const TeamsServer::Server::TeamsServerException &exception) {
        std::cerr << exception.what() << std::endl;
        // UserRepo::setAllOffline(Database::get().conn());
        _exit(FAILURE);
    }
    // UserRepo::setAllOffline(Database::get().conn());
    // Database::get().conn().close();
    _exit(SUCCESS);
}
