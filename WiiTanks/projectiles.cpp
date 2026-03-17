#include "projectiles.h"

#include <math.h>
#include <raylib.h>
#include "projectiles_ll.h"
#include "player.h"
#include "map.h"

#define BULLET_SIZE 10
#define MISSILE_SIZE 20
#define MINE_SIZE 15

#define BULLET_SPEED 500
#define MISSILE_SPEED 1000
#define MINE_SPEED 0

static void drawProjectile(projectile_t *proj);
// Entry point for external usage of drawing Projectiles
static void drawProjectiles() {
	for (projectiles_ll_t* proj_ll = getProjectiles(); proj_ll != NULL; proj_ll = proj_ll->next) {
		drawProjectile(proj_ll->proj);
	}
}

static char offScreen(projectile_t* proj);
void removeProjectile(int id);
static void verifyProjectiles() {
	projectiles_ll_t* next;
	for (projectiles_ll_t* proj_ll = getProjectiles(); proj_ll != NULL; proj_ll = next) {
		next = proj_ll->next;
		if (offScreen(proj_ll->proj)) {
			removeProjectile(proj_ll->proj->id);
		}
	}
}

static char offScreen(projectile_t* proj) {
	float mapX = getMapX();
	float mapY = getMapY();
	return proj->x > mapX || proj->x < 0 || proj->y > mapY || proj->y < 0;
}

static void moveProjectile(projectile_t *proj, float delta);
void moveProjectiles(float delta) {
	for (projectiles_ll_t* proj_ll = getProjectiles(); proj_ll != NULL; proj_ll = proj_ll->next) {
		moveProjectile(proj_ll->proj, delta);
	}
	verifyProjectiles();
	drawProjectiles();
}

static int createProjectile(double tankX, double tankY, double clickX, double clickY, PROJECTILE type);
void createProjectiles() {
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		double clickX = (double)GetMouseX();
		double clickY = (double)GetMouseY();
		double tankX = getPlayerX();
		double tankY = getPlayerY();
		int id = createProjectile(tankX, tankY, clickX, clickY, BULLET);
	}
}

static void normalize(double* vx, double* vy);
// Creates a new projectile with the given values and adds it to the projectile list
static int createProjectile(double tankX, double tankY, double clickX, double clickY, PROJECTILE type) {
	double x = tankX, y = tankY;
	double vx = clickX - tankX, vy = clickY - tankY;
	normalize(&vx, &vy);
	return createProjectileHelper(x, y, vx, vy, type);
}

void removeProjectile(int id) {
	removeProjectileHelper(id);
}

static int projectileSize(PROJECTILE type) {
	int size;
	switch (type) {
	case BULLET:
		size = BULLET_SIZE;
		break;
	case MISSILE:
		size = MISSILE_SIZE;
		break;
	case MINE:
		size = MINE_SIZE;
		break;
	default:
		size = -1;
		break;
	}
	return size;
}

static Color projectileColor(PROJECTILE type) {
	Color color;
	switch (type) {
	case BULLET:
		color = RED;
		break;
	case MISSILE:
		color = BLUE;
		break;
	case MINE:
		color = GREEN;
		break;
	default:
		color = YELLOW;
		break;
	}
	return color;
}

// Draw using x,y as the center of the pojectile
static void drawProjectile(projectile_t* proj) {
	int size = projectileSize(proj->type);
	double lx = proj->x - size / 2.0;
	double ty = proj->y - size / 2.0;
	Color color = projectileColor(proj->type);
	DrawRectangle((int)lx, (int)ty, size, size, color);
}

static int projectileSpeed(PROJECTILE type) {
	int speed;
	switch (type) {
		case BULLET:
			speed = BULLET_SPEED;
			break;
		case MISSILE:
			speed = MISSILE_SPEED;
			break;
		case MINE:
			speed = MINE_SPEED;
			break;
		default:
			speed = 0;
			break;
	}
	return speed;
}

static void moveProjectile(projectile_t *proj, float delta) {
	double distance = delta * projectileSpeed(proj->type);
	proj->x += distance * proj->vx;
	proj->y += distance * proj->vy;
}

// Takes 2 float pointers to the vector between the tank and the click of the projectile
// And divides them by their length so they lie on the unit circle
static void normalize(double *vx, double *vy) {
	double len = sqrt(*vx * *vx + *vy * *vy);
	*vx /= len;
	*vy /= len;
}
