#pragma once
enum class Power{
	//Should be in Pascal Case ie: GameMode, WordWord
	NONE ,  
	ADD_1_ROW = 2,
	ADD_2_ROW,
	ADD_4_ROW,
	ADD_ROW,
	INVERT_CTRL=1,
	BLOCK_CTRL=0,
	INCR_SPEED=3, 
	LIGHTNING=4, 
	FLASH=5, 
	TRANSFORM_PIECES=6,
	DECR_SPEED=7
};
