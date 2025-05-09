#include "../include/bdd.hpp"

DatabaseManager::DatabaseManager(const std::string& dbName) {
    if (sqlite3_open(dbName.c_str(), &db) != SQLITE_OK) {
        std::cerr << "Erreur lors de l'ouverture de la base de données !" << std::endl;
    }
    createTables();
}

DatabaseManager::~DatabaseManager() {
    sqlite3_close(db);
}

bool DatabaseManager::executeQuery(const std::string& query) {
    char* errMsg = nullptr;
    if (sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "SQLite error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

void DatabaseManager::createTables() {
    executeQuery(
            "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "username TEXT UNIQUE, "
            "password TEXT);");

    // Friends table now uses usernames instead of user IDs
    executeQuery(
            "CREATE TABLE IF NOT EXISTS friends ("
            "user1 TEXT, " // Storing username instead of user ID
            "user2 TEXT, " // Storing username instead of user ID
            "FOREIGN KEY(user1) REFERENCES users(username), "
            "FOREIGN KEY(user2) REFERENCES users(username), "
            "UNIQUE(user1, user2));");

    // Games table now uses usernames instead of user IDs
    executeQuery(
            "CREATE TABLE IF NOT EXISTS games ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "username TEXT, "  // Storing username instead of user ID
            "status TEXT DEFAULT 'waiting', "
            "FOREIGN KEY(username) REFERENCES users(username));");

    // Chat table now uses usernames instead of user IDs
    executeQuery(
            "CREATE TABLE IF NOT EXISTS chat ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "sender TEXT, "  // Storing username instead of user ID
            "message TEXT, "
            "timestamp DATETIME, "
            "FOREIGN KEY(sender) REFERENCES users(username));");

    executeQuery(
            "CREATE TABLE IF NOT EXISTS leaderboard ("
            "username TEXT UNIQUE, "
            "score INTEGER, "
            "FOREIGN KEY(username) REFERENCES users(username));");
}

bool DatabaseManager::createUser(const std::string& username, const std::string& password) {
    const std::string query =
            "INSERT INTO users (username, password) VALUES ('" + username + "', '" + password + "');";
    return executeQuery(query);
}

bool DatabaseManager::verifyAccount(const std::string& username, const std::string& password) {
    const std::string query = "SELECT id FROM users WHERE username = ? AND password = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Erreur lors de la préparation de la requête pour vérifier le compte : "
                  << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_STATIC);

    bool accountExists = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);
    return accountExists;
}



bool DatabaseManager::userExists(const std::string& username) {
    const std::string query = "SELECT username FROM users WHERE username = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Error preparing the query to check if the user exists: "
                  << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
    bool exists = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);
    return exists;
}

bool DatabaseManager::addFriend(const std::string& user1, const std::string& user2) {
    if (!userExists(user1) || !userExists(user2) || user1 == user2) {
        return false;
    }

    const std::string query =
            "INSERT INTO friends (user1, user2) VALUES ('" + user1 + "', '" + user2 + "');";
    return executeQuery(query);
}

bool DatabaseManager::removeFriend(const std::string& user1, const std::string& user2) {
    if (!userExists(user1) || !userExists(user2) || user1 == user2) {
        return false;
    }

    const std::string query =
        "DELETE FROM friends WHERE (user1 = '" + user1 + "' AND user2 = '" + user2 + "') "
        "OR (user1 = '" + user2 + "' AND user2 = '" + user1 + "');";
    return executeQuery(query);
}

std::vector<std::string> DatabaseManager::retrieveFriends(const std::string& username) {
    std::vector<std::string> friends;
    const std::string query =
        "SELECT user2 FROM friends WHERE user1 = ? "
        "UNION "
        "SELECT user1 FROM friends WHERE user2 = ?;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Error retrieving friends from database: " << sqlite3_errmsg(db) << std::endl;
        return friends;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, username.c_str(), -1, SQLITE_STATIC);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        friends.push_back(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)));
    }

    sqlite3_finalize(stmt);
    return friends;
}

std::vector<std::pair<std::string, std::string>> DatabaseManager::getMessages() {
    std::vector<std::pair<std::string, std::string>> messages;
    std::string query = "SELECT sender, message, timestamp FROM chat ORDER BY timestamp ASC;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr);


    while (sqlite3_step(stmt) == SQLITE_ROW) {
        std::string user = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        std::string msg = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        messages.emplace_back(user, msg);
    }

    sqlite3_finalize(stmt);
    return messages;
}

bool DatabaseManager::sendMessage(const std::string& message, const std::string& sender) {
    const std::string query = "INSERT INTO chat (sender, message, timestamp) VALUES (?, ?, CURRENT_TIMESTAMP);";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, sender.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, message.c_str(), -1, SQLITE_STATIC);

    int result = sqlite3_step(stmt);
    if (result != SQLITE_DONE) {
        std::cerr << "Execution failed: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return true;
}

void DatabaseManager::updateLeaderboard(const std::string& username, int score) {
    std::cout << username << ": " << std::to_string(score);  
    const std::string query =
            "INSERT INTO leaderboard (username, score) "
            "VALUES ('" + username + "', " + std::to_string(score) + ") "
                                                                     "ON CONFLICT(username) DO UPDATE SET score = MAX(score, excluded.score);";
    executeQuery(query);
}

std::vector<std::pair<std::string, int>> DatabaseManager::getLeaderboardForEndless() {
    const std::string query =
            "SELECT username, score FROM leaderboard "
            "ORDER BY score DESC LIMIT 10;";

    sqlite3_stmt* stmt;
    std::vector<std::pair<std::string, int>> leaderboard;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Erreur lors de la préparation de la requête pour récupérer le leaderboard : "
                  << sqlite3_errmsg(db) << std::endl;
        return leaderboard;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        std::string username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        int score = sqlite3_column_int(stmt, 1);
        leaderboard.push_back({username, score});
    }

    sqlite3_finalize(stmt);
    return leaderboard;
}
