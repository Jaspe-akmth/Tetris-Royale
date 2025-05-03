#include "../include/serverGame.hpp"

    template<typename TypeGame>
ServerGame<TypeGame>::ServerGame(int gamePort, size_t nbPlayer, std::string typeGame): Server(gamePort), typeGame(typeGame), maxNbPlayer(nbPlayer)
{
    addLogs("### GameServer ###");
}

    template<typename TypeGame>
ServerGame<TypeGame>::~ServerGame()
{
}



    template<typename TypeGame>
StatusInternetCode ServerGame<TypeGame>::handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index)
{
    std::cout << "je suis dans handleRequest" << std::endl;
    if(request == "Give input")
    {
        int input;
        args >> input;
        auto idPlayer = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
        int numPlayer = idPlayer - idOfPlayerTCP.begin(); //If error compil switch int -> auto
        games[numPlayer].userAction(input);
        // give it to right game
        Power power;
        if (games[numPlayer].getState() == 1)
        {
            data << StatusInternetCode::END_OF_GAME;
        }
        else
        {
            data << StatusInternetCode::SUCCESS_OK;
        } 
        return StatusInternetCode::SUCCESS_OK;
    }
    else if (request == "Execute Power")
    {
        //Could be in give input TOCHECK
        Power power;
        int targetedPlayer;
        args >> targetedPlayer >> power;
        auto idPlayer = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), targetedPlayer);
        auto numTargetedPlayer = idPlayer - idOfPlayerTCP.begin();
        //Discusting but we don't have time it's 14-03-25 06:08
        if(power == Power::ADD_ROW) //In Classic game
        {
            int temp = games[targetedPlayer].getClearedLines();//Shouldn't it be numTargetedPlayer and not targeted 
            games[targetedPlayer].setClearedLines(0);
            Power effectivePower = Power::ADD_ROW;
            if(temp<=4 && temp>=2)
            {
                effectivePower = static_cast<Power>(temp);
            }else
            {

                data << StatusInternetCode::SUCCESS_OK;
                return StatusInternetCode::SUCCESS_OK;
            }
            for(size_t i = 0; i < games.size(); ++i)
            {
                if(i != targetedPlayer)
                {
                    games[i].executePower(effectivePower);
                }
            }
            data << StatusInternetCode::SUCCESS_OK;
            return StatusInternetCode::SUCCESS_OK;
        }
        games[numTargetedPlayer].executePower(power);//Should check signature TODO
        data << StatusInternetCode::SUCCESS_OK;
        if constexpr (std::is_base_of<RoyalCompetitionGame, TypeGame>::value)
        {
            addLogs(games[index].isFlashed());
            data << games[index].isFlashed();
            if(games[index].isFlashed()) 
            {
                games[index].decreaseFlashed();
            }
        }
        return StatusInternetCode::SUCCESS_OK;
    }
    else if (request == "Get Matchmaking")
    {
        std::cout <<"je suis dans get Matchmaking" << std::endl; 
        if (gameLaunched)
        {
            std::cout <<"je ne peux pas rentrer dans gameLaunched" << std::endl; 
            return launch(data, index);
        }
        std::cout<<"j'emmagasine dans les data"<<std::endl; 
        data << StatusInternetCode::SUCCESS_OK;
        data << playerName << observerName;
        std::cout<<"on a emmagasiné dans les data"<<std::endl; 
        return StatusInternetCode::SUCCESS_OK;
    }
    else if (request == "Launch")
    {
        return launch(data, index);
    }
    else if(request == "Be Player")
    {
        std::string name;
        args >> name;
        std::cout << "je suis comme pseudonyme joueur: " << name <<std::endl;
        data << StatusInternetCode::SUCCESS_OK;
        if(playerName.size() + 1 <= maxNbPlayer)
        {
            std::cout << "Le nombre max de joueur est:" << maxNbPlayer<<std::endl;
            playerName.push_back(name);
            games.push_back(TypeGame());
            //Good idea check implementation due to changes
            if (games.size() != 1)
            {
                std::cout<<"ne doit pas rentrer dans l'attribution de ta victime favorite" << std::endl; 
                games.back().setTargetedPlayerSpell(std::rand() % (games.size() -1));
                if (games.size() == 2)
                {
                    games[0].setTargetedPlayerSpell(1);
                }
            }
            idOfPlayerTCP.push_back(index);
            data << "Player";

        }
        else
        {
            std::cout << "ne doit pa rentrer dans observer" << std::endl; 
            observerName.push_back(name);
            data << "Observer";
        }

        TypeGameId typeGameId;
        if(typeid(TypeGame) == typeid(EndlessGame))
        {
            typeGameId = TypeGameId::Endless;
        }
        else if(typeid(TypeGame) == typeid(RoyalCompetitionGame))
        {
            typeGameId = TypeGameId::Royal;
        }
        else if(typeid(TypeGame) == typeid(DuelGame))
        {
            std::cout << "je suis duel Game" << std::endl;
            typeGameId = TypeGameId::Duel;
        }
        else if(typeid(TypeGame) == typeid(ClassicGame))
        {
            typeGameId = TypeGameId::Classic;
        }
        data << typeGameId;
        std::cout << "j'arrive à la fin de be Player" << std::endl;
        return StatusInternetCode::SUCCESS_OK;
    }
    else if(request == "Be Observer")
    {
        std::string name;
        args >> name;
        observerName.push_back(name);
        data << StatusInternetCode::SUCCESS_OK;
        return StatusInternetCode::SUCCESS_OK;
    }
    else if(request == "Get Game")
    {
        std::vector<Grid> grids;
        std::vector<int> combos, scores;
        getGameData(grids, combos, scores);
        data << StatusInternetCode::SUCCESS_OK << grids << combos << scores;
        return StatusInternetCode::SUCCESS_OK;
    }
    data << StatusInternetCode::NOT_FOUND;
    return StatusInternetCode::NOT_FOUND;
}

    template<typename TypeGame>
void ServerGame<TypeGame>::getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores)
{
    for(TypeGame& game:games)
    {
        grids.push_back(game.getGrid());
        combos.push_back(game.getPlayer().combo); //tocheck the necessity of getPlayer
        scores.push_back(game.getPlayer().score); 
    }
}

    template<typename TypeGame>
void ServerGame<TypeGame>::disconnected(size_t index)
{
    auto indexInVectorPlayerTCP = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
    if (indexInVectorPlayerTCP == idOfPlayerTCP.end())
    {
        return; 
    }
    idOfPlayerTCP.erase(indexInVectorPlayerTCP);
    for(size_t newIndex = 0; newIndex < idOfPlayerTCP.size(); newIndex++)
    {
        if (index < idOfPlayerTCP[newIndex])
        {
            idOfPlayerTCP[newIndex] -= 1;
        }
    }
    Server::disconnected(index);
}

    template<typename TypeGame>
StatusInternetCode ServerGame<TypeGame>::launch(sf::Packet& data, size_t index)
{
    if (gameLaunched || (!idOfPlayerTCP.empty()  && index == idOfPlayerTCP[0]))
    {
        auto temp = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
        int idPlayer;
        if(temp != idOfPlayerTCP.end())
            idPlayer = temp - idOfPlayerTCP.begin();
        else 
            idPlayer = -1;
        data << StatusInternetCode::LAUNCH << idPlayer; //BUG if connection is Player, observer, player
        gameLaunched = true;
        return StatusInternetCode::LAUNCH;
    } 
    return StatusInternetCode::BAD_REQUEST;
}
