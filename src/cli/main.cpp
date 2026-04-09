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

#define CMD_PREFIX "/"

std::string trim(const std::string& str, const std::string& whitespace = " \t")
{
    const auto strBegin = str.find_first_not_of(whitespace);
    if (strBegin == std::string::npos)
        return "";
    const auto strEnd = str.find_last_not_of(whitespace);
    const auto strRange = strEnd - strBegin + 1;
    return str.substr(strBegin, strRange);
}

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

        void run() {
            while (_running) {
                char* input = readline(_prompt.c_str());
                std::string cmd = trim(input);
                if (!cmd.empty())
                    add_history(input);
                std::free(input);
                if (cmd.empty())
                    continue;
                auto it = commands_.find(cmd);
                if (it != commands_.end())
                    it->second();
                else
                    std::cout << "Unknown command: " << cmd << std::endl;
            }
        }
};
TeamsCli::Cli *TeamsCli::Cli::currentInstance = nullptr;
}


int main() {
    TeamsCli::Cli cli;
    cli.run();
    return SUCCESS;
}
