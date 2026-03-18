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


class Projectile {
	public:
		// Creates a new projectile with the given values and adds it to the projectile list
		Projectile(double tankX, double tankY, double clickX, double clickY, PROJECTILE type) {
			double x = tankX, y = tankY;
			double vx = clickX - tankX, vy = clickY - tankY;
			normalize(&vx, &vy);
			createProjectileHelper(x, y, vx, vy, type);
		}

		static void removeProjectile(int id) {
			removeProjectileHelper(id);
		}

	private:
		double x;
		double y;
		double vx;
		double vy;
		PROJECTILE type;
		int id;

		void moveProjectile(float delta) {
			double distance = delta * projectileSpeed(type);
			x += distance * vx;
			y += distance * vy;
		}

		// Draw using x,y as the center of the projectile
		void drawProjectile() {
			int size = projectileSize(type);
			double tlx = x - size / 2.0;
			double tly = y - size / 2.0;
			Color color = projectileColor(type);
			DrawRectangle((int)tlx, (int)tly, size, size, color);
		}

		char offScreen() {
			float mapX = getMapX();
			float mapY = getMapY();
			return x > mapX || x < 0 || y > mapY || y < 0;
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

		// Takes 2 float pointers to the vector between the tank and the click of the projectile
		// And divides them by their length so they lie on the unit circle
		static void normalize(double* vx, double* vy) {
			double len = sqrt(*vx * *vx + *vy * *vy);
			*vx /= len;
			*vy /= len;
		}
};

void createProjectiles() {
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		double clickX = (double)GetMouseX();
		double clickY = (double)GetMouseY();
		double tankX = getPlayerX();
		double tankY = getPlayerY();
		Projectile proj = Projectile(tankX, tankY, clickX, clickY, BULLET);
		// Add proj to proj list
	}
}

void drawProjectiles() {
	for (projectiles_ll_t* proj_ll = getProjectiles(); proj_ll != NULL; proj_ll = proj_ll->next) {
		drawProjectile(proj_ll->proj);
	}
}

void verifyProjectiles() {
	projectiles_ll_t* next;
	for (projectiles_ll_t* proj_ll = getProjectiles(); proj_ll != NULL; proj_ll = next) {
		next = proj_ll->next;
		if (offScreen(proj_ll->proj)) {
			removeProjectile(proj_ll->proj->id);
		}
	}
}

void moveProjectiles(float delta) {
	for (projectiles_ll_t* proj_ll = getProjectiles(); proj_ll != NULL; proj_ll = proj_ll->next) {
		moveProjectile(delta);
	}
	verifyProjectiles();
	drawProjectiles();
}
