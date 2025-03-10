#pragma once
#include "game.hpp"
#include "classicGame.hpp"
#include <SFML/Network.hpp>
#include "displayer.hpp"



class RoyalCompetitionGame: public ClassicGame{
        int blocksToInvertControls;
        int blocksToBlockControls;
        float originalSpeed;        
        float temporarySpeed;       
        int temporarySpeedDuration; 
        int piecesToTransform;
        int typeOfMalus;

    public:

        RoyalCompetitionGame();
        void invertControlsForNextBlocks(int numberOfBlocks = 3);
        void blockControlsForNextBlocks(int numberOfBlocks = 1);
        // void increaseSpeedTemporarily(float factor, int duration);
        // void reduceSpeedTemporarily(float factor, int duration); 
        void adjustSpeedTemporarily(float factor, int duration);
        void userAction(int input) override;
        void refreshGrid() override;
        void transformNextPieces(int numberOfPieces = 2); 
        void generateNewTetrimino();
        void strikeLightning();
        void receiveMalus(int malus);
        void applyMalusOrBonus(int type, float factor, int duration, int numberOfBlocks, int numberOfPieces); 
            
        
};
