/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ClientSession.hpp
*/

#ifndef CLIENTSESSION_HPP_
    #define CLIENTSESSION_HPP_

#include <iostream>

struct ClientSession {
    int fd;
    bool isAuthenticated = false;
    bool isAdmin = false;
    std::string userUuid;
};

#endif /* CLIENTSESSION_HPP_ */
