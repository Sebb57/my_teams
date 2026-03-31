#include "Server.hpp"
#include "macros.h"
#include <cstdlib>
#include <exception>
#include <iostream>

int main(int argc, char **argv)
{
    try {
        TeamsServer::Server server(8080);
        server.run();
    } catch (const TeamsServer::Server::TeamsServerException &exception) {
        std::cerr << exception.what() << std::endl;
        return FAILURE;
    }
    return SUCCESS;
}
