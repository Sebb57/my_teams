#include "ClientSession.hpp"
#include <unistd.h>

void TeamsServer::ClientSession::send(const std::string &retValue)
{
    std::string newValue = retValue + "\r\n";

    if (write(this->fd, newValue.c_str(), newValue.size()) == -1)
        throw TeamsServer::ClientSession::SendFail();
}
