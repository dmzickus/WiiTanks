#include "map.h"

//map width and height in blocks/grid squares
const int mapWidth = 16; //16 blocks default
const int mapHeight = 9; //9 blocks default

//size of each individual block on the grid
float blockSize;

const Color mapColor = WHITE;

enum blockType {
	AIR,
	SOLID,
	BREAKABLE,
	PIT
};

blockType mapMatrix[mapWidth][mapHeight];

//class for blocks, 4 different block types: Air, Solid, Breakable, Pit
class Block {
	private:
		blockType Type;
		Color color;
};

float getMapX() {
	return mapWidth * blockSize;
}

float getMapY() {
	return mapHeight * blockSize;
}

// initializes map by adding solid edges, filling middle with air
void initMap() {
	for (int i = 0; i < mapWidth; i++) {
		for (int j = 0; j < mapHeight; j++) {
			if (i == 0 || j == 0 || i == mapWidth - 1 || j == mapHeight - 1) {
				mapMatrix[i][j] = SOLID;
			}
			else {
				mapMatrix[i][j] = AIR;
			}
		}
	}
}


// draws map for players at 0,0
void drawMap() {
	//set blocksize based on render size
	blockSize = GetRenderHeight() / 10.0f; // TWEAK THESE VALUES THEYRE ARBITRARY RN

	for (int i = 0; i < mapWidth; i++) {
		for (int j = 0; j < mapHeight; j++) {

			//color of tiles
			Color tileColor = BLANK;

			//switch to draw and determine what color we are picking
			switch (mapMatrix[i][j]) {
				case AIR:
					break;
				case SOLID:
					tileColor = BROWN;
					break;
				case BREAKABLE:
					tileColor = ORANGE;
					break;
				case PIT:
					tileColor = YELLOW;
					break;
			}
			// Convert grid coords to pixel coords
			float x = i * blockSize;
			float y = j * blockSize;

			//draw grid lines
			DrawRectangleLines((int)x, (int)y, (int)blockSize, (int)blockSize, GRAY);

			//Draw map
			DrawRectangle((int)x, (int)y, (int)blockSize, (int)blockSize, tileColor);

		}
	}
}