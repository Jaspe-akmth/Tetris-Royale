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

    public:

        RoyalCompetitionGame();
        void invertControlsForNextBlocks(int numberOfBlocks = 3);
        void blockControlsForNextBlocks(int numberOfBlocks = 1);
        // void increaseSpeedTemporarily(float factor, int duration);
        // void reduceSpeedTemporarily(float factor, int duration); 
        void adjustSpeedTemporarily(float factor, int duration);
        void handleInput(int input);
        void refreshGrid() override;
        void transformNextPieces(int numberOfPieces = 2); 
        void generateNewTetrimino();
        void computingScore(int numberLinesBreak);
        void executeMalus(Grid& gridTargetedPlayerSpell);
        void executeBonus(Grid& gridTargetedPlayerSpell);
        //void strikeLightning(Displayer displayer);
        //void flash(int duration,Displayer displayer);
};
