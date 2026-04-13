#ifndef SUBSCRIBED_HPP_
#define SUBSCRIBED_HPP_

#include "commands/ICommand.hpp"

class SubscribedCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &context, const std::vector<std::string> &args) override;
};

#endif


