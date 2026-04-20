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
#include <vector>
#include <poll.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <readline/history.h>
#include <readline/readline.h>
#include "macros.h"

extern "C" {
    #include "logging_client.h"
}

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
    std::string _lastCommand;

    static int userStatusFromProtocol(const std::string &status)
    {
        return (status == "1" || status == "online") ? 1 : 0;
    }

    static time_t timestampFromProtocol(const std::string &timestamp)
    {
        return static_cast<time_t>(std::stoll(timestamp));
    }

    std::unordered_map<std::string, std::function<void(const std::string &)>> _commands {
        {cmd("help"), [this](const std::string &) { this->sendLine("help"); }},
        {cmd("login"), [this](const std::string &args) { this->sendLine("login|" + args); }},
        {cmd("logout"), [this](const std::string &) { this->sendLine("logout");}},
        {cmd("exit"), [this](const std::string &) {this->_running = false;}},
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

    std::unordered_map<std::string, std::function<void(const std::vector<std::string> &)>> _loggingsCommands {
        {"LOGIN", [](const std::vector<std::string> &v) {
            if (v.size() >= 4)
                client_event_logged_in(v[2].c_str(), v[3].c_str());
        }},
        {"LOGOUT", [this](const std::vector<std::string> &v) {
            if (v.size() >= 4)
                client_event_logged_out(v[2].c_str(), v[3].c_str());
            this->_running = false;
        }},
        {"EVT|LOGIN", [](const std::vector<std::string> &v) {
            if (v.size() >= 4)
                client_event_logged_in(v[2].c_str(), v[3].c_str());
        }},
        {"EVT|LOGOUT", [](const std::vector<std::string> &v) {
            if (v.size() >= 4)
                client_event_logged_out(v[2].c_str(), v[3].c_str());
        }},
        {"EVT|MSG_RECEIVED", [](const std::vector<std::string> &v) {
            if (v.size() >= 4)
                client_event_private_message_received(v[2].c_str(), v[3].c_str());
        }},
        {"EVT|THREAD_REPLY_RECEIVED", [](const std::vector<std::string> &v) {
            if (v.size() >= 6)
                client_event_thread_reply_received(v[2].c_str(), v[3].c_str(), v[4].c_str(), v[5].c_str());
        }},
        {"EVT|TEAM_CREATED", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_event_team_created(v[2].c_str(), v[3].c_str(), v[4].c_str());
        }},
        {"EVT|CHANNEL_CREATED", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_event_channel_created(v[2].c_str(), v[3].c_str(), v[4].c_str());
        }},
        {"EVT|THREAD_CREATED", [](const std::vector<std::string> &v) {
            if (v.size() >= 7)
                client_event_thread_created(v[2].c_str(), v[3].c_str(),
                    timestampFromProtocol(v[4]), v[5].c_str(), v[6].c_str());
        }},
        {"USER_LIST", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_print_users(v[2].c_str(), v[3].c_str(), userStatusFromProtocol(v[4]));
        }},
        {"TEAM_LIST", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_print_teams(v[2].c_str(), v[3].c_str(), v[4].c_str());
        }},
        {"CHANNEL_LIST", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_team_print_channels(v[2].c_str(), v[3].c_str(), v[4].c_str());
        }},
        {"THREAD_LIST", [](const std::vector<std::string> &v) {
            if (v.size() >= 7)
                client_channel_print_threads(v[2].c_str(), v[3].c_str(),
                    timestampFromProtocol(v[4]), v[5].c_str(), v[6].c_str());
        }},
        {"REPLY_LIST", [](const std::vector<std::string> &v) {
            if (v.size() >= 6)
                client_thread_print_replies(v[2].c_str(), v[3].c_str(),
                    timestampFromProtocol(v[4]), v[5].c_str());
        }},
        {"MSG", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_private_message_print_messages(v[2].c_str(),
                    timestampFromProtocol(v[3]), v[4].c_str());
        }},
        {"UNKNOWN_TEAM", [](const std::vector<std::string> &v) {
            if (v.size() >= 3)
                client_error_unknown_team(v[2].c_str());
        }},
        {"UNKNOWN_CHANNEL", [](const std::vector<std::string> &v) {
            if (v.size() >= 3)
                client_error_unknown_channel(v[2].c_str());
        }},
        {"UNKNOWN_THREAD", [](const std::vector<std::string> &v) {
            if (v.size() >= 3)
                client_error_unknown_thread(v[2].c_str());
        }},
        {"UNKNOWN_USER", [](const std::vector<std::string> &v) {
            if (v.size() >= 3)
                client_error_unknown_user(v[2].c_str());
        }},
        {"UNAUTHORIZED", [](const std::vector<std::string> &) {
            client_error_unauthorized();
        }},
        {"ALREADY_EXISTS", [](const std::vector<std::string> &) {
            client_error_already_exist();
        }},
        {"USER", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_print_user(v[2].c_str(), v[3].c_str(), userStatusFromProtocol(v[4]));
        }},
        {"TEAM", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_print_team(v[2].c_str(), v[3].c_str(), v[4].c_str());
        }},
        {"CHANNEL", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_print_channel(v[2].c_str(), v[3].c_str(), v[4].c_str());
        }},
        {"THREAD", [](const std::vector<std::string> &v) {
            if (v.size() >= 7)
                client_print_thread(v[2].c_str(), v[3].c_str(),
                    timestampFromProtocol(v[4]), v[5].c_str(), v[6].c_str());
        }},
        {"TEAM_CREATED", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_print_team_created(v[2].c_str(), v[3].c_str(), v[4].c_str());
        }},
        {"CHANNEL_CREATED", [](const std::vector<std::string> &v) {
            if (v.size() >= 5)
                client_print_channel_created(v[2].c_str(), v[3].c_str(), v[4].c_str());
        }},
        {"THREAD_CREATED", [](const std::vector<std::string> &v) {
            if (v.size() >= 7)
                client_print_thread_created(v[2].c_str(), v[3].c_str(),
                    timestampFromProtocol(v[4]), v[5].c_str(), v[6].c_str());
        }},
        {"REPLY_CREATED", [](const std::vector<std::string> &v) {
            if (v.size() >= 6)
                client_print_reply_created(v[2].c_str(), v[3].c_str(),
                    timestampFromProtocol(v[4]), v[5].c_str());
        }},
        {"SUBSCRIBED", [](const std::vector<std::string> &v) {
            if (v.size() >= 4)
                client_print_subscribed(v[2].c_str(), v[3].c_str());
        }},
        {"UNSUBSCRIBED", [](const std::vector<std::string> &v) {
            if (v.size() >= 4)
                client_print_unsubscribed(v[2].c_str(), v[3].c_str());
        }},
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
    void parseServerLine(const std::string &line);
    std::string getLoggingCommandKey(const std::vector<std::string> &parts) const;
    bool shouldIgnoreServerLine(const std::vector<std::string> &parts) const;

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
