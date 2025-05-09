<<<<<<< HEAD
#pragma once

#include <string>
#include <fstream>
#include <iostream>

/**
 * @class Logger
 * @brief Provides functionality for logging data to files.
 * 
 * This class allows for appending data to log files and resetting log files.
 */
class Logger {
    public:
        /**
         * @brief Constructs a Logger object.
         * 
         * @param name The name associated with the logger.
         */
        Logger(std::string name);

        /**
         * @brief Appends data to a log file.
         * 
         * This function writes the provided data to a log file. If the file does not exist,
         * it will be created. The data is appended to the file.
         * 
         * @tparam T The type of data to log.
         * @param nameOfFile The name of the log file (without extension).
         * @param data The data to log.
         * @param end The character to append at the end of the data (default is a newline).
         */
        template<typename T>
        static void add(std::string nameOfFile, const T& data, const char end = '\n');

        /**
         * @brief Resets a log file by clearing its contents.
         * 
         * @param name The name of the log file (without extension).
         */
        static void reset(std::string name);
};

/**
 * @brief Appends data to a log file.
 * 
 * This function writes the provided data to a log file. If the file does not exist,
 * it will be created. The data is appended to the file.
 * 
 * @tparam T The type of data to log.
 * @param nameOfFile The name of the log file (without extension).
 * @param data The data to log.
 * @param end The character to append at the end of the data (default is a newline).
 */
template <typename T>
void Logger::add(std::string nameOfFile, const T& data, const char end) {
    nameOfFile = "./build/log/log_" + nameOfFile + ".txt";
    std::ofstream file(nameOfFile, std::ios::app);

    if (!file) { // Check if the file opened successfully
        std::cerr << "Error: Unable to open " << nameOfFile << std::endl;
        return;
    }
    try {
        file << data << end; // Write the data to the file using operator<<
    } catch (...) {
        // Handle any exceptions silently
    }
    file.close();
}
=======
#pragma once

#include <string>
#include <fstream>
#include <iostream>

class Logger {
	public:
		Logger(std::string name);

		template<typename T>
		static void add(std::string nameOfFile, const T& data, const char end='\n');
		static void reset(std::string name);
};

template <typename T>
void Logger::add(std::string nameOfFile, const T& data, const char end) {
	nameOfFile = "./build/log/log_" + nameOfFile + ".txt";
	std::ofstream file(nameOfFile, std::ios::app);

	if (!file) { // Check if the file opened successfully
		std::cerr << "Error: Unable to open " << nameOfFile << std::endl;
		return;
	}
	try{
		file << data << end; // Write the data to the file using operator<<
	}
	catch(...){
	}
	file.close();
}
>>>>>>> main
