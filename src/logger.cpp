#include "logger.hpp"

// Define and initialize the static pointer
Logger* Logger::pointer = nullptr;

Logger* Logger::getLogger() {
    if (!pointer) {
        pointer = new Logger(); // Create the singleton instance
    }
    return pointer;
}

void Logger::add(const std::string& data) {
    std::ofstream file("log.txt", std::ios::app);

    if (!file) { // Check if the file opened successfully
        std::cerr << "Error: Unable to open log file!" << std::endl;
        return;
    }

    file << data << "\n"; // Write data to the file
}

void Logger::reset() {
    std::ofstream file("log.txt", std::ios::trunc); // Open in truncate mode to clear the file

    if (!file) { // Check if the file opened successfully
        std::cerr << "Error: Unable to open log file!" << std::endl;
        return;
    }

    // The file is now cleared. No need to write anything.
}