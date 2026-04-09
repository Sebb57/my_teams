/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Cli.hpp
*/

#ifndef CLI_HPP_
    #define CLI_HPP_

#include <cstdlib>
#include <cstring>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <readline/history.h>
#include <readline/readline.h>
#include "macros.h"

namespace TeamsCli {
class Cli {
    static Cli *currentInstance;

    std::string _prompt = "myTeams> ";
    std::string _historyFile = ".teamcli_history";
    bool _running = true;
    std::unordered_map<std::string, std::function<void()>> commands_ {
        {cmd("help"), [](){std::cout << "toto" << std::endl;}},
        {cmd("login"), [](){std::cout << "toto" << std::endl;}},
        {cmd("logout"), [this](){this->_running = false; }},
        {cmd("users"), [](){std::cout << "toto" << std::endl;}},
        {cmd("user"), [](){std::cout << "toto" << std::endl;}},
        {cmd("send"), [](){std::cout << "toto" << std::endl;}},
        {cmd("messages"), [](){std::cout << "toto" << std::endl;}},
        {cmd("subscribe"), [](){std::cout << "toto" << std::endl;}},
        {cmd("subscribed"), [](){std::cout << "toto" << std::endl;}},
        {cmd("unsubscribe"), [](){std::cout << "toto" << std::endl;}},
        {cmd("use"), [](){std::cout << "toto" << std::endl;}},
        {cmd("create"), [](){std::cout << "toto" << std::endl;}},
        {cmd("list"), [](){std::cout << "toto" << std::endl;}},
        {cmd("info"), [](){std::cout << "toto" << std::endl;}},
    };

    std::string cmd(const std::string& name) { return std::string(CMD_PREFIX) + name; }
    static char **completionCallback(const char *text, int start, int end) {
        (void)end;
        if (start == 0)
            return rl_completion_matches(text, &Cli::commandGenerator);
        return nullptr;
    }

    static char *commandGenerator(const char *text, int state) {
        static std::vector<std::string> matches;
        static std::size_t index = 0;

        if (state == 0) {
            matches.clear();
            index = 0;
            std::string prefix(text);
            for (const auto &[name, _] : currentInstance->commands_) {
                if (name.rfind(prefix, 0) == 0)
                    matches.push_back(name);
            }
        }
        if (index < matches.size())
            return strdup(matches[index++].c_str());
        return nullptr;
    }

    public:
        Cli() {
            this->currentInstance = this;
            using_history();
            read_history(_historyFile.c_str());
            rl_attempted_completion_function = &Cli::completionCallback;
        }
        ~Cli() { write_history(_historyFile.c_str()); }

        void run();

        class TeamsCliException : public std::exception {
            protected:
                std::string _msg;

            public:
                TeamsCliException(const std::string& msg) : _msg(msg) {}
                virtual const char* what() const noexcept override { return this->_msg.c_str(); }
        };

        class CliCreationFailed : public TeamsCliException {
            public:
                CliCreationFailed()
                    : TeamsCliException("Unable to start the Teams server") {}
        };
};
}

#endif /* CLI_HPP_ */

