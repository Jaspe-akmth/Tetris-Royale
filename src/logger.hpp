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
    template<typename T>
    void add(const T& data);

    void reset();
};

template <typename T>
void Logger::add(const T& data) {
    std::ofstream file("log.txt", std::ios::app);

    if (!file) { // Check if the file opened successfully
        std::cerr << "Error: Unable to open log file!" << std::endl;
        return;
    }

    file << data; // Write the data to the file using operator<<
}