#pragma once

#include <vector>
#include <string>
#include <algorithm>
#include <SFML/Network.hpp>

#include "point.hpp"
#include "cell.hpp"
#include "tetriminos.hpp"
//#include "game.hpp"

class Grid {
        int gridWidthSize;
        int gridHeightSize;
        std::vector<std::vector<Cell>> grid;

    public:
        Grid();
        Grid(const std::string& color) ;
        //Grid(int height, int width, const Cell& defaultCell);

        void dropPiece(std::vector<Point>& object);
        bool checkYMove(std::vector<Point>& actualPos);
        bool checkXMove(std::vector<Point>& actualPos, int direction);
        void correctXMove(std::vector<Point>& nextPos) const;
        int clearLine();
        
        int getWidth() const;
        int getHeight() const;
        std::vector<std::vector<Cell>> getGrid() const;
        
        void setIsPiece(std::vector<Point> positions, bool isPiece, const std::string& color = "white");
        
        std::vector<Cell>& operator[](size_t index);
        const std::vector<Cell>& operator[](size_t index) const;
        friend std::ostream& operator<<(std::ostream& os, Grid obj);

        friend sf::Packet& operator<<(sf::Packet& packet, Grid& obj){
            for (size_t i = 0; i < obj.grid.size(); i++){
                for (size_t j=0; j < obj.grid[i].size(); j++){
                    packet << obj.grid[i][j];
                }
            }
            return packet;
        }
        friend sf::Packet& operator>>(sf::Packet& packet, Grid& obj){
            for (size_t i = 0; i < obj.grid.size(); i++){
                for (size_t j=0; j < obj.grid[i].size(); j++){
                    packet >> obj.grid[i][j];
                }
            }
            return packet;
        }
};
