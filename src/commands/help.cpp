#include "commands/help.hpp"

void Help::execute(commandContext &context, const std::vector<std::string>& args)
{
    // USAGE: ./myteams_cli ip port- + x
    // ip is the server ip address on which the server socket listens
    // port is the port number on which the server socket listens
}

extern "C" {
    Help *getInstance() {
        return new Help();
    }
}