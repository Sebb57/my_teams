#ifndef _LOGOUTCOMMAND_HPP
    #define _LOGOUTCOMMAND_HPP
    #include "commands/ICommand.hpp"
class Logout : public ICommand {
    std::string _name;

    public:
        Logout() : _name("logout") {};
        const std::string getName() const override {return this->_name;};
        std::string execute(const commandContext &context, const std::vector<std::string>& args) override;

};
#endif