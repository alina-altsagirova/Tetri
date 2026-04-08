#pragma once
#include "grid.h"
#include "blocks.cpp"
 
class Game {
public:
	Game();
	~Game();
	void MoveBlockDown();
	void Draw();
	void HandleImput();
	bool gameOver; 
	bool pause;
	int score;
	int bestScore;
    int LoadBestScore();
	void SaveBestScore(int bestScore);
	Music music;
	void Reset();
	void LockBlock();

private:
	bool IsBlockOutside();
	void Printing();
	void MoveBlockLeft();
	void MoveBlockRight();
	Grid grid;
	void RotateBlock();
	
	bool BlockFits(); 
	
	void UpdateScore(int linesCleard, int moveDownPoints);
	Block GetRandomBlock(); 
    std::vector<Block> GetAllBlocks();
	std::vector<Block> blocks;  
	Block currentBlock;
	Block nextBlock;
	Sound rotateSound;
	Sound clearSound;
}; 