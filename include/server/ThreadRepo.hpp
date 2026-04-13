#ifndef THREADREPO_HPP_
#define THREADREPO_HPP_

#include <pqxx/pqxx>
#include <optional>
#include <vector>
#include <string>

struct Thread {
    std::string uuid;
    std::string channel_uuid;
    std::string creator_uuid;
    std::string title;
    std::string body;
    long long created_at = 0;
};

class ThreadRepo {
    public:
        static Thread create(
            pqxx::connection &conn,
            const std::string &channelUuid,
            const std::string &creatorUuid,
            const std::string &title,
            const std::string &body
        );

        static std::optional<Thread> findByUuid(
            pqxx::connection &conn,
            const std::string &uuid
        );

        static std::vector<Thread> findByChannel(
            pqxx::connection &conn,
            const std::string &channelUuid
        );
    private:
        static Thread fromRow(const pqxx::row &row);
    };

#endif
