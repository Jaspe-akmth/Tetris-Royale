#include <thread>

#include "../include/serverDB.hpp"
#include "../include/serverGameController.hpp"

int main(){
	ServerDB serverDB;
	ServerGameController serverGameController;
	
	// Launche v-both Server
	std::thread threadDB([&serverDB]{serverDB.main();});
	std::thread threadGameController([&serverGameController]{serverGameController.main();});;
	
	// Wait the end of both server
	threadDB.join();
	threadGameController.join();
	return 0;
}
