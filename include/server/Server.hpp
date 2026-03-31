/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Server.hhp
*/

#ifndef SERVER_HHP_
    #define SERVER_HHP_

#include <iostream>
#include <vector>
#include <unordered_map>
#include <poll.h>
#include "ClientSession.hpp"

namespace TeamsServer {
class Server {
    int _port = -1;
    int _listenFd = -1;
    bool _running = false;
    std::unordered_map<int, ClientSession> _clients;
    
    bool acceptNewClient();
    bool getUserInput(int clientFd);
    bool sendToUser(int clientFd, const std::string &message);
    void removeClient(int clientFd);

    public:
        Server(int port);
        ~Server();

        class TeamsServerException : public std::exception {
            protected:
                std::string _msg;

            public:
                TeamsServerException(const std::string& msg) : _msg(msg) {}
                virtual const char* what() const noexcept override { return this->_msg.c_str(); }
        };

        class ServerCreationFailed : public TeamsServerException {
            public:
                ServerCreationFailed()
                    : TeamsServerException("Unable to start the Teams server") {}
        };
};
}

#endif /* SERVER_HHP_ */
