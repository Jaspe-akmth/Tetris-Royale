#ifndef bdd_HPP
#define bdd_HPP

#include <iostream>
#include <string>
#include <sqlite3.h>

class DatabaseManager {
private:
    sqlite3* db;

    // Exécute une requête SQL et affiche l'erreur le cas échéant
    void executeQuery(const std::string& query) {
        char* errMsg = nullptr;
        if (sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
            std::cerr << "SQLite error: " << errMsg << std::endl;
            sqlite3_free(errMsg);
        }
    }

public:
    // Constructeur : ouvre la base de données et crée les tables si nécessaire
    DatabaseManager(const std::string& dbName) {
        if (sqlite3_open(dbName.c_str(), &db) != SQLITE_OK) {
            std::cerr << "Erreur lors de l'ouverture de la base de données !" << std::endl;
        }
        createTables();
    }

    // Destructeur : ferme la base de données
    ~DatabaseManager() {
        sqlite3_close(db);
    }

    // Création des tables de la base de données
    void createTables() {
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

    // Créer un nouvel utilisateur
    bool createUser(const std::string& username, const std::string& password) {
        // Vérifier si le nom d'utilisateur existe déjà
        std::string checkQuery = "SELECT id FROM users WHERE username = '" + username + "';";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, checkQuery.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
            std::cerr << "Erreur lors de la préparation de la requête." << std::endl;
            return false;
        }

        bool exists = (sqlite3_step(stmt) == SQLITE_ROW);
        sqlite3_finalize(stmt);

        if (exists) {
            std::cerr << "Le nom d'utilisateur '" << username << "' existe déjà. Veuillez en choisir un autre." << std::endl;
            return false;
        }

        // Insertion du nouvel utilisateur si le nom n'existe pas
        std::string query = "INSERT INTO users (username, password) VALUES ('" +
                            username + "', '" + password + "');";
        executeQuery(query);
        return true;
    }
    bool verifyAccount(const std::string& username, const std::string& password) {
        const std::string query = "SELECT id FROM users WHERE username = ? AND password = ?;";
        sqlite3_stmt* stmt;

        // Prepare the SQL query
        if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
            std::cerr << "Erreur lors de la préparation de la requête pour vérifier le compte : "
                      << sqlite3_errmsg(db) << std::endl;
            return false;
        }

        // Bind the parameters: username and password to the query
        if (sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
            sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
            std::cerr << "Erreur lors de l'association des paramètres : " << sqlite3_errmsg(db) << std::endl;
            sqlite3_finalize(stmt);
            return false;
        }

        // Execute the query to check for a matching account
        bool accountExists = (sqlite3_step(stmt) == SQLITE_ROW);

        // Finalize the prepared statement
        sqlite3_finalize(stmt);

        return accountExists;
    }



    // Vérifie les identifiants pour la connexion
    bool loginUser(const std::string& username, const std::string& password) {
        std::string query = "SELECT id FROM users WHERE username = '" + username +
                            "' AND password = '" + password + "';";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
            return false;
        }

        bool isAuthenticated = (sqlite3_step(stmt) == SQLITE_ROW);
        sqlite3_finalize(stmt);
        return isAuthenticated;
    }

    // Ajouter un ami entre deux utilisateurs
    bool addFriend(const std::string& user1, const std::string& user2) {
        std::string query =
                "INSERT INTO friends (user1, user2) "
                "SELECT u1.id, u2.id FROM users u1, users u2 "
                "WHERE u1.username = '" + user1 + "' AND u2.username = '" + user2 + "';";
        executeQuery(query);
        return true;
    }

    // Créer une nouvelle partie
    int createGame(const std::string& host) {
        std::string query = "INSERT INTO games (host_id) SELECT id FROM users WHERE username = '" + host + "';";
        executeQuery(query);
        return static_cast<int>(sqlite3_last_insert_rowid(db));
    }

    // Envoyer un message dans le chat
    void sendMessage(const std::string& sender, const std::string& message) {
        std::string query =
                "INSERT INTO chat (sender_id, message) "
                "SELECT id, '" + message + "' FROM users WHERE username = '" + sender + "';";
        executeQuery(query);
    }

    // Mettre à jour le classement d'un utilisateur
    void updateLeaderboard(const std::string& username, int score) {
        std::string query =
                "INSERT INTO leaderboard (username, score) "
                "VALUES ('" + username + "', " + std::to_string(score) + ") "
                                                                         "ON CONFLICT(username) DO UPDATE SET score = MAX(score, excluded.score);";
        executeQuery(query);
    }
};

#endif // bdd_HPP

