#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <sqlite3.h>

/**
 * @class DatabaseManager
 * @brief Manages interaction with the SQLite database for user accounts, friends, messages, and leaderboard.
 *
 * Provides functionality to create tables, handle user registration and login, manage friends,
 * send and retrieve messages, and update and query the leaderboard.
 */
class DatabaseManager {
private:
    /**
     * @brief Pointer to the SQLite database connection.
     *
     * This pointer is used to interact with the SQLite database for all operations.
     */
    sqlite3* db;

    /**
     * @brief Executes an SQL query on the database.
     *
     * A private method for executing SQL queries that return no result.
     *
     * @param query The SQL query string to execute.
     * @return true if the query was executed successfully, false otherwise.
     */
    bool executeQuery(const std::string& query);

public:
    /**
     * @brief Constructs a DatabaseManager object.
     *
     * Opens a connection to the SQLite database specified by the given name.
     *
     * @param dbName The name of the database file to open or create.
     */
    explicit DatabaseManager(const std::string& dbName);

    ~DatabaseManager();

    /**
     * @brief Creates the necessary tables in the database.
     *
     * This method creates tables for users, friends, messages, and leaderboard, if they do not already exist.
     */
    void createTables();

    /**
     * @brief Creates a new user account in the database.
     *
     * Registers a new user with the given username and password.
     *
     * @param username The username for the new account.
     * @param password The password for the new account.
     * @return true if the user was created successfully, false otherwise.
     */
    bool createUser(const std::string& username, const std::string& password);

    /**
     * @brief Verifies the account credentials against the database.
     *
     * Checks if the provided username and password match an existing account.
     *
     * @param username The username of the account to verify.
     * @param password The password to verify.
     * @return true if the account credentials are valid, false otherwise.
     */
    bool verifyAccount(const std::string& username, const std::string& password);

    /**
     * @brief Checks if a user already exists in the database.
     *
     * Determines whether the specified username is already taken by an existing user.
     *
     * @param username The username to check for existence.
     * @return true if the user exists, false otherwise.
     */
    bool userExists(const std::string& username);

    /**
     * @brief Adds a friend to a user's friend list.
     *
     * Adds the specified users as friends, creating a mutual relationship in the database.
     *
     * @param user1 The username of the first user.
     * @param user2 The username of the second user.
     * @return true if the friend request was added successfully, false otherwise.
     */
    bool addFriend(const std::string& user1, const std::string& user2);

    /**
     * @brief Removes a friend from a user's friend list.
     *
     * Removes the specified users from each other's friend list in the database.
     *
     * @param user1 The username of the first user.
     * @param user2 The username of the second user.
     * @return true if the friend was removed successfully, false otherwise.
     */
    bool removeFriend(const std::string& user1, const std::string& user2);

    /**
     * @brief Retrieves a list of friends for a given user.
     *
     * Retrieves all friends associated with the specified username.
     *
     * @param username The username whose friends are to be retrieved.
     * @return A vector of friend usernames.
     */
    std::vector<std::string> retrieveFriends(const std::string& username);

    /**
     * @brief Retrieves all messages from the database.
     *
     * Retrieves all the messages stored in the database.
     *
     * @return A vector of message pairs where each pair contains the sender's username and the message content.
     */
    std::vector<std::pair<std::string, std::string>> getMessages();

    /**
     * @brief Sends a new message to the database.
     *
     * Adds a new message to the database, storing both the sender and the message content.
     *
     * @param message The message content to send.
     * @param sender The username of the sender.
     * @return true if the message was sent successfully, false otherwise.
     */
    bool sendMessage(const std::string& message, const std::string& sender);

    /**
     * @brief Updates the leaderboard with a user's score.
     *
     * Updates the score of a user in the leaderboard.
     *
     * @param username The username of the player whose score is to be updated.
     * @param score The score to update in the leaderboard.
     */
    void updateLeaderboard(const std::string& username, int score);

    /**
     * @brief Retrieves the leaderboard for the endless mode.
     *
     * Retrieves the list of top players for the endless mode, sorted by score.
     *
     * @return A vector of pairs, each containing a username and their respective score.
     */
    std::vector<std::pair<std::string, int>> getLeaderboardForEndless();
};
