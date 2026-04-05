#include "server/Database.hpp"
#include <fstream>
#include <memory>
#include <ostream>
#include <sstream>

Database::Database() = default;

Database &Database::instance() {
    static Database db;
    return db;
}

void Database::init(const std::string &connStr)
{
    auto &inst = instance();
    
    if (inst._conn && inst._conn->is_open())
        throw DatabaseException("db already initialized");
    inst._conn = std::make_unique<pqxx::connection>(connStr);
    
    if (!inst._conn->is_open())
        throw DatabaseException("failed to open connection.");
}

void Database::initSchema(const std::string &sqlFile)
{
    std::ifstream file(sqlFile);

    if (!file.is_open())
        throw DatabaseException("cannot open schema file: " + sqlFile);
    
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
        throw DatabaseException("database not init");
    return inst;
}

pqxx::connection &Database::conn() {
    if (!_conn || !_conn->is_open())
        throw DatabaseException("no active connection");
    return *_conn;
}