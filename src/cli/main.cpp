#include "Cli.hpp"
#include "Parser.hpp"
#include <exception>

int main(const int ac, const char * const av[])
{
    TeamsCli::Parser parser;

    if (!parser.parse(ac, av))
        return parser.getReturnValue();
    try {
        TeamsCli::Cli cli;
        cli.run();
    } catch (const std::exception &exception) {
        std::cerr << exception.what() << std::endl;
        return FAILURE;
    }
    return SUCCESS;
}
