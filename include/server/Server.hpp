/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Server.hhp
*/

#ifndef SERVER_HHP_
    #define SERVER_HHP_

#include <string>
#include <vector>
#include <poll.h>
#include <netinet/in.h>
#include <unordered_map>
#include "DLLoader.hpp"
#include "commands/ICommand.hpp"
#include <memory>


namespace TeamsServer {
class Server {
    int _port = -1;
    int _listenFd = -1;
    bool _running = false;
    struct sockaddr_in servaddr{};
    std::vector<DLLoader<ICommand>> _loaders{};
    std::unordered_map<std::string, std::unique_ptr<ICommand>> _commandMap{};

    void loadCommandLibs();

    public:
        Server(int port);
        ~Server();

        void run();
        void stop() {
            _running = false;
        }
        std::vector<std::string> parse(std::string&);
        void executeClientCommand(const std::vector<std::string> &parsedInput, commandContext &ctx);

        class TeamsServerException : public std::exception {
            protected:
                std::string _msg;

            public:
                TeamsServerException(const std::string& msg) : _msg(msg) {}
                virtual const char* what() const noexcept override { return this->_msg.c_str(); }
        };

        class ServerCreationFailed : public TeamsServerException {
            public:
                ServerCreationFailed()
                    : TeamsServerException("Unable to start the Teams server") {}
        };
};
}

#endif /* SERVER_HHP_ */
