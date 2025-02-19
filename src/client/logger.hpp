#pragma once

#include <string>
#include <fstream>
#include <iostream>

class Logger {
    public:
        template<typename T>
        static void add(const T& data);
        static void reset();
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