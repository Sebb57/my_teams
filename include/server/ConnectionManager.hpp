#ifndef CONNECTION_MANAGER_HPP_
#define CONNECTION_MANAGER_HPP_

#include <vector>
#include <unordered_map>
#include "macros.h"
#include "ClientSession.hpp"
#include "Server.hpp"
#include <sys/epoll.h>
#include "Server.hpp"

namespace TeamsServer {
    class ConnectionManager {
        int _sfd = -1;
        int _epfd = -1;
        struct epoll_event _events[MAX_EVENTS];
        struct epoll_event _ev;

        std::vector<int> fds;
        std::unordered_map<int, ClientSession> fdToClientMap; // connection fd to user struct
        std::unordered_map<std::string, ClientSession> clientToFdMap; // connection UUID to user Struct

        bool acceptNewClient();
        bool getClientInput(const int clientFd);
        bool sendToClient(const int clientFd, const std::string &message);
        void removeClient(const int clientFd);

        public:
            ConnectionManager(int);
            ~ConnectionManager() = default;

            std::vector<ClientSession> listen();
            ClientSession& getClientByFd(int fd);
            std::vector<TeamsServer::ClientSession*> getAllSessions();
            void update(std::vector<ClientSession>&);
    
            class ConnectionManagerFailed : public Server::TeamsServerException {
                public:
                    ConnectionManagerFailed()
                        : Server::TeamsServerException("Failed to init connection manager") {}
            };

            class EpollFail : public TeamsServer::Server::TeamsServerException {
                public:
                    EpollFail()
                        : TeamsServerException("Epoll failed.") {}
            };

            class AcceptFail : public TeamsServer::Server::TeamsServerException {
                public:
                    AcceptFail()
                        : TeamsServerException("Accept failed.") {}
            };
    };
}

#endif /* CONNECTION_MANAGER_HPP_ */
