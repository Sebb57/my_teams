#ifndef UNSUBSCRIBE_HPP_
#define UNSUBSCRIBE_HPP_

#include "commands/ICommand.hpp"

class UnsubscribeCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &context, const std::vector<std::string> &args) override;
};

#endif

