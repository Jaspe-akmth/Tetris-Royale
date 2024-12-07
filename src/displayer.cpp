#include "displayer.hpp"


void initColors() {
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(6, COLOR_CYAN, COLOR_BLACK);
    init_pair(7, COLOR_WHITE, COLOR_BLACK);
}

int getColorPair(const string& color) {
    static unordered_map<string, int> colorMap = {
        {"red", 1},
        {"green", 2},
        {"yellow", 3},
        {"blue", 4},
        {"magenta", 5},
        {"cyan", 6},
        {"white", 7}
    };
    return colorMap[color];
}


void Displayer::displayGrid(WINDOW* window, Grid grid) {    
    for(int y=0; y< grid.getHeight(); y++){
        for(int x=0; x < grid.getWidth(); x++){
             std::string color = grid.getGrid()[y][x].getColor(); // Assuming getColor() returns a std::string
            int colorPair = getColorPair(color);
            //cout<<getColorPair(color);
            wattron(window, COLOR_PAIR(colorPair));
            if(grid.getGrid()[y][x].getIsPiece())
                mvwaddwstr(window, y+1, (x+1)*2, L"██"); //+1 due to the box function who draw a line in 0
            else 
                mvwaddstr(window, y+1, (x+1)*2, "  "); // +1 same reason
        }
    }
}

void Displayer::displayScore(WINDOW* window, vector<Player> players){
    int x = 0;
    int y = 25;
    for (Player player: players){
        mvwaddstr(window, y, x, "score: ");
        mvwaddstr(window, y++, x + 8, to_string(player.getScore()).c_str());
    }
}

void Displayer::displayCombo(WINDOW *window, vector<Player> players){
    int x = 13;
    int y = 25;
    for (Player player: players){
        mvwaddstr(window, y, x, "Combo: ");
        mvwaddstr(window, y++, x + 8, to_string(player.getCombo()).c_str());
    }
}
