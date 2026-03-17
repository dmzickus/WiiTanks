#ifndef PROJECTILES_LL_H
#define PROJECTILES_LL_H

#include "projectiles.h"

typedef struct projectiles_ll {
	projectile_t* proj;
	struct projectiles_ll* next;
} projectiles_ll_t;

projectiles_ll_t* getProjectiles();
int createProjectileHelper(float x, float y, float vx, float vy, PROJECTILE type);
void removeProjectileHelper(int id);


#endif