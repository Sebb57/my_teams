#ifndef INFO_HPP_
#define INFO_HPP_

#include "commands/ICommand.hpp"

class InfoCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &ctx, const std::vector<std::string> &args) override;
    };

#endif