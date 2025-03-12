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
        const int ENERGYFORMALUSBONUS = 100;
        const int NUMBERMALUS = 3;
        const int NUMBERBONUS = 2;
        const int MAXENERGY = 400;
        int typeOfMalus;

    public:

        RoyalCompetitionGame();
        void invertControlsForNextBlocks(RoyalCompetitionGame& gameTargetedPlayerSpell , int numberOfBlocks = 3);
        void blockControlsForNextBlocks(RoyalCompetitionGame& gameTargetedPlayerSpell, int numberOfBlocks = 1);
        // void increaseSpeedTemporarily(float factor, int duration);
        // void reduceSpeedTemporarily(float factor, int duration); 
        void adjustSpeedTemporarily(RoyalCompetitionGame& game, float factor, int duration); //Should choose the right one
        void computingScore(int numberLinesBreak);
        void executeMalus(RoyalCompetitionGame& gameTargetedPlayerSpell);
        void executeBonus(RoyalCompetitionGame& ourGame);
        int getBlocksToInvertControls(){return blocksToInvertControls;}
        void setBlocksToInvertControls(int newBlocksToInvertControls){blocksToInvertControls = newBlocksToInvertControls;}
        int getBlocksToBlockControls(){return blocksToBlockControls;}
        void setBlocksToBlockControls(int newBlocksToBlockControls){blocksToBlockControls = newBlocksToBlockControls;}
        float getOriginalSpeed(){return originalSpeed;}
        void setOriginalSpeed(float newOriginalSpeed){originalSpeed = newOriginalSpeed;}
        float getTemporarySpeed(){return temporarySpeed;}
        void setTemporarySpeed(float newTemporarySpeed){temporarySpeed = newTemporarySpeed;}
        float getTemporarySpeedDuration(){return temporarySpeedDuration;}
        void setTemporarySpeedDuration(float newTemporarySpeedDuration){temporarySpeedDuration = newTemporarySpeedDuration;}
        //void strikeLightning(Displayer displayer);
        //void flash(int duration,Displayer displayer);
        void adjustSpeedTemporarily(float factor, int duration);//Should choose the right one
        void userAction(int input) override;
        void refreshGrid() override;
        void transformNextPieces(int numberOfPieces = 2); 
        void generateNewTetrimino();
        //void strikeLightning();
        void receiveMalus(int malus);
        void applyMalusOrBonus(int type, float factor, int duration, int numberOfBlocks, int numberOfPieces); 
};
