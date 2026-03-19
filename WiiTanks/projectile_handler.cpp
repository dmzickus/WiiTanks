#include <stdlib.h>
#include "Projectiles.cpp"

class ProjectileHandler {
public:
	int id;
	Node* head;
	Node* tail;

	ProjectileHandler() {	// Create the first element to be allocated, but fields NULL
		head = NULL;
		tail = head;
		id = 0;
	}

	~ProjectileHandler() {	// Deconstructor
		Node* next;											// Save the pointer to the next node
		for (Node* cur = head; cur != NULL; cur = next) {	// Deallocate all the nodes and projectiles
			next = cur->next;
			free(cur);
		}
	}

	// Add the given projectile to the end of the list
	// Nota Bene: If a Projectile is Added to the list more than once
		// It will haunt the list for the rest of time >:^()
		// Will fix later (maybe)
	void add(Projectile* proj) {
		proj->id = getId();
		Node* node = new Node(proj, tail);
		tail = node;
	}

	// Remove the projectile with the given id from the list
	void remove(Projectile *proj) {
		Node* node = find(proj->id);
		if (node == NULL) return;	// proj is not in the list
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

	// Calls update on all Particles in the list
	void updateParticles(float delta) {
		for (Node* cur = head; cur != NULL; cur = cur->next) {
			cur->proj->update(delta);
		}
	}

	// Calls draw on all particles in the list
	void drawParticles() {
		for (Node* cur = head; cur != NULL; cur = cur->next) {
			cur->proj->draw();
		}
	}

private:
	// Returns the node with the 
	Node* find(int id) {
		Node* cur = head;
		// Iterate through the linked list until we find the id or reach the end
		for (; cur != NULL && cur->proj->id != id; cur = cur->next);
		return cur;
	}

	// Return and increment the unique id counter
	int getId() {
		return id++;
	}
};

static class Node {
public:
	Projectile* proj;
	Node* next;
	Node* prev;

	Node(Projectile* proj, Node *prev) {
		this->proj = proj;
		this->next = NULL;	// Assume Node is at the end of the list
		this->prev = prev;
	}

	~Node() {	// deconstructor, free only proj
		free(proj);
	}
};