#define _CRT_SECURE_NO_WARNINGS
#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h" 
#include "game.h"
#include <iostream>

typedef enum GameScreen {TITLE, GAMEPLAY} GameScreen;

double lastUpdateTime = 0;
//functions declaration
bool EventTriggered(double interval) {
	double currentTime = GetTime();
	if (currentTime - lastUpdateTime >= interval) {
		lastUpdateTime = currentTime;
		return true;
	}
	return false;
}

int main() {
	//initialization---------------------------------------------------------------------------------------------------------
	int screenw = 500;
	int screenh = 620;

	InitWindow(screenw, screenh, "tetri");

	//define-----------------------------------------------------------------------------------------------------------------
	GameScreen currentScreen = TITLE;
	SetTargetFPS(60);

	Font font = LoadFontEx("font/Jersey10-Regular.ttf", 64, 0, 0);
	Font font2 = LoadFontEx("font/Micro5-Regular.ttf", 64, 0, 0);


	Game game = Game();

	bool startPlay = false;
	bool bb = false;
	bool backToMenu = false;
	int bestScore = game.LoadBestScore();
	//game loop--------------------------------------------------------------------------------------------------------------
	while (!WindowShouldClose()) {
		//update
		switch (currentScreen) {
		case TITLE: {
			if (startPlay)
			{
				currentScreen = GAMEPLAY;
			}
			if (bb) {
				CloseWindow();
			}
		}break;

		case GAMEPLAY: {
			game.HandleImput();
			if (EventTriggered(0.3)) {
				game.MoveBlockDown();
			}
			if (backToMenu) currentScreen = TITLE;
			int bestScore = game.LoadBestScore();


		}break;
		default: break;
		}
		UpdateMusicStream(game.music);

		//draw
		BeginDrawing();
		ClearBackground(darkGray0); 

		switch (currentScreen)
		{
		case TITLE: {//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			DrawText("TETRI", 20, 20, 40, shiny);
			if (GuiButton(Rectangle{ 150, 200, 200, 100 }, "Play")) { startPlay = true; backToMenu = false; game.Reset();}
			if (GuiButton(Rectangle{ 150, 330, 200, 100 }, "bb")) bb = true;

		}
			break;

		case GAMEPLAY: {////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			DrawText("Score:", 340, 30 , 48, shiny); 
			DrawText("Next:", 345, 200 , 48, shiny); 

			if (game.gameOver && EventTriggered(0.15)) {
				DrawTextEx(font2, "Game over", { 320, 450 }, 50, 1, RED); 
				DrawText("press to restart", 320, 490, 18, WHITE);  
			}
			if(game.gameOver) bestScore = game.LoadBestScore();  
			

			char scoreText[10]; 
			sprintf_s(scoreText, "%d", game.score); 
			Vector2 textSize = MeasureTextEx(font, scoreText, 38, 2); 
			 
			DrawTextEx(font, scoreText, { 320 + (170 - textSize.x) / 2, 76 }, 56, 1, RAYWHITE); 

			char bestScoreText[10];
			sprintf_s(bestScoreText, "%d", bestScore);   
			Vector2 textSize2 = MeasureTextEx(font, bestScoreText, 38, 2); 


			DrawText("Best:", 345, 370, 48, shiny);
			DrawTextEx(font, bestScoreText, { 320 + (170 - textSize.x) / 2, 410 }, 56, 1, RAYWHITE);

			if (GuiButton(Rectangle{ 350, 520, 50, 50 }, "Menu")) { backToMenu = true; startPlay = false; }

			game.Draw(); 
			if (game.pause == true) {
				DrawRectangle(0, 0, 500, 620, darkGray0);
			}
			if (GuiButton(Rectangle{ 410, 520, 50, 50 }, "| |") && game.pause == false) {
				game.pause = true;
			}
			else if (GuiButton(Rectangle{ 410, 520, 50, 50 }, "| |") && game.pause == true) {
				game.pause = false;
			}
			

		}
			break;
		default:
			break;
		}
	
	

		

		EndDrawing();

	}
	//-----------------------------------------------------------------------------------------------------------------------
	//de-initialization
	CloseWindow();
}
//functions definitions

