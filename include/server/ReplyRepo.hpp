#ifndef REPLYREPO_HPP_
#define REPLYREPO_HPP_

#include <pqxx/pqxx>
#include <vector>
#include <string>

struct Reply {
    std::string uuid;
    std::string thread_uuid;
    std::string author_uuid;
    std::string body;
    long long created_at = 0;
};

class ReplyRepo {
    public:
        static Reply create(
            pqxx::connection &conn,
            const std::string &threadUuid,
            const std::string &authorUuid,
            const std::string &body
        );
        
        static std::vector<Reply> findByThread(
            pqxx::connection &conn,
            const std::string &threadUuid
        );

    private:
        static Reply fromRow(const pqxx::row &row);
};

#endif
