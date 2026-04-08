#include "game.h"
#include <random>
#include <iostream>
#include <fstream>
#include <string>

Game::Game() {  
	grid = Grid();  
	blocks = GetAllBlocks();
	currentBlock = GetRandomBlock();
	nextBlock = GetRandomBlock(); 
	gameOver = false; 
	pause = false;
	score = 0; 
	InitAudioDevice();
	int bestScore;
	music = LoadMusicStream("sounds/music.mp3");
	rotateSound = LoadSound("sounds/rotate.mp3");
	clearSound = LoadSound("sounds/clear.mp3");
    //PlayMusicStream(music);

} 

Game::~Game() {
	UnloadSound(rotateSound);
	UnloadSound(clearSound);
	UnloadMusicStream(music);
	CloseAudioDevice();
}

Block Game::GetRandomBlock() {
	if (blocks.empty()) {
		blocks = GetAllBlocks();
	}
	int randomIndex = rand() % blocks.size();
	Block block = blocks[randomIndex];
	blocks.erase(blocks.begin() + randomIndex);
	return block;
}

std::vector<Block> Game::GetAllBlocks() {
	return { IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock() };
}

void Game::Draw() {
	grid.Draw();
	currentBlock.Draw(11, 11);
	switch (nextBlock.id)
	{
	case 3:
		nextBlock.Draw(255, 290);
		break;
	case 4:
		nextBlock.Draw(255, 280);
		break;
	default:
		nextBlock.Draw(270, 270);
		break;
	}
	
}

void Game::HandleImput() {
	int keyPressed = GetKeyPressed();
	if (gameOver && keyPressed != 0) {
		gameOver = false;
		Reset();
	}
	switch (keyPressed) {
	case KEY_LEFT:
		MoveBlockLeft();
		break;
	case KEY_RIGHT:
		MoveBlockRight();
		break;
	case KEY_DOWN:
		MoveBlockDown();
		UpdateScore(0, 1);
		break;
	case KEY_UP:
		RotateBlock();
		break;
	}
	

}

int Game::LoadBestScore()
{
	std::ifstream file("record.txt");
	if (file.is_open()) {
		file >> bestScore;
		file.close();
	}
	return bestScore;
}

void Game::SaveBestScore(int bestScore)
{
	std::ofstream file("record.txt");
	if (file.is_open()) {
		file << bestScore;
		file.close();
	}
}

void Game::MoveBlockLeft() {
	if (!gameOver && !pause) {
		currentBlock.Move(0, -1);
		if (IsBlockOutside() || BlockFits() == false) {
			currentBlock.Move(0, 1);

		}
	}
}
void Game::MoveBlockRight() {
	if (!gameOver && !pause) {
		currentBlock.Move(0, 1);
		if (IsBlockOutside() || BlockFits() == false) {
			currentBlock.Move(0, -1);

		}
	}

}
void Game::MoveBlockDown() {
	if (!gameOver && !pause) {
		currentBlock.Move(1, 0);
		if (IsBlockOutside() || BlockFits() == false) {
			currentBlock.Move(-1, 0);
			LockBlock();
		}
	}
}

bool Game::IsBlockOutside() {
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (grid.IsCellOutside(item.row, item.column)) {
			return true;
		}
	}
	return false;
}

void Game::Printing()
{
	grid.Print();
}

void Game::RotateBlock() {
	if (!gameOver && !pause) {
		currentBlock.Rotate();
		if (IsBlockOutside() || BlockFits() == false) {
			currentBlock.UndoRotation();
		}
		else {
			PlaySound(rotateSound);
		}
	}
}

void Game::LockBlock() {
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		grid.grid[item.row][item.column] = currentBlock.id;
	}
	currentBlock = nextBlock;
	if (BlockFits() == false) {
		gameOver = true;
	}
	
	nextBlock = GetRandomBlock();
	int rowsCleared = grid.ClearFullRows();
	if (rowsCleared > 0) {
		PlaySound(clearSound); 
		UpdateScore(rowsCleared, 0);

	}
	
}

bool Game::BlockFits() {
	std::vector<Position> tiles = currentBlock.GetCellPositions();
	for (Position item : tiles) {
		if (grid.IsCellEmpty(item.row, item.column) == false) {
			return false;
		}		
	}
	return true;
}

void Game::Reset() {
	grid.Initialize();
	blocks = GetAllBlocks();
	currentBlock = GetRandomBlock();
	nextBlock = GetRandomBlock();
	if (bestScore < score) {
		bestScore = score;
		SaveBestScore(bestScore);
	}
	score = 0;
	bestScore = LoadBestScore(); 

}

void Game::UpdateScore(int linesCleard, int moveDownPoints) {
	switch (linesCleard) {
	case 1:
		score += 100;
		break;
	case 2:
		score += 300;
		break;
	case 3: 
		score += 500;
		break;
	default:
		break;
	}
	score += moveDownPoints;
}