#include "../include/displayer.hpp"
#define COLOR_ORANGE 9


Displayer::Displayer(bool colorless, int playerNum): colorless(colorless), playerNum(playerNum){
    if(!colorless)
		initColors();
	initWindow();
}

void Displayer::initColors() {
    start_color();

    init_color(COLOR_ORANGE, 1000, 647, 0);

    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(6, COLOR_CYAN, COLOR_BLACK);
    init_pair(9, COLOR_ORANGE, COLOR_BLACK);
}

void Displayer::initWindow(){
	for(int i = 0; i < 8; ++i){
		int x = 2+ 22*(i%4)+1;
		int y = i<4?0:23;

		windows.push_back(newwin(23,22,y,x));
		if(i != playerNum)
			box(derwin(windows[i], 22, 22, 0, 0), 0, 0); // Why not directly box(window[i], 0, 0)
		else
			box(derwin(windows[i], 22, 22, 0, 0), '*','*'); //idem
	}

	for(WINDOW* window:windows)	
		wrefresh(window);
}

std::vector<WINDOW*> Displayer::getWindows(){
	return windows;
}

WINDOW* Displayer::getWindow(int i){
	return windows[i];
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
            {"orange", 9}
    };
    return colorMap[color];
}

void Displayer::displayGrid(WINDOW* window, const Grid& grid) {
    int colorPair;
    for(int y=0; y< grid.getHeight(); y++){
        for(int x=0; x < grid.getWidth(); x++){
            if(grid.getGrid()[y][x].getIsPiece()){
                if(!colorless){
                    std::string color = grid.getGrid()[y][x].getColor(); // Assuming getColor() returns a std::string
                    colorPair = getColorPair(color);
                    wattr_on(window, COLOR_PAIR(colorPair), nullptr);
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

void Displayer::display(const std::vector<Grid>& grids, int score, int combo){
	for(size_t i = 0; i < grids.size(); ++i){
		displayGrid(windows[i], grids[i]);
		displayHUD(windows[i], score, combo);
		wrefresh(windows[i]);
	}
}


void Displayer::matchmaking(std::vector<std::string> usernames){
	WINDOW* matchmakingScreen = newwin(10, 40, 5, 5);
	mvwprintw(matchmakingScreen, 1, 18, "Waiting for players...");
	mvwprintw(matchmakingScreen, 2, 18, "Current players:");
	for (size_t i = 0; i < usernames.size(); ++i) {
		mvwprintw(matchmakingScreen, 3 + i, 18, "%s", usernames[i].c_str());
	}
	wattron(matchmakingScreen, A_REVERSE);
	mvwprintw(matchmakingScreen, 12, 18, "[Submit]");
	wattroff(matchmakingScreen, A_REVERSE);
	wrefresh(matchmakingScreen);
}