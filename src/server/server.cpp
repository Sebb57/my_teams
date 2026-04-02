#include "Server.hpp"
#include "ConnectionManager.hpp"
#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include "macros.h"
#include <fcntl.h>
#include "utils.hpp"
#include "server/DLLoader.hpp"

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

    try {
        this->loadCommandLibs();
    } catch(const TeamsServer::Server::ServerCreationFailed& e) {
        throw TeamsServer::Server::TeamsServerException("Failed to load lib");
    }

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

#include <iostream>
#include <filesystem>

static bool checkFileExtension(const std::string& filename, const std::string& extension)
{
    size_t dotPosition = filename.find_last_of('.');
    if (dotPosition != std::string::npos) {
        return filename.substr(dotPosition + 1) == extension;
    }
    return false;
}

void TeamsServer::Server::loadCommandLibs()
{
    DLLoader libLoader = DLLoader<ICommand>();
    const std::string entryPointSymbol = "getInstance";
    std::filesystem::path target_path{"./libs/"};

    try {
        for (const auto& entry : std::filesystem::directory_iterator(target_path)) {
            if (std::filesystem::is_regular_file(entry.path())) {
                std::string filePath = entry.path().string();
                if (checkFileExtension(filePath, "so") == false)
                    continue;
                libLoader.loadNewLib(filePath);
                std::string libName = entry.path().stem().string();;
                try {
                    ICommand *cmd = libLoader.getInstance(entryPointSymbol);
                    this->_commandMap[libName] = std::unique_ptr<ICommand>(cmd);
                } catch (std::runtime_error) {
                    continue;
                }
            }
        }
    } catch (const std::filesystem::filesystem_error& ex) {
        throw TeamsServer::Server::ServerCreationFailed();
    } catch (const TeamsServer::Server::ServerCreationFailed &e) {
        throw TeamsServer::Server::ServerCreationFailed();
    }
    // std::cout << "map size = " << this->_commandMap.size() << std::endl;
}
