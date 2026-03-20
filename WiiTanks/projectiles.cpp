#include "projectiles.h"
#include "map.h"

Projectile::Projectile(double x, double y, double vx, double vy) {
	this->x = x, this->y = y;
	this->vx = vx, this->vy = vy;
}

Projectile::~Projectile() {	// deconstructor
	// All fields are primatives, no work to do
}

// Updates the position of the particle with respect to delta time
// Returns true if the particle should be removed, false otherwise
bool Projectile::update(float delta) {
	this->x += this->vx * this->speed * delta;
	this->y += this->vy * this->speed * delta;
	if (Projectile::isDestroyed()) {
		return true;
	}
	return false;
}

void Projectile::draw() {
	DrawRectangle((int)(this->x - this->size / 2), (int)(this->y - this->size / 2), (int)this->size, (int)this->size, this->color);
}

bool Projectile::isDestroyed() {
	double leftX = 0;
	double rightX = getMapX();
	double topY = 0;
	double bottomY = getMapY();
	return this->x < leftX || this->x > rightX || this->y < topY || this->y > bottomY;
}

Bullet::Bullet (double x, double y, double vx, double vy) // This is how cpp implements calling the "super()" constructor
	: Projectile (x, y, vx, vy) {				 // You have to specify which Class to use the constructor from
	this->speed = Bullet::SPEED;
	this->size = Bullet::SIZE;
	this->color = Bullet::COLOR;
	this->bounces = Bullet::BOUNCES;
}

Mine::Mine (double x, double y, double vx, double vy)
	: Projectile(x, y, vx, vy) {
	this->speed = Mine::SPEED;
	this->size = Mine::SIZE;
	this->color = Mine::COLOR;
	this->bounces = Mine::BOUNCES;
}

Missile::Missile(double x, double y, double vx, double vy)
	: Projectile(x, y, vx, vy) {
	this->speed = Missile::SPEED;
	this->size = Missile::SIZE;
	this->color = Missile::COLOR;
	this->bounces = Missile::BOUNCES;
}
