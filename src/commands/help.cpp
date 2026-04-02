#include "commands/help.hpp"

std::string Help::execute(const commandContext &context, const std::vector<std::string>& args)
{
    return "Help message from the server.";
}

extern "C" {
    Help *getInstance() {
        return new Help();
    }
}