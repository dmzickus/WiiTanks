#ifndef PROJECTILES_H
#define PROJECTILES_H

typedef enum {
	BULLET,
	MISSILE,
	MINE
} PROJECTILE;

void moveProjectiles(float delta);
void createProjectiles();

#endif