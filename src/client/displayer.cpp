#include "displayer.hpp"
#define COLOR_ORANGE 9

Displayer::Displayer(bool colorless): colorless(colorless){
    initColors();
}

void Displayer::initColors() {
    start_color();
    init_color(COLOR_ORANGE, 1000, 647, 0);

    const int baseColors[] = {
            COLOR_RED, COLOR_GREEN, COLOR_YELLOW, COLOR_BLUE,
            COLOR_MAGENTA, COLOR_CYAN, COLOR_WHITE, COLOR_BLACK, COLOR_ORANGE
    };

    for (int i = 0; i < 9; ++i) {
        init_pair(i + 1, baseColors[i], COLOR_BLACK);
    }
}

int Displayer::getColorPair(const std::string& color) {
    Logger::add(color);
    Logger::add("\n");
    static std::unordered_map<std::string, int> colorMap = {
        {"red", 1},
        {"green", 2},
        {"yellow", 3},
        {"blue", 4},
        {"magenta", 5},
        {"cyan", 6},
        {"white", 7},
        {"black", 8},
        {"orange", 9}
    };
    Logger::add(colorMap[color]);
    Logger::add("\n");
    return colorMap[color];
}


void Displayer::displayGrid(WINDOW* window, const Grid& grid) {    
    for(int y=0; y< grid.getHeight(); y++){
        for(int x=0; x < grid.getWidth(); x++){
            if(!colorless){
            std::string color = grid.getGrid()[y][x].getColor(); // Assuming getColor() returns a std::string
            int colorPair = getColorPair(color);
           
            wattron(window, COLOR_PAIR(colorPair));
            mvwaddwstr(window, y+1, (x+1)*2, L"██"); //+1 due to the box function who draw a line in 0
            wattroff(window, COLOR_PAIR(colorPair));
            }
            else{
                if(grid.getGrid()[y][x].getIsPiece())
                    mvwaddwstr(window, y+1, (x+1)*2, L"██"); //+1 due to the box function who draw a line in 0
                else
                    mvwaddwstr(window, y+1, (x+1)*2, L"  "); //+1 due to the box function who draw a line in 0
            }
        }
    }
}

void Displayer::displayHUD(WINDOW* window, const std::vector<Player>& players){
    int x = 0, y = 25;
    for (Player player: players){
        std::string res = "Scores: " + std::to_string(player.getScore()) + " Combo: " + std::to_string(player.getCombo());
        mvwaddstr(window, y, x, res.c_str());
    }
}

// void Displayer::displayScore(WINDOW* window, const std::vector<Player>& players){
//     int x = 0;
//     int y = 25;
//     for (Player player: players){
//         mvwaddstr(window, y, x, "score: ");
//         mvwaddstr(window, y++, x + 8, std::to_string(player.getScore()).c_str());
//     }
// }

// void Displayer::displayCombo(WINDOW *window, const std::vector<Player>& players){
//     int x = 15;
//     int y = 25;
//     for (Player player: players){
//         mvwaddstr(window, y, x, "Combo: ");
//         mvwaddstr(window, y++, x + 8, std::to_string(player.getCombo()).c_str());
//     }
// } 
