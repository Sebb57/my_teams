#include "Server.hpp"
#include "ConnectionManager.hpp"
#include <exception>
#include <sys/socket.h>
#include <tuple>
#include <unistd.h>
#include "macros.h"

int create_socket()
{
    int domain = AF_INET;
    int type = SOCK_STREAM;
    int protocol = 0;

    return socket(domain, type, protocol);
}

TeamsServer::Server::Server(int port) : _port(port)
{
    this->_listenFd = create_socket();
    this->servaddr.sin_family = AF_INET;
    this->servaddr.sin_addr.s_addr = INADDR_ANY;
    this->servaddr.sin_port = htons(port);

    if (this->_listenFd == -1)
        throw TeamsServer::Server::ServerCreationFailed();
    if (bind(this->_listenFd, (struct sockaddr*)&this->servaddr, sizeof(this->servaddr)) == -1)
        throw TeamsServer::Server::ServerCreationFailed();
    if (listen(this->_listenFd, MAX_EVENTS) == -1)
        throw TeamsServer::Server::ServerCreationFailed();
    this->_running = true;
}

TeamsServer::Server::~Server()
{
    if (!this->_running)
        return;
    this->_running = false;
    close(this->_listenFd);
}

std::vector<std::string> TeamsServer::Server::parse(std::vector<ClientSession> &data)
{
    return {};
}

void TeamsServer::Server::run()
{
    ConnectionManager manager(this->_listenFd);
    std::vector<ClientSession> data{};
    std::vector<std::string> parsedInput;

    while (this->_running) {        
        data = manager.listen();
        for (auto client = data.back(); !data.empty(); data.pop_back()) {
            std::cout << "toto" << std::endl;
            parsedInput = this->parse(data);
            client.send(client.input);
            // client.send(commands[parsedInput[0]]); // tres probablement a changer
        }
        manager.update(data);
    }
}
