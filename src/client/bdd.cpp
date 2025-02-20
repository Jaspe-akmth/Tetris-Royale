#include "bdd.hpp"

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

    executeQuery(
            "CREATE TABLE IF NOT EXISTS friends ("
            "user1 INTEGER, "
            "user2 INTEGER, "
            "FOREIGN KEY(user1) REFERENCES users(id), "
            "FOREIGN KEY(user2) REFERENCES users(id), "
            "UNIQUE(user1, user2));");

    executeQuery(
            "CREATE TABLE IF NOT EXISTS games ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "host_id INTEGER, "
            "status TEXT DEFAULT 'waiting', "
            "FOREIGN KEY(host_id) REFERENCES users(id));");

    executeQuery(
            "CREATE TABLE IF NOT EXISTS chat ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "sender_id INTEGER, "
            "message TEXT, "
            "FOREIGN KEY(sender_id) REFERENCES users(id));");

    executeQuery(
            "CREATE TABLE IF NOT EXISTS leaderboard ("
            "user_id INTEGER, "
            "score INTEGER, "
            "FOREIGN KEY(user_id) REFERENCES users(id));");
}

bool DatabaseManager::createUser(const std::string& username, const std::string& password) {
    const std::string query = "INSERT INTO users (username, password) VALUES (?, ?);";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Erreur de préparation : " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_STATIC);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    return success;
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

bool DatabaseManager::loginUser(const std::string& username, const std::string& password) {
    return verifyAccount(username, password);
}

bool DatabaseManager::addFriend(const std::string& user1, const std::string& user2) {
    const std::string query =
            "INSERT INTO friends (user1, user2) "
            "SELECT u1.id, u2.id FROM users u1, users u2 "
            "WHERE u1.username = ? AND u2.username = ?;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Erreur lors de la préparation de la requête d'ajout d'ami." << std::endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, user1.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, user2.c_str(), -1, SQLITE_STATIC);

    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    return success;
}

int DatabaseManager::createGame(const std::string& host) {
    const std::string query = "INSERT INTO games (host_id) SELECT id FROM users WHERE username = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Erreur lors de la préparation de la requête de création de partie." << std::endl;
        return -1;
    }

    sqlite3_bind_text(stmt, 1, host.c_str(), -1, SQLITE_STATIC);
    bool success = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);

    return success ? static_cast<int>(sqlite3_last_insert_rowid(db)) : -1;
}

void DatabaseManager::sendMessage(const std::string& sender, const std::string& message) {
    const std::string query =
            "INSERT INTO chat (sender_id, message) "
            "SELECT id, ? FROM users WHERE username = ?;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Erreur lors de la préparation de la requête d'envoi de message." << std::endl;
        return;
    }

    sqlite3_bind_text(stmt, 1, message.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, sender.c_str(), -1, SQLITE_STATIC);

    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

void DatabaseManager::updateLeaderboard(const std::string& username, int score) {
    const std::string query =
            "INSERT INTO leaderboard (user_id, score) "
            "SELECT id, ? FROM users WHERE username = ? "
            "ON CONFLICT(user_id) DO UPDATE SET score = MAX(score, excluded.score);";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        return;
    }

    sqlite3_bind_int(stmt, 1, score);
    sqlite3_bind_text(stmt, 2, username.c_str(), -1, SQLITE_STATIC);

    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}
