#include "../include/controller.hpp"

Controller::Controller()
{
}

void Controller::handleDataFromServer(std::string data)
{
    //gère la data

    //Pseudo Code
    //for(size_t i=0; i<games.size(); ++i)
    //	giveGamesMove(moves[i], games[i]);
}

void Controller::giveGameMove(int move, std::shared_ptr<Game> game)
{
    game->userAction(move);
}

std::vector<Grid> Controller::getGrids() const
{
    std::vector<Grid> grids;
    for (size_t i = 0; i < games.size(); ++i)
        grids.push_back(games[i]->getGrid());
    return grids;
}

int Controller::choiceServices(std::string choice, sf::Packet args, std::vector<std::string>& data, int index,
                               sf::TcpSocket* clientSocket)
{
    if (choice == "New Account")
    {
        std::string username, password;
        args >> username >> password;
        if (db.createUser(username, password))
            return OKAY;
        else
            return NOT_FOUND;
    }
    else if (choice == "Get Account")
    {
        std::string username, password;
        args >> username >> password;
        if (db.loginUser(username, password))
        {
            usernames.push_back(username);
            return OKAY;
        }
        else
            return NOT_FOUND;
    }
    else if (choice == "Check User")
    {
        std::string friendUsername, currentUsername;
        args >> friendUsername >> currentUsername;
        sf::Packet responsePacket;

        if (db.userExists(friendUsername) && friendUsername != currentUsername)
        {
            responsePacket << OKAY;
        }
        else
        {
            responsePacket << NOT_FOUND;
        }

        if (clientSocket->send(responsePacket) != sf::Socket::Done)
        {
            std::cerr << "Failed to send user existence status.\n";
        }
        return OKAY;
    }
    else if (choice == "New Friend")
    {
        std::string username1, username2;
        args >> username1 >> username2;
        if (db.addFriend(username1, username2))
            return OKAY;
        else
            return NOT_FOUND;
    }
    else if (choice == "Del Friend")
    {
        std::string username1, username2;
        args >> username1 >> username2;
        if (db.removeFriend(username1, username2))
            return OKAY;
        else
            return NOT_FOUND;
    }
    else if (choice == "Get Friends")
    {
        std::string username;
        args >> username;

        std::vector<std::string> friendsList = db.retrieveFriends(username); // Retrieve friends

        sf::Packet responsePacket;

        for (const auto& friendName : friendsList)
        {
            responsePacket << friendName;
        }

        if (clientSocket->send(responsePacket) != sf::Socket::Done)
        {
            std::cerr << "Failed to send friends list to client.\n";
        }

        return OKAY;
    }

    else if (choice == "Get Chat")
    {
        //db.getMessages(std::forward<Args>(args)...);
    }
    else if (choice == "Get LB")
    {
        db.getLeaderboardForEndless();
    }
    else if (choice == "New Game")
    {
        matchmaking.push_back(usernames[index]);
        data = matchmaking;
        return OKAY;
    }
    else if (choice == "Join Game")
    {
        matchmaking.push_back(usernames[index]);
        data = matchmaking;
        return OKAY;
    }
    else if (choice == "Get Matchmaking")
    {
        data = matchmaking;
        return OKAY;
    }

    else if (choice == "Give input")
    {
    }
    else if (choice == "Exit")
    {
        //closeProgram();
    }
    else
    {
        return NOT_FOUND;
    }
}

template <typename T>

void Controller::addGame()
{
    games.push_back(std::make_shared<T>());
}

void Controller::startGame()
{
    for (size_t i = 0; i < games.size(); ++i)
        games[i]->startParty();
}

Controller::~Controller()
{
}
