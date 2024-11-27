#pragma once
#include <string>
#include <fstream>
#include <iostream>

class Logger {
private:
    static Logger* pointer; // Singleton instance

    // Private constructor to prevent external instantiation
    Logger() = default;

public:
    // Deleted copy constructor and assignment operator for singleton
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    // Public static method to access the singleton instance
    static Logger* getLogger();

    // Method to add a log entry
    void add(const std::string& data);

    void reset();
};