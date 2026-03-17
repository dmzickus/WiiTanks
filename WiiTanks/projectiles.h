#ifndef PROJECTILES_H
#define PROJECTILES_H

typedef enum {
	BULLET,
	MISSILE,
	MINE
} PROJECTILE;

typedef struct {
	double x;
	double y;
	double vx;
	double vy;
	PROJECTILE type;
	int id;
} projectile_t;

void moveProjectiles(float delta);
void createProjectiles();

#endif