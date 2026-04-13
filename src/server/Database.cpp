#include "server/Database.hpp"
#include <fstream>
#include <ostream>
#include <sstream>

Database::Database() = default;

Database &Database::instance() {
    static Database* inst = new Database();
    return *inst;
}

void Database::init(const std::string &connStr)
{
    auto &inst = instance();
    
    if (inst._conn && inst._conn->is_open())
        return;

    inst._conn = new pqxx::connection(connStr);
    
    if (!inst._conn->is_open())
        throw DatabaseException("Failed to open database connection.");
}

void Database::initSchema(const std::string &sqlFile)
{
    std::ifstream file(sqlFile);
    if (!file.is_open())
        throw DatabaseException("Cannot open schema file: " + sqlFile);
    
    std::ostringstream ss;
    ss << file.rdbuf();
    std::string sql = ss.str();

    auto &inst = instance();
    pqxx::work txn(inst.conn());
    txn.exec(sql);
    txn.commit();
}

Database &Database::get() {
    auto &inst = instance();
    if (!inst._conn || !inst._conn->is_open())
        throw DatabaseException("Database not initialized. Call init() first.");
    return inst;
}

pqxx::connection &Database::conn() {
    if (!_conn || !_conn->is_open())
        throw DatabaseException("No active database connection");
    return *_conn;
}