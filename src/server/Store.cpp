#include "server/Store.hpp"
#include <algorithm>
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


Team Store::createTeam(
    const std::string &name,
    const std::string &desc,
    const std::string &creatorUuid
) {
    Team t;

    t.uuid = generateUuid();
    t.name = name;
    t.description = desc;
    t.creator_uuid = creatorUuid;
    this->_teams.push_back(t);
    return t;
}

std::optional<Team> Store::findTeamByUuid(const std::string &uuid) {
    for (auto &t : this->_teams)
        if (t.uuid == uuid)
            return t;
    return std::nullopt;
}

std::optional<Team> Store::findTeamByName(const std::string &name) {
    for (auto &t : this->_teams)
        if (t.name == name)
            return t;
    return std::nullopt;
}

std::vector<Team> Store::getAllTeams() {
    return this->_teams;
}

std::vector<Team> Store::getTeamsByUser(const std::string &userUuid) {
    std::vector<Team> out;

    for (auto &s : this->_subscriptions)
        if (s.user_uuid == userUuid)
            for (auto &t : this->_teams)
                if (t.uuid == s.team_uuid) {
                    out.push_back(t);
                    break; 
                }
    return out;
}

void Store::subscribe(const std::string &userUuid, const std::string &teamUuid) {
    if (!this->isSubscribed(userUuid, teamUuid))
        this->_subscriptions.push_back({userUuid, teamUuid});
}

void Store::unsubscribe(const std::string &userUuid, const std::string &teamUuid) {
    this->_subscriptions.erase(
        std::remove_if(this->_subscriptions.begin(), this->_subscriptions.end(),
            [&](const Subscription &s) {
                return s.user_uuid == userUuid && s.team_uuid == teamUuid;
            }),
        this->_subscriptions.end()
    );
}

bool Store::isSubscribed(const std::string &userUuid, const std::string &teamUuid) {
    for (auto &s : this->_subscriptions)
        if (s.user_uuid == userUuid && s.team_uuid == teamUuid)
            return true;
    return false;
}

std::vector<User> Store::getSubscribers(const std::string &teamUuid) {
    std::vector<User> out;

    for (auto &s : this->_subscriptions)
        if (s.team_uuid == teamUuid)
            for (auto &u : _users)
                if (u.uuid == s.user_uuid) {
                    out.push_back(u);
                    break;
                }
    return out;
}
