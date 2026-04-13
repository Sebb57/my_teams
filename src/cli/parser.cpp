#include "Parser.hpp"
#include <arpa/inet.h>

bool TeamsCli::Parser::isValidPort(const std::string &value)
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

bool TeamsCli::Parser::isValidIpAddress(const std::string &ipAddress)
{
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ipAddress.c_str(), &(sa.sin_addr));
    this->_ip = ipAddress;
    return result != 0;
}


bool TeamsCli::Parser::parse(const int ac, const char * const av[])
{
    if (ac >= 4 || ac == 1) {
        std::cerr << "Error: invalid number of arguments" << std::endl;
        this->displayHelp(av[0]);
        this->_returnValue = FAILURE;
        return false;
    }
    const std::string FirstArg(av[1]);
    if (ac == 2) {
        if (FirstArg == "--help") {
            this->displayHelp(av[0]);
            this->_returnValue = SUCCESS;
            return false;
        } else {
            std::cerr << "Error: invalid number of arguments" << std::endl;
            this->displayHelp(av[0]);
            this->_returnValue = FAILURE;
            return false;
        }
    }
    if (!this->isValidIpAddress(FirstArg)) {
        std::cerr << "Error: invalid ip adress: " << FirstArg << std::endl;
        this->_returnValue = FAILURE;
        return false;
    }
    const std::string SecondArg(av[2]);
    if (!this->isValidPort(SecondArg)) {
        std::cerr << "Error: invalid port: " << FirstArg << std::endl;
        this->_returnValue = FAILURE;
        return false;
    } 
    this->_returnValue = SUCCESS;
    return true;
}

