#include "projectiles.h"

Projectile::Projectile(double x, double y, double vx, double vy) {
	this->x = x, this->y = y;
	this->vx = vx, this->vy = vy;
}

Projectile::~Projectile() {	// deconstructor
	// All fields are primatives, no work to do
}

void Projectile::update(float delta) {
	this->x += this->vx * this->speed * delta;
	this->y += this->vy * this->speed * delta;
}

void Projectile::draw() {
	DrawRectangle((int)(this->x - this->size / 2), (int)(this->y - this->size / 2), (int)this->size, (int)this->size, this->color);
}

Bullet::Bullet (double x, double y, double vx, double vy) // This is how cpp implements calling the "super()" constructor
	: Projectile (x, y, vx, vy) {				 // You have to specify which Class to use the constructor from
	this->speed = SPEED;
	this->size = SIZE;
	this->color = COLOR;
	this->bounces = BOUNCES;
}

Mine::Mine (double x, double y, double vx, double vy)
	: Projectile(x, y, vx, vy) {
	this->speed = SPEED;
	this->size = SIZE;
	this->color = COLOR;
	this->bounces = BOUNCES;
}

Missile::Missile(double x, double y, double vx, double vy)
	: Projectile(x, y, vx, vy) {
	this->speed = SPEED;
	this->size = SIZE;
	this->color = COLOR;
	this->bounces = BOUNCES;
}
