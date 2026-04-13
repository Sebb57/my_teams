#ifndef MESSAGES_HPP_
#define MESSAGES_HPP_

#include "commands/ICommand.hpp"

class MessagesCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &ctx, const std::vector<std::string> &args) override;
    };

#endif