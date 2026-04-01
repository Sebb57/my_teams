/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ClientSession.hpp
*/

#ifndef CLIENTSESSION_HPP_
    #define CLIENTSESSION_HPP_

#include <exception>
#include <iostream>
#include "Server.hpp"

namespace TeamsServer {
struct ClientSession {
    int fd;
    bool isAuthenticated = false;
    bool isAdmin = false;
    std::string userUuid;
    std::string input;

    void send(std::string&);

    class SendFail : public TeamsServer::Server::TeamsServerException {
        public:
            SendFail()
                : TeamsServerException("Unable to send the message to user.") {}
    };
};
}

#endif /* CLIENTSESSION_HPP_ */
