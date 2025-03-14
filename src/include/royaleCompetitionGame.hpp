#pragma once
#include "game.hpp"
#include "classicGame.hpp"
#include <SFML/Network.hpp>
#include <vector> 
#include <thread>
#include <random>



class RoyalCompetitionGame: public ClassicGame{
	
	int blocksToInvertControls;
	int blocksToBlockControls;
	float originalSpeed;        
	float temporarySpeed;       
	int temporarySpeedDuration; 
	int blocksToTransform;
	const int ENERGYFORPower = 100; //Should vary between power
	const int MAXENERGY = 500;

	public:

	RoyalCompetitionGame();
	~RoyalCompetitionGame();
	void generateNewTetrimino() override;
	void computingScore(int numberLinesBreak) override;
	void userAction(int input) override;
	void refreshGrid() override;

	void strikeLightning(); // is a malus
	void executePower(Power type, int malusNumber) override;
	void transformNextPieces(int numberOfPieces = 2); 
	void invertControlsForNextBlocks(int numberOfPieces = 3);
	void blockControlsForNextBlocks(int numberOfPieces = 1);
	void adjustSpeedTemporarily(float factor, int duration); //Should choose what's the unit of measure for duration (seconds? block landed? etc..) TODO

	//Getter
	int getBlocksToTransform() {return blocksToTransform;}
	int getBlocksToInvertControls() {return blocksToInvertControls;}
	int getBlocksToBlockControls() {return blocksToBlockControls;}
	float getOriginalSpeed() {return originalSpeed;}
	float getTemporarySpeed() {return temporarySpeed;}
	float getTemporarySpeedDuration() {return temporarySpeedDuration;}

	//Setter
	void setBlocksToTransform(int newBlocksToTransform) {blocksToTransform = newBlocksToTransform;}
	void setBlocksToInvertControls(int newBlocksToInvertControls) {blocksToInvertControls = newBlocksToInvertControls;}
	void setBlocksToBlockControls(int newBlocksToBlockControls) {blocksToBlockControls = newBlocksToBlockControls;}
	void setOriginalSpeed(float newOriginalSpeed) {originalSpeed = newOriginalSpeed;}
	void setTemporarySpeed(float newTemporarySpeed) {temporarySpeed = newTemporarySpeed;}
	void setTemporarySpeedDuration(float newTemporarySpeedDuration) {temporarySpeedDuration = newTemporarySpeedDuration;}

};
