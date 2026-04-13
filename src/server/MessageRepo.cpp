#include "server/MessageRepo.hpp"
#include <vector>

PrivateMessage MessageRepo::fromRow(const pqxx::row &row)
{
    PrivateMessage m;
    m.uuid = row["uuid"].as<std::string>();
    m.sender_uuid = row["sender_uuid"].as<std::string>();
    m.receiver_uuid = row["receiver_uuid"].as<std::string>();
    m.body = row["body"].as<std::string>();
    m.created_at = row["created_at"].as<long long>();
    return m;
}

PrivateMessage MessageRepo::create(pqxx::connection &conn,
    const std::string &senderUuid,
    const std::string &receiverUuid,
    const std::string &body
) {
    pqxx::work txn(conn);
    auto r = txn.exec(
        "INSERT INTO private_messages (sender_uuid, receiver_uuid, body) "
        "VALUES ($1, $2, $3) "
        "RETURNING uuid, sender_uuid, receiver_uuid, body, created_at",
        pqxx::params{senderUuid, receiverUuid, body}
    );
    txn.commit();
    return fromRow(r[0]);
}


std::vector<PrivateMessage> MessageRepo::findConversation(pqxx::connection &conn,
    const std::string &userA,
    const std::string &userB
) {
    pqxx::work txn(conn);
    auto r = txn.exec(
        "SELECT uuid, sender_uuid, receiver_uuid, body, created_at "
        "FROM private_messages "
        "WHERE (sender_uuid = $1 AND receiver_uuid = $2) "
        "OR (sender_uuid = $2 AND receiver_uuid = $1) "
        "ORDER BY created_at ASC",
        pqxx::params{userA, userB}
    );
    std::vector<PrivateMessage> out;
    for (const auto &row : r)
        out.push_back(fromRow(row));
    return out;
}
