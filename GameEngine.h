#pragma once
#ifndef GAMEENGINE_H
#define GAMEENGINE_H
#include "Globals.h"
#include "Ground.h"
#include "Obstacles.h"
#include "Player.h"
#include "Scoreboard.h"
/* The GameEngine owns all the objects in the game and runs a tiny
 * state machine: an enum and a switch. No heap, no virtuals.
 */
enum class GameState : uint8_t{
	StartMenu,
	GamePlay,
	GameOver
};

class GameEngine{
	GameState _state = GameState::StartMenu;
	Ground _ground;
	Obstacles _obstacles;
	Player _dino;
	Scoreboard _score;
	void changeState(const GameState next);
public:
	void init(); //delay initialization until arduboy setup is done
	void input();
	void update();
	void render() const;
};
#endif //GAMEENGINE_H
