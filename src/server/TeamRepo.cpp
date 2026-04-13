#include "server/TeamRepo.hpp"
#include "server/UserRepo.hpp"

Team TeamRepo::fromRow(const pqxx::row &row)
{
    Team t;
    t.uuid = row["uuid"].as<std::string>();
    t.name = row["name"].as<std::string>();
    t.description = row["description"].as<std::string>();
    t.creator_uuid = row["creator_uuid"].as<std::string>();
    t.created_at = row["created_at"].as<long long>();
    return t;
}

Team TeamRepo::create(
    pqxx::connection &conn,
    const std::string &name,
    const std::string &description,
    const std::string &creatorUuid
) {
    pqxx::work txn(conn);

    auto r = txn.exec(
        "INSERT INTO teams (name, description, creator_uuid) "
        "VALUES ($1, $2, $3) "
        "RETURNING uuid, name, description, creator_uuid, created_at",
        pqxx::params{name, description, creatorUuid}
    );
    txn.commit();
    return fromRow(r[0]);
}

std::optional<Team> TeamRepo::findByUuid(
    pqxx::connection &conn,
    const std::string &uuid
) {
    pqxx::work txn(conn);

    auto r = txn.exec(
        "SELECT uuid, name, description, creator_uuid, created_at "
        "FROM teams WHERE uuid = $1",
        pqxx::params{uuid}
    );
    if (r.empty())
        return std::nullopt;
    return fromRow(r[0]);
}

std::optional<Team> TeamRepo::findByName(
    pqxx::connection &conn,
    const std::string &name
) {
    pqxx::work txn(conn);
    auto r = txn.exec(
        "SELECT uuid, name, description, creator_uuid, created_at "
        "FROM teams WHERE name = $1",
        pqxx::params{name}
    );
    if (r.empty())
        return std::nullopt;
    return fromRow(r[0]);
}

std::vector<Team> TeamRepo::findAll(pqxx::connection &conn)
{
    pqxx::work txn(conn);

    auto r = txn.exec(
        "SELECT uuid, name, description, creator_uuid, created_at "
        "FROM teams ORDER BY name"
    );
    std::vector<Team> out;
    for (const auto &row : r)
        out.push_back(fromRow(row));
    return out;
}

std::vector<Team> TeamRepo::findByUser(
    pqxx::connection &conn,
    const std::string &userUuid
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "SELECT t.uuid, t.name, t.description, t.creator_uuid, t.created_at "
        "FROM teams t "
        "JOIN subscriptions s ON s.team_uuid = t.uuid "
        "WHERE s.user_uuid = $1 ORDER BY t.name",
        pqxx::params{userUuid}
    );
    std::vector<Team> out;
    for (const auto &row : r)
        out.push_back(fromRow(row));
    return out;
}

bool TeamRepo::subscribe(
    pqxx::connection &conn,
    const std::string &userUuid,
    const std::string &teamUuid
) {
    pqxx::work txn(conn);
    
    auto r = txn.exec(
        "INSERT INTO subscriptions (user_uuid, team_uuid) "
        "VALUES ($1, $2) ON CONFLICT DO NOTHING",
        pqxx::params{userUuid, teamUuid}
    );
    txn.commit();
    return r.affected_rows() > 0;
}

bool TeamRepo::unsubscribe(
    pqxx::connection &conn,
    const std::string &userUuid,
    const std::string &teamUuid
) {
    pqxx::work txn(conn);
   
    auto r = txn.exec(
        "DELETE FROM subscriptions WHERE user_uuid = $1 AND team_uuid = $2",
        pqxx::params{userUuid, teamUuid}
    );
    txn.commit();
    return r.affected_rows() > 0;
}

bool TeamRepo::isSubscribed(
    pqxx::connection &conn,
    const std::string &userUuid,
    const std::string &teamUuid
) {
    pqxx::work txn(conn);
  
    auto r = txn.exec(
        "SELECT 1 FROM subscriptions "
        "WHERE user_uuid = $1 AND team_uuid = $2",
        pqxx::params{userUuid, teamUuid}
    );
    return !r.empty();
}

std::vector<User> TeamRepo::findSubscribers(
    pqxx::connection &conn,
    const std::string &teamUuid
) {
    pqxx::work txn(conn);
  
    auto r = txn.exec(
        "SELECT u.uuid, u.name, u.is_online, u.created_at "
        "FROM users u "
        "JOIN subscriptions s ON s.user_uuid = u.uuid "
        "WHERE s.team_uuid = $1 ORDER BY u.name",
        pqxx::params{teamUuid}
    );
    std::vector<User> out;
    for (const auto &row : r) {
        User u;
        u.uuid = row["uuid"].as<std::string>();
        u.name = row["name"].as<std::string>();
        u.is_online = row["is_online"].as<bool>();
        u.created_at = row["created_at"].as<long long>();
        out.push_back(u);
    }
    return out;
}
