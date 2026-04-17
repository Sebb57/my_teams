#include "Server.hpp"
#include "ClientSession.hpp"
#include "ConnectionManager.hpp"
#include <sys/socket.h>
#include <unistd.h>
#include "Store.hpp"
#include "macros.h"
#include <fcntl.h>
#include "utils.hpp"
#include <filesystem>
#include <algorithm>
#include <cctype>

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
    this->_running = false;
    this->_commandMap.clear();
    this->_loaders.clear();
    if (this->_listenFd != -1)
        close(this->_listenFd);
}

std::vector<std::string> TeamsServer::Server::parse(std::string &clientInput)
{
    while (!clientInput.empty() && (clientInput.back() == '\r' || clientInput.back() == '\n'))
        clientInput.pop_back();

    std::vector<std::string> tokens;
    std::istringstream ss(clientInput);
    std::string token;
    while (std::getline(ss, token, '|'))
        tokens.push_back(token);
    return tokens;
}

static std::string trim(const std::string &s) {
    auto start = std::find_if_not(s.begin(), s.end(), [](unsigned char c){ return std::isspace(c); });
    auto end = std::find_if_not(s.rbegin(), s.rend(), [](unsigned char c){ return std::isspace(c); }).base();
    if (start >= end) return "";
    return std::string(start, end);
}

void TeamsServer::Server::executeClientCommand(const std::vector<std::string> &parsedInput, commandContext &ctx)
{
    if (parsedInput.empty()) {
        ctx.clientSession->send(BAD_REQUEST);
        return;
    }
    std::string commandName = trim(parsedInput[0]);
    if (commandName == "exit") {
        _exit(0);
        this->_running = false;
    }
    std::transform(commandName.begin(), commandName.end(), commandName.begin(), ::tolower);
    std::vector<std::string> args(parsedInput.begin() + 1, parsedInput.end());

    if (this->_commandMap.find(commandName) == this->_commandMap.end()) {
        ctx.clientSession->send(BAD_REQUEST);
        return;
    }
    ICommand *command = this->_commandMap.at(commandName).get();
    std::string response = command->execute(ctx, args);
    if (!response.empty())
        ctx.clientSession->send(response);

}

void TeamsServer::Server::run()
{
    ConnectionManager manager(this->_listenFd);
    std::vector<ClientSession> data{};
    std::vector<std::string> parsedInput;

    while (this->_running) {        
        data = manager.listen();
        auto allSessions = manager.getAllSessions();
        for (auto &clientCopy : data) {
            ClientSession &client = manager.getClientByFd(clientCopy.fd);
            parsedInput = this->parse(client.input);
            
            Store &store = Store::get();
            commandContext ctx{};
            ctx.store = &store;
            // ctx.DBConnection = &Database::get().conn();
            ctx.clientSession = &client;
            ctx.allSessions = &allSessions;
            
            //test prints
            // std::cout << "user sent: ";
            // std::string tmpMsg = "you sent: ";
            // client.send(tmpMsg);
            // for (auto &elm : parsedInput) {
            //     std::cout << elm << std::endl;
            //     client.send(elm);
            // }
            this->executeClientCommand(parsedInput, ctx);
        }
        manager.update(data);
    }
    return;
}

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
    const std::string entryPointSymbol = "getInstance";
    std::filesystem::path target_path{"./libs/"};

    try {
        for (const auto& entry : std::filesystem::directory_iterator(target_path)) {
            if (std::filesystem::is_regular_file(entry.path())) {
                std::string filePath = entry.path().string();
                if (checkFileExtension(filePath, "so") == false)
                    continue;
                std::string libName = entry.path().stem().string();;
                try {
                    this->_loaders.emplace_back();
                    this->_loaders.back().loadNewLib(filePath);

                    ICommand *cmd = this->_loaders.back().getInstance(entryPointSymbol);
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
