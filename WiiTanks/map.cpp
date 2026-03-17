#include "map.h"

//map width and height in blocks/grid squares
const int mapWidth = 16; //16 blocks default
const int mapHeight = 9; //9 blocks default

//size of each individual block on the grid
float blockSize;

// load textures as img
static Image airImg;
static Image solidImg;
static Image breakableImg;
static Image pitImg;

// actual textures
static Texture2D airTex;
static Texture2D solidTex;
static Texture2D breakableTex;
static Texture2D pitTex;

// make sure we dont spam textures
static bool texturesLoaded = false;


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

	// load textures once
	if (!texturesLoaded) {
		airImg = LoadImage("Textures/air.png");
		solidImg = LoadImage("Textures/solid.png");
		breakableImg = LoadImage("Textures/breakable.png");
		pitImg = LoadImage("Textures/pit.png");

		// format just in case
		ImageFormat(&airImg, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		ImageFormat(&solidImg, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		ImageFormat(&breakableImg, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
		ImageFormat(&pitImg, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

		//load from image
		airTex = LoadTextureFromImage(airImg);
		solidTex = LoadTextureFromImage(solidImg);
		breakableTex = LoadTextureFromImage(breakableImg);
		pitTex = LoadTextureFromImage(pitImg);

		//unload it for max
		UnloadImage(airImg);
		UnloadImage(solidImg);
		UnloadImage(breakableImg);
		UnloadImage(pitImg);

		texturesLoaded = true;
	}

	//set blocksize based on render size
	blockSize = GetRenderHeight() / 10.0f; //SUBJECT TO CHANGE

	for (int i = 0; i < mapWidth; i++) {
		for (int j = 0; j < mapHeight; j++) {

			// stores texture we are writing currently
			Texture2D tileTex = airTex;

			//switch to determine which texture to use
			switch (mapMatrix[i][j]) {
			case AIR:
				break;
			case SOLID:
				tileTex = solidTex;
				break;
			case BREAKABLE:
				tileTex = breakableTex;
				break;
			case PIT:
				tileTex = pitTex;
				break;
			}

			// Convert grid coords to pixel coords
			float x = i * blockSize;
			float y = j * blockSize;

			//draw grid lines
			DrawRectangleLines((int)x, (int)y, (int)blockSize, (int)blockSize, GRAY);

			//Draw map using texture
			DrawTexturePro(tileTex, {0, 0, (float)tileTex.width, (float)tileTex.height}, {x, y, blockSize, blockSize}, {0, 0}, 0.0f, WHITE);
		}
	}
}