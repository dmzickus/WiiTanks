#include "barrier.h"

Barrier::Barrier(int topX, int topY, int width, int height)
{
	this->topX = topX;
	this->topY = topY;
	this->width = width;
	this->height = height;
}

void Barrier::draw(void) {
	DrawRectangle(topX, topY, width, height, BROWN);
}

double Barrier::shouldBounce(int posX, int posY, double angle) {

}
	
