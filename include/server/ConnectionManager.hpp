#ifndef CONNECTION_MANAGER_HPP_
#define CONNECTION_MANAGER_HPP_

#include <vector>
#include <unordered_map>
#include "macros.h"
#include "ClientSession.hpp"
#include "Server.hpp"

namespace TeamsServer {
    class ConnectionManager {
        std::vector<int> fds;
        std::unordered_map<int, ClientSession> fdToClientMap; // connection fd to user struct
        std::unordered_map<std::string, ClientSession> clientToFdMap; // connection UUID to user Struct

        bool acceptNewClient();
        bool getClientInput(const int clientFd);
        bool sendToClient(const int clientFd, const std::string &message);
        void removeClient(const int clientFd);
        
        public:
            ConnectionManager() = default;
            ~ConnectionManager() = default;

            std::vector<ClientSession> listen();
            void update(std::vector<ClientSession()>);
    
            class ConnectionManagerFailed : public Server::TeamsServerException {
                public:
                    ConnectionManagerFailed()
                        : Server::TeamsServerException("Unable to start the Teams server") {}
            };
    };
}

#endif /* CONNECTION_MANAGER_HPP_ */
