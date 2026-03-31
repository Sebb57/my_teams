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

class Server {
    int port = -1;
    int _listenFd = -1;
    bool _running = false;
    std::vector<struct pollfd> _pollFds;
    std::unordered_map<int, ClientSession> _clients;
    
    bool acceptNewClient();
    bool getUserInput(int clientFd);
    bool sendToUser(int clientFd, const std::string &message);
    void removeClient(int clientFd);

    public:
        Server() = default;
        ~Server() {stop();}

        bool start(int port);
        void run();
        void stop();

};

#endif /* SERVER_HHP_ */
