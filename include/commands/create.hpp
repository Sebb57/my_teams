#ifndef CREATE_HPP_
#define CREATE_HPP_

#include "commands/ICommand.hpp"

class CreateCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &ctx, const std::vector<std::string> &args) override;
    };

#endif