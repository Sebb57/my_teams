#ifndef USERS_HPP_
#define USERS_HPP_

#include "commands/ICommand.hpp"

class UsersCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &context, const std::vector<std::string> &args) override;
};

#endif