/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Parser.hpp
*/

#ifndef PARSER_HPP_
    #define PARSER_HPP_

#include "macros.h"
#include <iostream>
#include <string>

namespace TeamsCli {
class Parser {
    int _returnValue = SUCCESS;
    int _port = -1;
    std::string _ip;

    bool isValidPort(const std::string &value);
    bool isValidIpAddress(const std::string &ipAddress);
public:
    Parser() = default;
    ~Parser() = default;

    bool parse(const int ac, const char * const av[]);
    int getReturnValue() const { return _returnValue; }
    int getPort() const { return this->_port; }
    std::string getIp() const { return this->_ip; }
    void displayHelp(const std::string &programName) const
    {
        std::cout << "Usage: " << programName << " ip port" << std::endl;
        std::cout << "  --help   Display this help message" << std::endl;
        std::cout << "  ip       Ip of the server" << std::endl;
        std::cout << "  port     Port number (1-65535)" << std::endl;
    }
};
}

#endif /* PARSER_HPP_ */
