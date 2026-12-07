#pragma once
#ifndef OBSTACLES_H
#define OBSTACLES_H
#include "Globals.h"
#include "Player.h"
#include "CollisionManager.h"
/*
 * This file contains two classes: the Obstacle, and the Obstacles "container".
 */
enum ObstacleType : uint8_t{
	SingleCactus,
	DoubleCactus,
	TripleCactus,
	Pterodactyl1,
	Pterodactyl2,
	count = 4, //Pterodactyl1 and Pterodactyl2 refer to the same obstacle, so -1
};
class Obstacle{
	int16_t _x = 0;
	int16_t _y = 0; //the bottom of the sprite
	ObstacleType _type = ObstacleType::SingleCactus;
	bool _enabled = false;
	const byte* image() const{
		return obstacle_images[_type];
	}
	int16_t top() const{
		return _y - getImageHeight(image());
	}
public:
	bool enabled() const{
		return _enabled;
	}
	void spawn(const int16_t x, const int16_t y, const ObstacleType type){
		_x = x;
		_y = y;
		_type = type;
		_enabled = true;
		if(_type == ObstacleType::Pterodactyl1 || _type == ObstacleType::Pterodactyl2){
			_y = random(PTERODACTYL_UPPER_LIMIT, PTERODACTYL_LOWER_LIMIT);
		}
	}
	void disable(){
		_enabled = false;
	}
	void update(){
		if(_x-- < -getImageWidth(image())){
			_enabled = false; //out of view
			return;
		}
		if(arduboy.everyXFrames(3)){
			if(_type == ObstacleType::Pterodactyl1){
				_type = ObstacleType::Pterodactyl2;
			} else if(_type == ObstacleType::Pterodactyl2){
				_type = ObstacleType::Pterodactyl1;
			}
		}
	}
	void render() const{
		Sprites::drawOverwrite(_x, top(), image(), 0);
	}
	bool collidesWith(const Player& dino) const{
		return collide(dino.x(), dino.top(), dino.image(), _x, top(), image());
	}
};
class Obstacles {	
	unsigned int _nextSpawn = OBSTACLE_SPAWN_DELAY_MIN;
	uint16_t _frameCount = 0;
	Obstacle _obstacles[NUMBER_OF_OBSTACLES];
	inline static ObstacleType randomType(const ObstacleType upTo){				
		return static_cast<ObstacleType>(
			random(static_cast<long>(SingleCactus), static_cast<long>(upTo) + 1));
	}
	ObstacleType getNextType() const {		
		if(_frameCount < FRAME_START_DOUBLE_CACTUS){			
			trace(F("framecount < 300"));
			return randomType(ObstacleType::SingleCactus);
		} 
		if(_frameCount < FRAME_START_TRIPPLE_CACTUS){			
			trace(F("framecount < 600"));
			return randomType(ObstacleType::DoubleCactus);
		} 
		if(_frameCount < FRAME_START_PTERODACTYL){			
			trace(F("framecount < 900"));
			return randomType(ObstacleType::TripleCactus);
		} 		
		trace(F("framecount > 900"));
		return randomType(ObstacleType::count);		
	}	
	void spawnObstacle(){
		trace(F("spawn obstacle"));
		_nextSpawn = random(OBSTACLE_SPAWN_DELAY_MIN, OBSTACLE_SPAWN_DELAY_MAX);		
		for(uint8_t i = 0; i < NUMBER_OF_OBSTACLES; ++i){
			if(_obstacles[i].enabled()){ continue; } //look for an unused obstacle
			_obstacles[i].spawn(WIDTH - 1, CACTUS_GROUND_LEVEL, getNextType());
			return;			
		}
	}
public:	
	Obstacles(){		
		reset();
	};
	void reset() {	
		_frameCount = 0;
		_nextSpawn = OBSTACLE_SPAWN_DELAY_MIN;
		for(uint8_t i = 0; i < NUMBER_OF_OBSTACLES; ++i){
			_obstacles[i].disable();
		}
	}
	void update(){
		_frameCount++;
		if(--_nextSpawn == 0){
			spawnObstacle();
		}		
		for(uint8_t i = 0; i < NUMBER_OF_OBSTACLES; ++i){
			if(_obstacles[i].enabled()){
				_obstacles[i].update();
			}
		}
	};
	void render() const{
		for(uint8_t i = 0; i < NUMBER_OF_OBSTACLES; ++i){
			if(_obstacles[i].enabled()){
				_obstacles[i].render();
			}
		}
	};
	bool collidesWith(const Player& dino) const{
		for(uint8_t i = 0; i < NUMBER_OF_OBSTACLES; i++){
			if(_obstacles[i].enabled() && _obstacles[i].collidesWith(dino)){
				return true;
			}
		}
		return false;
	}
};
#endif //OBSTACLES_H