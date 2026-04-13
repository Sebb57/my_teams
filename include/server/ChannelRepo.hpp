#ifndef CHANNELREPO_HPP_
#define CHANNELREPO_HPP_

#include <pqxx/pqxx>
#include <optional>
#include <vector>
#include <string>

struct Channel {
    std::string uuid;
    std::string team_uuid;
    std::string name;
    std::string description;
    long long created_at = 0;
};

class ChannelRepo {
    public:
        static Channel create(
            pqxx::connection &conn,
            const std::string &teamUuid,
            const std::string &name,
            const std::string &description
        );
        
        static std::optional<Channel> findByUuid(
            pqxx::connection &conn,
            const std::string &uuid
        );

        static std::vector<Channel> findByTeam(
            pqxx::connection &conn,
            const std::string &teamUuid
        );
    private:
        static Channel fromRow(const pqxx::row &row);
};

#endif
