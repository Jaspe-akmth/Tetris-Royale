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
    if (request == "Give input") {
        int input;
        args >> input;
        std::cout << "[SERVER] Received input: " << input << " from player index: " << index << std::endl;
        auto idPlayer = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
        int numPlayer = idPlayer - idOfPlayerTCP.begin();
        games[numPlayer].userAction(input);
    
        // Vérifie la fin individuelle
        if (games[numPlayer].getState() == 1) {
            std::cout << "[SERVER] Player " << numPlayer << " has reached END_OF_GAME\n";
            data << StatusInternetCode::END_OF_GAME;
            return StatusInternetCode::END_OF_GAME;
        }
    
        // 🔒 Nouvelle vérification : fin globale pour Duel ou Classic uniquement
        if constexpr (
            std::is_same<TypeGame, DuelGame>::value ||
            std::is_same<TypeGame, ClassicGame>::value
        ) {
            bool everyoneFinished = std::all_of(games.begin(), games.end(), [](const TypeGame& game) {
                return game.getState() == 1;
            });
    
            if (everyoneFinished) {
                std::cout << "[SERVER] All players finished in Duel/Classic. Sending END_OF_GAME to " << numPlayer << "\n";
                data << StatusInternetCode::END_OF_GAME;
                return StatusInternetCode::END_OF_GAME;
            }
        }
    
        // Retour standard si pas terminé
        data << StatusInternetCode::SUCCESS_OK;
        return StatusInternetCode::SUCCESS_OK;
    }
    else if (request == "Execute Power")
    {
        //Could be in give input TOCHECK
        Power power;
        int targetedPlayer;
        args >> targetedPlayer >> power;
        std::cout << "[SERVER] Received Execute Power request: Power = " << static_cast<int>(power)
              << ", Targeted Player = " << targetedPlayer << std::endl;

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
                if(static_cast<int>(i) != targetedPlayer)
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
        if (gameLaunched)
        {
            return launch(data, index);
        }
        data << StatusInternetCode::SUCCESS_OK;
        data << playerName << observerName;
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
        data << StatusInternetCode::SUCCESS_OK;
        if(playerName.size() + 1 <= maxNbPlayer)
        {
            playerName.push_back(name);
            games.push_back(TypeGame());
            //Good idea check implementation due to changes
            if (games.size() != 1)
            {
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
            typeGameId = TypeGameId::Duel;
        }
        else if(typeid(TypeGame) == typeid(ClassicGame))
        {
            typeGameId = TypeGameId::Classic;
        }
        data << typeGameId;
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
    else if (request == "Request winner") {
        int winningPlayerId = getWinningPlayerId();
        std::cout << "Sending winner ID: " << winningPlayerId << std::endl;
    
        data << "Winner" << winningPlayerId;
    
        if (winningPlayerId >= 0 && winningPlayerId < static_cast<int>(playerName.size())) {
            std::cout << "Sending winner name: " << playerName[winningPlayerId] << std::endl;
            data << playerName[winningPlayerId]; // Envoyer le nom du gagnant
        } else {
            std::cout << "Invalid winner ID or playerName not populated correctly." << std::endl;
        }
    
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
        combos.push_back(game.getCombo()); //tocheck the necessity of getPlayer
        scores.push_back(game.getScore()); 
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
template<typename TypeGame>
int ServerGame<TypeGame>::getWinningPlayerId() {
    int winningPlayerId = -1;

    for (size_t i = 0; i < games.size(); ++i) {
        if (games[i].getState() != 1) {
            if (winningPlayerId != -1) {
                return -1;
            }
            winningPlayerId = static_cast<int>(i);
        }
    }
    return winningPlayerId;
}