#include "../../include/server/Server.hpp"
#include "../../include/macros.h"
#include <cstdlib>
#include <exception>
#include <iostream>

int main(int argc, char **argv)
{
    Server server;

    if (!server.start(8080))
        return FAILURE;
    try {
        server.run();
    } catch (const std::exception &exception) {
        std::cerr << exception.what() << std::endl;
        return FAILURE;
    }
    return SUCCESS;
}
