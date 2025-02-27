
#include "../include/logger.hpp"

// Define and initialize the static pointer

void Logger::reset() {
    std::ofstream file("log.txt", std::ios::trunc); // Open in truncate mode to clear the file

    if (!file) { // Check if the file opened successfully
        std::cerr << "Error: Unable to open log file!" << std::endl;
        return;
    }

    // The file is now cleared. No need to write anything.
}
