#include "../include/displayer.hpp"
#define COLOR_ORANGE 9
#define COLOR_GREY 10


Displayer::Displayer(bool colorless): colorless(colorless){
	if(!colorless)
		initColors();
}

void Displayer::initColors() {
    start_color();

    init_color(COLOR_ORANGE, 1000, 647, 0);
	init_color(COLOR_GREY, 500, 500, 500);

    init_pair(1, COLOR_RED, -1);
    init_pair(2, COLOR_GREEN, -1);
    init_pair(3, COLOR_YELLOW, -1);
    init_pair(4, COLOR_BLUE, -1);
    init_pair(5, COLOR_MAGENTA, -1);
    init_pair(6, COLOR_CYAN, -1);

    init_pair(9, COLOR_ORANGE, -1);
	init_pair(10, COLOR_GREY, -1);
}

void Displayer::initWindowGame(int nbPlayer){
	for(int i = 0; i < nbPlayer; ++i){ //should take the number of player
		int x = 2+ 22*(i%4)+1;
		int y = i<4?0:23;

		windowsGame.push_back(newwin(23,22,y,x));
		if(i != playerNum)
			box(derwin(windowsGame[i], 22, 22, 0, 0), 0, 0); // Why not directly box(window[i], 0, 0)
		else
			box(derwin(windowsGame[i], 22, 22, 0, 0), '*','*'); //idem
	}

	for(WINDOW* window:windowsGame)	
		wrefresh(window);
}
void Displayer::initWindowMatchmaking(){
	 matchmakingWindow = newwin(30, 80, 5, 5);
}
std::vector<WINDOW*> Displayer::getWindowsGame(){
	return windowsGame;
}

WINDOW* Displayer::getWindowMatchmaking(int i){
	return windowsGame[i];
}

int Displayer::getColorPair(const std::string& color) {
    static std::unordered_map<std::string, int> colorMap = {
            {"red", 1},
            {"green", 2},
            {"yellow", 3},
            {"blue", 4},
            {"magenta", 5},
            {"cyan", 6},
            {"white", 7},
            {"orange", 9},
			{"grey", 10}
    };
    return colorMap[color];
}

void Displayer::displayGrid(WINDOW* window, Grid& grid) {
    int colorPair;
    for(int y=0; y< grid.getHeight(); y++){
        for(int x=0; x < grid.getWidth(); x++){
            if(grid.getGrid()[y][x].getIsPiece()){
                if(!colorless){
                    std::string color = grid.getGrid()[y][x].getColor(); // Assuming getColor() returns a std::string
                    colorPair = getColorPair(color); // so 9 = 1 etc and we don't use 8
                    if(colorPair <= 8)
                        wattr_on(window, COLOR_PAIR(colorPair), nullptr);
                    else{
                        wattr_on(window, COLOR_PAIR(colorPair % 8)|A_BOLD, nullptr);
                    }
                }
                mvwaddwstr(window, y+1, (x+0)*2+1, L"██");
            } //+1 due to the box function who draw a line in 0
            else{
                mvwaddwstr(window, y+1, (x+0)*2+1, L"  "); //+1 due to the box function who draw a line in 0
            }
        }
    }
    wattr_off(window, COLOR_PAIR(colorPair), nullptr);
}

void Displayer::displayHUD(WINDOW* window, int score, int combo){
	int y, x;	
	getmaxyx(window, y, x); //No Choice to use x, can't use NULL
    std::string res = "Scores: " + std::to_string(score) + " Combo: " + std::to_string(combo);
    mvwaddstr(window, y-1, 0, res.c_str());
}

void Displayer::displayGame(std::vector<Grid>& grids, std::vector<int> scores, std::vector<int> combos, int targetId){
	for(size_t i = 0; i < grids.size(); ++i){
		displayGrid(windowsGame[i], grids[i]);
		displayHUD(windowsGame[i], scores[i], combos[i]);
		if (static_cast<int>(i) == targetId){
				std::string res = "JE SUIS TA CIBLE";
				mvwaddstr(windowsGame[i], 12, 0, res.c_str());
		}
		wnoutrefresh(windowsGame[i]);
	}
	doupdate();
}

void Displayer::displayMatchmaking(std::vector<std::string> usernamesPlayers, std::vector<std::string> usernamesObservers, int gamePort){
    mvwprintw(matchmakingWindow, 1, 0, ("Id Server : " + std::to_string(gamePort)).c_str());
    mvwprintw(matchmakingWindow, 1, 18, "Waiting for players...");
	mvwprintw(matchmakingWindow, 2, 18, "Current players:");
	for (size_t i = 0; i < usernamesPlayers.size(); ++i) {
		mvwprintw(matchmakingWindow, 3 + i, 18, "%s", usernamesPlayers[i].c_str());
	}
	mvwprintw(matchmakingWindow, 2, 38, "Current observer:");
	for (size_t i = 0; i < usernamesObservers.size(); ++i) {
		mvwprintw(matchmakingWindow, 3 + i, 38, "%s", usernamesObservers[i].c_str());
	}
	wattron(matchmakingWindow, A_REVERSE);
	mvwprintw(matchmakingWindow, 12, 18, "[Submit]");
	wattroff(matchmakingWindow, A_REVERSE);
	wrefresh(matchmakingWindow);
}

void Displayer::displayPageOfRequestPort(int& port){
    echo();
    mvwprintw(pageOfRequestPort, 2, 0, "Which server pick you?");
    wattron(pageOfRequestPort, A_REVERSE);
	mvwprintw(pageOfRequestPort, 12, 0, "Press enter to send the id that you wish!");
	wmove(pageOfRequestPort, 11, 0);
    wattroff(pageOfRequestPort, A_REVERSE);
    wrefresh(pageOfRequestPort);
    wscanw(pageOfRequestPort, "%d", &port);
    noecho();
    delwin(pageOfRequestPort);
    refresh();
}

void Displayer::setPlayerNum(int newPlayerNum){
    playerNum = newPlayerNum;
}
WINDOW* Displayer::getMatchmakingWindow(){return matchmakingWindow;}

bool Displayer::askIsPlayer(){
	clear();
	WINDOW* window = newwin(40,40,5,5);
	box(window, 0 ,0);
	mvwprintw(window, 2, 2, "What do you want to be :");
	mvwprintw(window, 3, 5, "1. Player");
	mvwprintw(window, 4, 5, "2. Observer");
	char input;
	nodelay(window, false);

	while((input = wgetch(window)))
	{
		if(input == '1' || input == '2')
			return input == '1';
	}
	return false;
}

void Displayer::initWindowChat() {
	chatWindow = newwin(10, 40, 0, 0);
	box(chatWindow, 0, 0);
	wrefresh(chatWindow);
}

WINDOW* Displayer::getChatWindow() {
	// Get the screen size
	int screenHeight, screenWidth;
	getmaxyx(stdscr, screenHeight, screenWidth);

	int chatHeight = 10;
	int chatWidth = 40;

	int x = screenWidth - chatWidth - 1;
	int y = 5;

	WINDOW* chatWin = newwin(chatHeight, chatWidth, y, x);

	// Draw a border around the window
	box(chatWin, 0, 0);

	// Refresh the window to display the border immediately
	wrefresh(chatWin);

	return chatWin;
}

/*void Displayer::flash() {
    Grid temporaire = getGrid(); // Obtenir un objet de type Grid
    Grid white(temporaire.getWidth(), temporaire.getHeight(), "white"); // Créer un nouvel objet Grid pour la grille blanche
    
    // Utilisez Displayer pour afficher la grille blanche
    for (WINDOW* window : getWindowsGame()) {
        displayGrid(window, white);
    }
    
    // Simulate a delay for the flash effect
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
    
    // Utilisez Displayer pour réinitialiser la grille à son état d'origine
    for (WINDOW* window : getWindowsGame()) {
        displayGrid(window, temporaire);
    }
}*/
