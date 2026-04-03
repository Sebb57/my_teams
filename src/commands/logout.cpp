#include "commands/logout.hpp"

// we set the User Id to logout in order to check it
// in the next check of Connection Manager iteration to disconnect the user.
std::string Logout::execute(const commandContext &context, const std::vector<std::string>& args)
{
    if (!context.clientSession)
        return "Cannot perform this action, you aren't logged in.";
    return "Logging out user: " + context.clientSession->userUuid;
    // context.clientSession->userUuid = "logout"; 
}

extern "C" {
    Logout *getInstance() {
        return new Logout();
    }
}