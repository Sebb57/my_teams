#ifndef USERREPO_HPP_
#define USERREPO_HPP_

#include <pqxx/pqxx>
#include <optional>
#include <vector>
#include <string>

struct User {
    std::string uuid;
    std::string name;
    bool is_online  = false;
    long long created_at = 0;
};

class UserRepo {
    public:
        static User findOrCreate(pqxx::connection &conn, const std::string &name);
        static User create(pqxx::connection &conn, const std::string &name);
        static std::optional<User> findByName(pqxx::connection &conn, const std::string &name);
        static std::optional<User> findByUuid(pqxx::connection &conn, const std::string &uuid);
        static std::vector<User> findAll(pqxx::connection &conn);
        static void setOnline(pqxx::connection &conn, const std::string &uuid, bool online);
        static void setAllOffline(pqxx::connection &conn);

    private:
        static User fromRow(const pqxx::row &row);
};

#endif
