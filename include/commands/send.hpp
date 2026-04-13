#ifndef SEND_HPP_
#define SEND_HPP_

#include "commands/ICommand.hpp"

class SendCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &ctx, const std::vector<std::string> &args) override;
};

#endif