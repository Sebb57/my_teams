#include "Server.hpp"
#include "ConnectionManager.hpp"
#include <exception>
#include <sys/socket.h>
#include <tuple>
#include <unistd.h>
#include "macros.h"
#include <fcntl.h>
#include "utils.hpp"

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

std::vector<std::string> TeamsServer::Server::parse(std::string &clientInput)
{
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    std::string delimiter = " ";

    while ((pos = clientInput.find(delimiter)) != std::string::npos) {
        token = clientInput.substr(0, pos);
        tokens.push_back(token);
        clientInput.erase(0, pos + delimiter.length());
    }
    tokens.push_back(clientInput);
    return tokens;
}

void TeamsServer::Server::run()
{
    ConnectionManager manager(this->_listenFd);
    std::vector<ClientSession> data{};
    std::vector<std::string> parsedInput;

    while (this->_running) {        
        data = manager.listen();
        for (auto &client : data) {
            parsedInput = this->parse(client.input);

            //test prints
            std::cout << "user sent: ";
            std::string tmpMsg = "you sent: ";
            client.send(tmpMsg);
            for (auto &elm : parsedInput) {
                std::cout << elm << std::endl;
                client.send(elm);
            }
            //test prints
            // client.send(commands[parsedInput[0]]); // tres probablement a changer
        }
        manager.update(data);
    }
    return;
}
