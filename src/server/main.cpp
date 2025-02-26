template<typename T>
void startingGame(bool colorless, DatabaseManager& db, const std::string& username, sf::TcpSocket& clientSocket) {
    T game(clientSocket);
    Displayer displayer(colorless, 0); //0 should be the num of the player
    WINDOW* window = displayer.getWindow(0); //idem

    keypad(window, true);
    wtimeout(window, 85); //milliseconds

    //creates game with status waiting
    db.createGame(username);


    int input = ERR;
    sf::Clock timer;
    do{

        std::vector<Grid> grids; // simule MAL les grids
        grids.push_back(game.getGrid()); //idem

        displayer.display(grids, game.getPlayers());
        input = wgetch(window);
        switch(input){
            default:
                game.userAction(input);
                break;
        }
        //typeid(game) != typeid(EndlessGame) &&
        if (timer.getElapsedTime().asMilliseconds() > 30){
            game.giveToServer(game.getGrid().getGrid(), 0);
            Logger::add("into getElapsedTime");
            sf::Packet receivedPacket;
            std::string messageGrid;
            int linesBreak;
            if (clientSocket.receive(receivedPacket) == sf::Socket::Done){
                receivedPacket >> messageGrid >>  linesBreak;
                game.updateGridAndBroadcast(messageGrid, linesBreak);
                Logger::add("Voici le message reçu de la part du client: " + messageGrid);
            }
            timer.restart();
        }
        game.refreshGrid();
    }while( (input != 'e') && (game.getState() != "Game Over"));

    int score = game.getPlayers()[0].getScore();
    db.updateLeaderboard(username, score);

    db.completeGame(username); //change game status to complete

    mvwprintw(window, 12, 1, "Game Over! Score: %d", score);
    wrefresh(window);
    wgetch(window);
    delwin(window);
}


int main(){

}
