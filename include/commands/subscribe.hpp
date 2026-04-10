#ifndef SUBSCRIBE_HPP_
#define SUBSCRIBE_HPP_

#include "commands/ICommand.hpp"

class SubscribeCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &context, const std::vector<std::string> &args) override;
};

#endif