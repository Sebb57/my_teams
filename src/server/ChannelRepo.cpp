#include "server/ChannelRepo.hpp"

Channel ChannelRepo::fromRow(const pqxx::row &row)
{
    Channel c;
    c.uuid = row["uuid"].as<std::string>();
    c.team_uuid = row["team_uuid"].as<std::string>();
    c.name = row["name"].as<std::string>();
    c.description = row["description"].as<std::string>();
    c.created_at = row["created_at"].as<long long>();
    return c;
}

Channel ChannelRepo::create(
    pqxx::connection &conn,
    const std::string &teamUuid,
    const std::string &name,
    const std::string &description
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "INSERT INTO channels (team_uuid, name, description) "
        "VALUES ($1, $2, $3) "
        "RETURNING uuid, team_uuid, name, description, created_at",
        pqxx::params{teamUuid, name, description}
    );
    txn.commit();
    return fromRow(r[0]);
}

std::optional<Channel> ChannelRepo::findByUuid(
    pqxx::connection &conn,
    const std::string &uuid
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "SELECT uuid, team_uuid, name, description, created_at "
        "FROM channels WHERE uuid = $1",
        pqxx::params{uuid}
    );
    if (r.empty())
        return std::nullopt;
    return fromRow(r[0]);
}

std::vector<Channel> ChannelRepo::findByTeam(
    pqxx::connection &conn,
    const std::string &teamUuid
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "SELECT uuid, team_uuid, name, description, created_at "
        "FROM channels WHERE team_uuid = $1 ORDER BY name",
        pqxx::params{teamUuid}
    );
    std::vector<Channel> out;
    for (const auto &row : r) 
        out.push_back(fromRow(row));
    return out;
}
