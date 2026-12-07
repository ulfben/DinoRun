#include "GameEngine.h"
void GameEngine::changeState(const GameState next){
	//the states hold no data, so one of each lives for the whole program. no heap needed.
	static StartMenuState startMenu{*this};
	static GamePlayState gamePlay{*this};
	static GameOverState gameOver{*this};
	if(_currentState){
		_currentState->exit();
	}
	switch(next){
	case GameState::StartMenu:
		_currentState = &startMenu;
		break;
	case GameState::GameOver:
		_currentState = &gameOver;
		break;
	default: //GameState::GamePlay
		_currentState = &gamePlay;
		break;
	}
	_currentState->enter();
};