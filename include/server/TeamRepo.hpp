#ifndef TEAMREPO_HPP_
#define TEAMREPO_HPP_

#include "UserRepo.hpp"
#include <pqxx/pqxx>
#include <optional>
#include <vector>
#include <string>

struct Team {
    std::string uuid;
    std::string name;
    std::string description;
    std::string creator_uuid;
    long long created_at = 0;
};

class TeamRepo {
    public:
        static Team create(
            pqxx::connection &conn,
            const std::string &name,
            const std::string &description,
            const std::string &creatorUuid
        );
        
        static std::optional<Team> findByUuid(
            pqxx::connection &conn,
            const std::string &uuid
        );
        
        static std::optional<Team> findByName(
            pqxx::connection &conn,
            const std::string &name
        );
        
        static std::vector<Team> findAll(pqxx::connection &conn);
        
        static std::vector<Team> findByUser(
            pqxx::connection &conn,
            const std::string &userUuid
        );
        
        static bool subscribe(
            pqxx::connection &conn,
            const std::string &userUuid,
            const std::string &teamUuid
        );
        
        static bool unsubscribe(
            pqxx::connection &conn,
            const std::string &userUuid,
            const std::string &teamUuid
        );
        
        static bool isSubscribed(
            pqxx::connection &conn,
            const std::string &userUuid,
            const std::string &teamUuid
        );
        
        static std::vector<User> findSubscribers(
            pqxx::connection &conn,
            const std::string &teamUuid
        );

    private:
        static Team fromRow(const pqxx::row &row);
};

#endif
