#include "server/ThreadRepo.hpp"

Thread ThreadRepo::fromRow(const pqxx::row &row)
{
    Thread t;
    t.uuid = row["uuid"].as<std::string>();
    t.channel_uuid = row["channel_uuid"].as<std::string>();
    t.creator_uuid = row["creator_uuid"].as<std::string>();
    t.title = row["title"].as<std::string>();
    t.body = row["body"].as<std::string>();
    t.created_at = row["created_at"].as<long long>();
    return t;
}

Thread ThreadRepo::create(
    pqxx::connection &conn,
    const std::string &channelUuid,
    const std::string &creatorUuid,
    const std::string &title,
    const std::string &body
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "INSERT INTO threads (channel_uuid, creator_uuid, title, body) "
        "VALUES ($1, $2, $3, $4) "
        "RETURNING uuid, channel_uuid, creator_uuid, title, body, created_at",
        pqxx::params{channelUuid, creatorUuid, title, body}
    );
    txn.commit();
    return fromRow(r[0]);
}

std::optional<Thread> ThreadRepo::findByUuid(
    pqxx::connection &conn,
    const std::string &uuid
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "SELECT uuid, channel_uuid, creator_uuid, title, body, created_at "
        "FROM threads WHERE uuid = $1",
        pqxx::params{uuid}
    );
    if (r.empty())
        return std::nullopt;
    return fromRow(r[0]);
}

std::vector<Thread> ThreadRepo::findByChannel(
    pqxx::connection &conn,
    const std::string &channelUuid
) {
    pqxx::work txn(conn);

    auto r = txn.exec(
        "SELECT uuid, channel_uuid, creator_uuid, title, body, created_at "
        "FROM threads WHERE channel_uuid = $1 ORDER BY created_at",
        pqxx::params{channelUuid}
    );
    std::vector<Thread> out;
    for (const auto &row : r)
        out.push_back(fromRow(row));
    return out;
}
