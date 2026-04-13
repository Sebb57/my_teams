#include "parser.hpp"

bool TeamsServer::Parser::isValidPort(const std::string &value)
{
    char *end = nullptr;
    long port = -1;

    if (value.empty())
        return false;
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] < '0' || value[i] > '9')
            return false;
    }
    port = std::strtol(value.c_str(), &end, 10);
    if (end == nullptr || *end != '\0')
        return false;
    if (port < 1 || port > 65535)
        return false;
    this->_port = (int)port;
    return true;
}

bool TeamsServer::Parser::parse(const int ac, const char * const av[])
{
    if (ac != 2) {
        std::cerr << "Error: invalid number of arguments" << std::endl;
        this->displayHelp(av[0]);
        this->_returnValue = FAILURE;
        return false;
    }
    const std::string arg(av[1]);
    if (arg == "--help") {
        this->displayHelp(av[0]);
        this->_returnValue = SUCCESS;
        return false;
    }
    if (!this->isValidPort(arg)) {
        std::cerr << "Error: invalid port: " << arg << std::endl;
        this->_returnValue = FAILURE;
        return false;
    }
    this->_returnValue = SUCCESS;
    return true;
}

