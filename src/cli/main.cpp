#include "Cli.hpp"
#include "Parser.hpp"

int main(const int ac, const char * const av[])
{
    TeamsCli::Parser parser;

    if (!parser.parse(ac, av))
        return parser.getReturnValue();
    try {
        std::cout << parser.getPort() << parser.getIp() << std::endl;
        TeamsCli::Cli cli;
        cli.run();
    } catch (const TeamsCli::Cli::TeamsCliException &exception) {
        std::cerr << exception.what() << std::endl;
        return FAILURE;
    }
    return SUCCESS;
}
