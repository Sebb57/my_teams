#ifndef LIST_HPP_
#define LIST_HPP_

#include "commands/ICommand.hpp"

class ListCommand : public ICommand {
    public:
        const std::string getName() const override;
        std::string execute(const commandContext &ctx, const std::vector<std::string> &args) override;
    };

#endif