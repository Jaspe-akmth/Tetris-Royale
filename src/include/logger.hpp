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
