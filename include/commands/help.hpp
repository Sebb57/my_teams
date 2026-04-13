#ifndef _HELP_COMMAND_HPP_
    #define _HELP_COMMAND_HPP_
    #include "commands/ICommand.hpp"
class Help : public ICommand {
    std::string _name;

    public:
        Help() : _name("help") {};
        const std::string getName() const override {return this->_name;};
        std::string execute(const commandContext &context, const std::vector<std::string>& args) override;
};
#endif
