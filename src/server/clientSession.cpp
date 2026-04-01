#include "ClientSession.hpp"
#include <exception>
#include <unistd.h>

void TeamsServer::ClientSession::send(std::string &retValue)
{
    if (write(this->fd, retValue.c_str(), retValue.size()) == -1) // pas sur de moi
        throw std::exception(); // exception custom a faire
}
