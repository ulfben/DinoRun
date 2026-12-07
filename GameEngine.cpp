#include "GameEngine.h"
void GameEngine::init(){
	changeState(GameState::StartMenu);
	arduboy.initRandomSeed(); //gets re-seeded at start of gameplay
}

void GameEngine::changeState(const GameState next){
	_state = next;
	switch(_state){
	case GameState::StartMenu:
		arduboy.setFrameRate(FPS_MENUS);
		break;
	case GameState::GamePlay:
		arduboy.setFrameRate(FPS);
		_obstacles.reset();
		_score.reset();
		_dino.reset();
		arduboy.initRandomSeed();
		break;
	case GameState::GameOver:
		arduboy.setFrameRate(FPS_MENUS);
		_score.onGameOver();
		break;
	}
}

void GameEngine::input(){
	arduboy.pollButtons();
	if(_state == GameState::GamePlay){
		_dino.input();
	} else if(arduboy.justPressed(ACCEPT_BUTTON)){ //start menu and game over both wait for A
		changeState(GameState::GamePlay);
	}
}

void GameEngine::update(){
	switch(_state){
	case GameState::GamePlay:
		_ground.update();
		_obstacles.update();
		_dino.update();
		_score.update();
		if(_obstacles.collidesWith(_dino)){
			_dino.onCollision();
			changeState(GameState::GameOver);
		}
		break;
	case GameState::GameOver:
		_dino.update(); //keep updating to allow dino corpse to fall to the ground
		break;
	case GameState::StartMenu:
		break;
	}
}

void GameEngine::render() const{
	arduboy.clear();
	if(_state != GameState::StartMenu){
		_obstacles.render();
	}
	_ground.render();
	_dino.render();
	if(_state == GameState::StartMenu){
		arduboy.setCursor(17, 12);
		arduboy.print(F("Press A to start!"));
	} else if(_state == GameState::GameOver){
		arduboy.setCursor(40, 12);
		arduboy.print(F("Game Over!"));
	}
	_score.render();
	arduboy.display();
}
