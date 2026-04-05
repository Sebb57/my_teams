#ifndef DATABASE_HPP_
#define DATABASE_HPP_

#include <exception>
#include <pqxx/pqxx>
#include <string>
#include <memory>

class Database {
    public:
        static void init(const std::string &connStr);
        static void initSchema(const std::string &sqlFile);
        static Database &get();

        pqxx::connection &conn();

        Database(const Database &) = delete;
        Database &operator=(const Database &) = delete;
        class DatabaseException : public std::exception {
            public:
                DatabaseException(const std::string& msg) : _msg(msg) {}
                virtual const char* what() const noexcept override { return this->_msg.c_str(); }
            protected:
                std::string _msg;
        };
    private:
        Database();
        static Database &instance();

        std::unique_ptr<pqxx::connection> _conn;
};




#endif