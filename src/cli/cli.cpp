#include "Cli.hpp"

namespace {
std::string trim(const std::string& str, const std::string& whitespace = " \t")
{
    const auto strBegin = str.find_first_not_of(whitespace);
    if (strBegin == std::string::npos)
        return "";
    const auto strEnd = str.find_last_not_of(whitespace);
    const auto strRange = strEnd - strBegin + 1;
    return str.substr(strBegin, strRange);
}
}

namespace TeamsCli {
TeamsCli::Cli *TeamsCli::Cli::currentInstance = nullptr;
}

void TeamsCli::Cli::run()
{
    while (this->_running) {
        char* input = readline(this->_prompt.c_str());
        if (!input)
            throw CliCreationFailed();
        std::string cmd = trim(input);
        if (!cmd.empty())
            add_history(input);
        std::free(input);
        if (cmd.empty())
            continue;
        auto it = this->commands_.find(cmd);
        if (it != this->commands_.end())
            it->second();
        else
            std::cout << "Unknown command: " << cmd << std::endl;
    }
}
