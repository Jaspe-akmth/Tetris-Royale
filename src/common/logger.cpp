#include "../include/logger.hpp"

void Logger::reset(std::string name) {
	std::string filename = "./build/log/log_" + name + ".txt";
    std::ofstream file(filename, std::ios::trunc); // Open in truncate mode to clear the file
	
    if (!file) { // Check if the file opened successfully
        std::cerr << "Error: Unable to open log file!" << std::endl;
        return;
    }
	
	file << "-------------------" + name + "------------------------\n";
    // The file is now cleared. No need to write anything.
}
