/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Cli.hpp
*/

#ifndef CLI_HPP_
    #define CLI_HPP_

#include <exception>
#include <functional>
#include <string>
#include <unordered_map>
#include <poll.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <readline/history.h>
#include <readline/readline.h>
#include "macros.h"

namespace TeamsCli {
class Cli {
    static Cli *currentInstance;

    std::string _prompt = "myTeams> ";
    std::string _historyFile = ".teamcli_history";
    bool _running = true;

    std::string _ip;
    int _port;
    int _sock = -1;
    std::string _recvBuffer;

    std::unordered_map<std::string, std::function<void(const std::string &)>> commands_ {
        {cmd("help"), [this](const std::string &) { this->sendLine("help"); }},
        {cmd("login"), [this](const std::string &args) { this->sendLine("login|" + args); }},
        {cmd("logout"), [this](const std::string &) {
            this->sendLine("logout");
            this->_running = false;
        }},
        {cmd("users"), [this](const std::string &) { this->sendLine("users"); }},
        {cmd("user"), [this](const std::string &args) { this->sendLine("user|" + args); }},
        {cmd("send"), [this](const std::string &args) { this->sendLine("send|" + args); }},
        {cmd("messages"), [this](const std::string &args) { this->sendLine("messages|" + args); }},
        {cmd("subscribe"), [this](const std::string &args) { this->sendLine("subscribe|" + args); }},
        {cmd("subscribed"), [this](const std::string &args) { this->sendLine("subscribed|" + args); }},
        {cmd("unsubscribe"), [this](const std::string &args) { this->sendLine("unsubscribe|" + args); }},
        {cmd("use"), [this](const std::string &args) { this->sendLine("use|" + args); }},
        {cmd("create"), [this](const std::string &args) { this->sendLine("create|" + args); }},
        {cmd("list"), [this](const std::string &) { this->sendLine("list"); }},
        {cmd("info"), [this](const std::string &) { this->sendLine("info"); }},
    };

    std::string cmd(const std::string& name) { return std::string(CMD_PREFIX) + name; }
    static char **completionCallback(const char *text, int start, int end);
    static char *commandGenerator(const char *text, int state);
    static void lineCallback(char *line);
    void connectToServer();
    void handleLine(const std::string &line);
    void receiveFromServer();
    void sendLine(const std::string &line);
    void printServerLine(const std::string &line);

public:
    Cli(const std::string &ip, int port);
    ~Cli();

    void run();

    class TeamsCliException : public std::exception {
        protected:
            std::string _msg;

        public:
            TeamsCliException(const std::string& msg) : _msg(msg) {}
            const char* what() const noexcept override { return this->_msg.c_str(); }
    };

    class CliCreationFailed : public TeamsCliException {
        public:
            CliCreationFailed(const std::string &msg)
                : TeamsCliException(msg) {}
    };
};

}

#endif
