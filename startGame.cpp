template<typename T>
void startingGame(bool colorless, DatabaseManager& db, const std::string& username, sf::TcpSocket& clientSocket) {
    keypad(window, true);
    wtimeout(window, 85); //milliseconds

    //creates game with status waiting
    db.createGame(username);

    int input = ERR;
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

        game.refreshGrid();

    } while( (input != 'e') && (game.getState() != "Game Over"));

    int score = game.getPlayers()[0].getScore();
    db.updateLeaderboard(username, score);

    db.completeGame(username); //change game status to complete

    mvwprintw(window, 12, 1, "Game Over! Score: %d", score);
    wrefresh(window);
    wgetch(window);
    delwin(window);
}


// int main(){

// }
