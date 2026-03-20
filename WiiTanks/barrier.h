#pragma once
#include "raylib.h"
class Barrier
{
private:
	int topX;
	int topY;
	int width;
	int height;
public:

	Barrier() = default;

	Barrier(int topX, int topY, int width, int height);

	// draws barrier
	void draw(void);

	// given coordinates, checks if a bullet should 
	// ricoche and returns the angle in degrees to be added.
	double shouldBounce(int posX, int posY, double angle);

};

