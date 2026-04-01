/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** parser.hpp
*/

#ifndef PARSER_HPP_
    #define PARSER_HPP_

#include "macros.h"
#include <iostream>
#include <string>

namespace TeamsServer {
class Parser {
    int _returnValue = SUCCESS;
    int _port = -1;

    bool isValidPort(const std::string &value);

public:
    Parser() = default;
    ~Parser() = default;

    bool parse(const int ac, const char * const av[]);
    int getReturnValue() const { return _returnValue; }
    int getPort() const { return _port; }
    void displayHelp(const std::string &programName) const
    {
        std::cout << "Usage: " << programName << " [--help|port]" << std::endl;
        std::cout << "  --help   Display this help message" << std::endl;
        std::cout << "  port     Port number (1-65535)" << std::endl;
    }
};
}

#endif /* PARSER_HPP_ */
