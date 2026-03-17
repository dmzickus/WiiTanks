#ifndef PROJECTILES_H
#define PROJECTILES_H

typedef enum {
	BULLET,
	MISSILE,
	MINE
} PROJECTILE;

typedef struct {
	float x;
	float y;
	float vx;
	float vy;
	PROJECTILE type;
	int id;
} projectile_t;

void moveProjectiles(float delta);
void createProjectiles();

#endif