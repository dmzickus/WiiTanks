#include "projectiles_ll.h"

#include <stdlib.h>
#include "projectiles.h"


class Particle_LL {
	public:
		// Private variables to this file
		static int curId = 0;
		static Projectile head = NULL;

		Projectile getProjectiles() {
			return head;
		}

		// Creates a new projectile with the given values and adds it to the projectile list
		int createProjectileHelper(float x, float y, float vx, float vy, PROJECTILE type) {
			// Malloc space for it
			Projectile proj = Projectile();
			// Set relevant fields
			proj->x = x; proj->y = y;
			proj->vx = vx; proj->vy = vy;
			proj->type = type;
			// Assign unique id
			proj->id = nextId();
			// Add it to the list
			addProjectile(proj);
			return proj->id;
		}

		// Adds given projectile to the end of the projectile list
		static void addProjectile(projectile_t* proj) {
			// If first projectile, set head to be this one
			if (head == NULL) {
				head = (projectiles_ll_t*)malloc(sizeof(projectiles_ll_t));
				head->proj = proj;
				head->next = NULL;
				return;
			}
			// Otherwise go until we reach the end of the list
			projectiles_ll_t* cur = head;
			while (cur->next != NULL) {
				cur = cur->next;
			}
			// Create a new element and set relevant fields
			cur->next = (projectiles_ll_t*)malloc(sizeof(projectiles_ll_t));
			cur->next->proj = proj;
			cur->next->next = NULL;
		}

		void removeProjectileHelper(int id) {
			projectiles_ll_t* cur = head;
			projectiles_ll_t* prev = NULL;
			while (cur != NULL && cur->proj->id != id) {
				prev = cur;
				cur = cur->next;
			}
			if (cur == NULL) {	// Projectile does not exist or empty list
				return;
			}
			else {	// Cur has the relevant projectile
				// Free its projectile
				free(cur->proj);
				projectiles_ll_t* old = cur;
				// No longer point to the ll entry
				if (prev != NULL) {	// middle element
					prev->next = cur->next;
				}
				else {	// first element
					head = cur->next;
				}
				// Free the ll entry
				free(old);
			}
		}

	private:
		static int nextId() {
			return curId++;	// returns id of projectile, then increments it
		}
};
