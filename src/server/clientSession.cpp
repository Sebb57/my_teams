#include "ClientSession.hpp"
#include <unistd.h>

// Protocol format: XXX | msg \r\n
void TeamsServer::ClientSession::send(const std::string &message)
{
    std::string newValue = message + "\r\n";

    if (write(this->fd, newValue.c_str(), newValue.size()) == -1)
        throw TeamsServer::ClientSession::SendFail();
}
