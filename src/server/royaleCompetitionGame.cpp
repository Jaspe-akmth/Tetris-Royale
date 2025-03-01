#include "../include/royaleCompetitionGame.hpp"

RoyalCompetitionGame::RoyalCompetitionGame() : ClassicGame() {}


void RoyalCompetitionGame::blockControlsForNextBlocks( int numberOfBlocks) {
    // blockedControlsCount[playerIndex] = numberOfBlocks;
}

void RoyalCompetitionGame::handleInput( int input) {
    switch (input) {
        case 'a':
            input = 'd';
            break;
        case 'd':
            input = 'a';
            break;
        case 'j':
            input = 'k';
            break;
        case 'k':
            input = 'j';
            break;
        case 'q':
            input = 'w';
            break;
        case 'w':
            input = 'q';
            break;
    }
    

    // Call the base class method to handle the input
    userAction(input);
}