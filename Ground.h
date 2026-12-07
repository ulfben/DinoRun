#ifndef GROUND_H
#define GROUND_H
#include "Globals.h"
enum GroundType{
	Flat,
	Bump,
	Hole,
};
class Ground{
	uint8_t _scroll = 0; //how far the first tile has scrolled off screen
	GroundType _tiles[NUMBER_OF_GROUND_TILES];
	static GroundType getRandomTile(){
		const byte type = random(0, 6);
		if(type < 4){
			return GroundType::Flat;
		} else if(type < 5){
			return GroundType::Bump;
		}
		return GroundType::Hole;				
	}
public:
	Ground(){
		for(uint8_t i = 0; i < NUMBER_OF_GROUND_TILES; ++i){
			_tiles[i] = getRandomTile();
		}
	}
	void update(){		
		if(++_scroll < GROUND_TILE_WIDTH){ return; } //check if we've scrolled an entire tile off screen
		_scroll = 0;		
		const uint8_t lastIndex = NUMBER_OF_GROUND_TILES - 1;
		for(uint8_t i = 0; i < lastIndex; ++i){
			_tiles[i] = _tiles[i+1]; //move all tiles "up" one slot
		};		
		_tiles[lastIndex] = getRandomTile();
	}
	void render() const{		
		for(uint8_t i = 0; i < NUMBER_OF_GROUND_TILES; ++i){
			Sprites::drawSelfMasked((i * GROUND_TILE_WIDTH) - _scroll, GROUND_LEVEL, ground_images[_tiles[i]], 0);
		}
	};
};
#endif //GROUND_H