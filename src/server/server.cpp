#include "../../include/server/Server.hpp"
 #include <sys/socket.h>
#include <unistd.h>

int create_socket()
{
    int domain = AF_INET;
    int type = SOCK_STREAM;
    int protocol = 0;

    return socket(domain, type, protocol);
}

bool Server::start(int port)
{
    this->_listenFd = create_socket();
    if (this->_listenFd == -1)
        return false;
    this->_running = true;
    return true;
}

void Server::stop()
{
    if (!this->_running)
        return;
    this->_running = false;
    close(this->_listenFd);
}

void Server::run()
{
    std::cout << "running" << std::endl;
}
