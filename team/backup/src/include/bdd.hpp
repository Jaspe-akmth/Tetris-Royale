#ifndef BDD_HPP
#define BDD_HPP

#include <iostream>
#include <string>
#include <vector>
#include <sqlite3.h>
#include "user.hpp"

class DatabaseManager {
private:
    sqlite3* db;
    bool executeQuery(const std::string& query);  // Fonction privée pour exécuter une requête SQL

public:
    explicit DatabaseManager(const std::string& dbName);
    ~DatabaseManager();

    void createTables();
    bool createUser(const std::string& username, const std::string& password);
    bool verifyAccount(const std::string& username, const std::string& password);
    bool loginUser(const std::string& username, const std::string& password);
    bool userExists(const std::string& username);
    bool addFriend(const std::string& user1, const std::string& user2);
    bool removeFriend(const std::string& user1, const std::string& user2);
    std::vector<std::string> retrieveFriends(const std::string& username);
    int createGame(const std::string& host);
    bool completeGame(const std::string& hostUsername);
    void sendMessage(const std::string& sender, const std::string& message);
    std::vector<std::pair<std::string, std::string>> getMessages();
    void updateLeaderboard(const std::string& username, int score);
    std::vector<std::pair<std::string, int>> getLeaderboardForEndless();
};

#endif // BDD_HPP
