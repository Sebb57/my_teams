/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ClientSession.hpp
*/

#ifndef CLIENTSESSION_HPP_
    #define CLIENTSESSION_HPP_

#include <iostream>

namespace TeamsServer {
struct ClientSession {
    int fd;
    bool isAuthenticated = false;
    bool isAdmin = false;
    std::string userUuid;
    std::string input;

    void send(std::string&);
};
}

#endif /* CLIENTSESSION_HPP_ */
