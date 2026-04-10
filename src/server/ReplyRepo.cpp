#include "server/ReplyRepo.hpp"

Reply ReplyRepo::fromRow(const pqxx::row &row)
{
    Reply r;
    r.uuid = row["uuid"].as<std::string>();
    r.thread_uuid = row["thread_uuid"].as<std::string>();
    r.author_uuid = row["author_uuid"].as<std::string>();
    r.body = row["body"].as<std::string>();
    r.created_at = row["created_at"].as<long long>();
    return r;
}

Reply ReplyRepo::create(
    pqxx::connection &conn,
    const std::string &threadUuid,
    const std::string &authorUuid,
    const std::string &body
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "INSERT INTO replies (thread_uuid, author_uuid, body) "
        "VALUES ($1, $2, $3) "
        "RETURNING uuid, thread_uuid, author_uuid, body, created_at",
        pqxx::params{threadUuid, authorUuid, body}
    );
    txn.commit();
    return fromRow(r[0]);
}

std::vector<Reply> ReplyRepo::findByThread(
    pqxx::connection &conn,
    const std::string &threadUuid
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "SELECT uuid, thread_uuid, author_uuid, body, created_at "
        "FROM replies WHERE thread_uuid = $1 ORDER BY created_at",
        pqxx::params{threadUuid}
    );
    std::vector<Reply> out;
    for (const auto &row : r)
        out.push_back(fromRow(row));
    return out;
}
