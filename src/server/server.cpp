#include "Server.hpp"
#include "ConnectionManager.hpp"
#include <exception>
#include <sys/socket.h>
#include <tuple>
#include <unistd.h>
#include "macros.h"
#include <fcntl.h>

int create_socket()
{
    int domain = AF_INET;
    int type = SOCK_STREAM;
    int protocol = 0;

    return socket(domain, type, protocol);
}

static int set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);

    if (flags == -1)
        return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

TeamsServer::Server::Server(int port) : _port(port)
{
    this->_listenFd = create_socket();

    if (this->_listenFd == -1)
        throw TeamsServer::Server::ServerCreationFailed();
    if (set_nonblocking(this->_listenFd) == -1)
        throw TeamsServer::Server::ServerCreationFailed();

    int opt = 1;
    setsockopt(this->_listenFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    this->servaddr.sin_family = AF_INET;
    this->servaddr.sin_addr.s_addr = INADDR_ANY;
    this->servaddr.sin_port = htons(port);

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
        for (auto &client : data) {
            parsedInput = this->parse(data);
            std::cout << "user sent: " << client.input << std::endl;
            std::string tmpMsg = "you sent: " + client.input;
            client.send(tmpMsg);
            // client.send(commands[parsedInput[0]]); // tres probablement a changer
        }
        manager.update(data);
    }
    return;
}
