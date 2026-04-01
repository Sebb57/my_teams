#include "Server.hpp"
#include "macros.h"
#include <cstdlib>
#include <exception>
#include <iostream>
#include "parser.hpp"

int main(const int ac, const char * const av[])
{
    TeamsServer::Parser parser;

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
