#include "Database.hpp"
#include "Server.hpp"
#include "macros.h"
#include <iostream>
#include "parser.hpp"

int main(const int ac, const char * const av[])
{
    TeamsServer::Parser parser;
    try {
        Database::init("host=localhost port=5432 dbname=myteams user=myteams password=myteams");
        Database::initSchema("./schema.sql");
    } catch (const Database::DatabaseException &e) {
        std::cerr << e.what() << "\n";
    }
    if (!parser.parse(ac, av))
        return parser.getReturnValue();
    try {
        TeamsServer::Server server(parser.getPort());
        server.run();
    } catch (const TeamsServer::Server::TeamsServerException &exception) {
        std::cerr << exception.what() << std::endl;
        return FAILURE;
    }

    return SUCCESS;
}
