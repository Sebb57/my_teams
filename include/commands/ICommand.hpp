#ifndef _ICOMMAND_HPP_
    #define _ICOMMAND_HPP_

    #include <string>
    #include <vector>
    // #include <pqxx/pqxx>
    #include "server/ClientSession.hpp"
    #include "server/Store.hpp"

struct commandContext {
    // pqxx::connection *DBConnection;
    Store *store;
    TeamsServer::ClientSession *clientSession;
    std::vector<TeamsServer::ClientSession*> *allSessions;
    // ... rest of the context for each command execution.
};

class ICommand {
    public:
        virtual ~ICommand() = default;
        
        // get the name of the command
        virtual const std::string getName() const = 0;
        // execute the command given a list of arguments
        // Add a connection to DB later for making requests from commands.
        virtual std::string execute(const commandContext &context, const std::vector<std::string>& args) = 0;

        class ICommandException : public std::exception {
            protected:
                std::string _msg;

            public:
                ICommandException(const std::string& msg) : _msg(msg) {}
                virtual const char* what() const noexcept override { return this->_msg.c_str(); }
        };
};

#endif