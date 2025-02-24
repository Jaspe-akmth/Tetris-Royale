CXX = g++

CXXFLAGS += -Wpedantic -Wall -Wextra

CXXLIBS = -lsfml-network -lsfml-graphics -lsfml-window -lsfml-system


all: sfml-network_server sfml-network_client


sfml-network_server: serveur.o
	$(CXX) -o $@ $^ $(CXXLIBS)

sfml-network_client: client.o
	$(CXX) -o $@ $^ $(CXXLIBS)

client.o: client.cpp
	$(CXX) -c $^ $(CXXFLAGS)

server.o: serveur.cpp
	$(CXX) -c $^ $(CXXFLAGS)


.PHONY: 
	clean all

clean:
	rm *.o sfml-network_client sfml-network_server