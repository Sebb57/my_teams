#ifndef USE_HPP_
#define USE_HPP_

#include "commands/ICommand.hpp"

class UseCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &ctx, const std::vector<std::string> &args) override;
    };

#endif