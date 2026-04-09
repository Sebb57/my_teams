#include "server/UserRepo.hpp"

User UserRepo::fromRow(const pqxx::row &row)
{
    User u;
    u.uuid = row["uuid"].as<std::string>();
    u.name = row["name"].as<std::string>();
    u.is_online = row["is_online"].as<bool>();
    u.created_at = row["created_at"].as<long long>();
    return u;
}

std::optional<User> UserRepo::findByName(pqxx::connection &conn, const std::string &name)
{
    pqxx::work txn(conn);
    auto r = txn.exec(
        "SELECT uuid, name, is_online, created_at FROM users WHERE name = $1",
        pqxx::params{name}
    );
    if (r.empty())
        return std::nullopt;
    return fromRow(r[0]);
}

std::optional<User> UserRepo::findByUuid(pqxx::connection &conn, const std::string &uuid)
{
    pqxx::work txn(conn);
    auto r = txn.exec(
        "SELECT uuid, name, is_online, created_at FROM users WHERE uuid = $1",
        pqxx::params{uuid}
    );
    if (r.empty())
        return std::nullopt;
    return fromRow(r[0]);
}

User UserRepo::findOrCreate(pqxx::connection &conn, const std::string &name)
{
    auto existing = findByName(conn, name);
    
    if (existing)
        return *existing;
    pqxx::work txn(conn);
    auto r = txn.exec(
        "INSERT INTO users (name) VALUES ($1) "
        "RETURNING uuid, name, is_online, created_at",
        pqxx::params{name}
    );
    txn.commit();
    return fromRow(r[0]);
}

User UserRepo::create(pqxx::connection &conn, const std::string &name)
{
    pqxx::work txn(conn);
    auto r = txn.exec(
        "INSERT INTO users (name) VALUES ($1) "
        "RETURNING uuid, name, is_online, created_at",
        pqxx::params{name}
    );
    txn.commit();
    return fromRow(r[0]);
}

std::vector<User> UserRepo::findAll(pqxx::connection &conn)
{
    pqxx::work txn(conn);
    auto r = txn.exec(
        "SELECT uuid, name, is_online, created_at FROM users ORDER BY name"
    );
    std::vector<User> out;
    for (const auto &row : r)
        out.push_back(fromRow(row));
    return out;
}

void UserRepo::setOnline(pqxx::connection &conn, const std::string &uuid, bool online)
{
    pqxx::work txn(conn);
    txn.exec(
        "UPDATE users SET is_online = $1 WHERE uuid = $2",
        pqxx::params{online, uuid}
    );
    txn.commit();
}

void UserRepo::setAllOffline(pqxx::connection &conn)
{
    pqxx::work txn(conn);
    txn.exec("UPDATE users SET is_online = FALSE");
    txn.commit();
}
