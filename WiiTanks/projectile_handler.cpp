#include <stdlib.h>	// used to free memory
#include <raylib.h>
#include "math.h"

#include "projectile_handler.h"
#include "projectiles.h"
#include "playerTank.h"

ProjectileHandler::ProjectileHandler(PlayerTank* tank) {	// Create the first element to be allocated, but fields NULL
	head = NULL;
	tail = head;
	id = 0;
	this->tank = tank;
	maxProjectiles = 5;
	curProjectiles = 0;
}

ProjectileHandler::~ProjectileHandler() {	// Deconstructor
	Node* next;											// Save the pointer to the next node
	for (Node* cur = head; cur != NULL; cur = next) {	// Deallocate all the nodes and projectiles
		next = cur->next;
		free(cur);
	}
}

void ProjectileHandler::add(Projectile* proj) {
	proj->id = getId();
	Node* node = new Node(proj, tail);
	if (tail != NULL) tail->next = node;
	tail = node;
	if (head == NULL) head = node;
}

void ProjectileHandler::remove(Projectile *proj) {
	Node* node = find(proj->id);
	if (node == NULL) return;	// proj is not in the list
	curProjectiles--;
	Node* prev = node->prev;	// save these
	Node* next = node->next;
	if (prev != NULL) {
		prev->next = next;
	}
	else {	// node is head
		head = next;
	}
	if (next != NULL) {
		next->prev = prev;
	}
	else {	// node is tail
		tail = prev;
	}
	free(node);	// Release the memory!
}

void ProjectileHandler::createProjectiles() {
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		if (curProjectiles >= maxProjectiles) return;
		curProjectiles++;
		double playerX = this->tank->getPlayerX();
		double playerY = this->tank->getPlayerY();
		double mouseX = GetMouseX();
		double mouseY = GetMouseY();
		double vx, vy;
		calculateVector(playerX, playerY, mouseX, mouseY, &vx, &vy);
		Bullet* proj = new Bullet(playerX, playerY, vx, vy);
		this->add(proj);
	}
}

void ProjectileHandler::updateProjectiles (float delta) {
	Node* next;
	for (Node* cur = head; cur != NULL; cur = next) {
		next = cur->next;
		bool remove = cur->proj->update(delta);
		if (remove) {
			this->remove(cur->proj);
		}
	}
}

void ProjectileHandler::drawProjectiles() {
	for (Node* cur = head; cur != NULL; cur = cur->next) {
		cur->proj->draw();
	}
}

Node* ProjectileHandler::find(int id) {
	Node* cur = head;
	// Iterate through the linked list until we find the id or reach the end
	for (; cur != NULL && cur->proj->id != id; cur = cur->next);
	return cur;
}

void ProjectileHandler::calculateVector(double originX, double originY, double aimX, double aimY, double* vx, double* vy) {
	double dx = aimX - originX;
	double dy = aimY - originY;
	double len = sqrt(dx * dx + dy * dy);
	*vx = dx / len;
	*vy = dy / len;
}

int ProjectileHandler::getId() {
	return id++;
}

Node::Node(Projectile* proj, Node *prev) {
	this->proj = proj;
	this->next = NULL;	// Assume Node is at the end of the list
	this->prev = prev;
}

Node::~Node() {	// deconstructor, free only proj
	free(proj);
}
