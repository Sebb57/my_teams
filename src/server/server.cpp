#include "Server.hpp"
#include <exception>
#include <sys/socket.h>
#include <unistd.h>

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
    if (this->_listenFd == -1)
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
