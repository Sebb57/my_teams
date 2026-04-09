#ifndef MESSAGEREPO_HPP_
#define MESSAGEREPO_HPP_

#include <pqxx/pqxx>
#include <vector>
#include <string>

struct PrivateMessage {
    std::string uuid;
    std::string sender_uuid;
    std::string receiver_uuid;
    std::string body;
    long long created_at = 0;
};

class MessageRepo {
    public:
        static PrivateMessage create(pqxx::connection &conn,
            const std::string &senderUuid,
            const std::string &receiverUuid,
            const std::string &body
        );
        static std::vector<PrivateMessage> findConversation(pqxx::connection &conn,
            const std::string &userA,
            const std::string &userB
        );

    private:
        static PrivateMessage fromRow(const pqxx::row &row);
};

#endif
