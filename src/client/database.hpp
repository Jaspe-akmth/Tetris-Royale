#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <sqlite3.h>
#include <string>

class Database {
public:
    Database(const std::string& db_name);
    ~Database();

    bool createTable();
    bool addUser(const std::string& username, const std::string& password);
    bool checkUserCredentials(const std::string& username, const std::string& password);

private:
    sqlite3* db;
    std::string db_name;
};

#endif
