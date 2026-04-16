#include "server/Store.hpp"
#include <string>
#include <uuid/uuid.h>

std::string Store::generateUuid()
{
    uuid_t id;
    char buf[UUID_STR_LEN];

    uuid_generate(id);
    uuid_unparse_lower(id, buf);
    return std::string(buf);
}


User Store::createUser(const std::string &name)
{
    User u;
    
    u.uuid = generateUuid();
    u.name = name;
    u.is_online = false;
    this->_users.push_back(u);
    return u;
}

std::optional<User> Store::findUserByName(const std::string &name)
{
    for (auto &u : this->_users)
        if (u.name == name)
            return u;
    return std::nullopt;
}

std::optional<User> Store::findUserByUuid(const std::string &uuid)
{
    for (auto &u : this->_users)
        if (u.uuid == uuid)
            return u;
    return std::nullopt;
}

std::vector<User> Store::getAllUsers() {
    return this->_users;
}

void Store::setOnline(const std::string &uuid, bool online)
{
    for (auto &u : this->_users)
        if (u.uuid == uuid) {
            u.is_online = online;
            return; 
        }
}

void Store::setAllOffline()
{
    for (auto &u : this->_users)
        u.is_online = false;
}
