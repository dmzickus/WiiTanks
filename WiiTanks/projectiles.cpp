#include <raylib.h>

// Generic Projectile Class
// Note: Do not create a Projectile Object, but a Projectile subclass
class Projectile {
public:
	double x;	// Center x-coord
	double y;	// Center y-coord
	double vx;
	double vy;
	int id;

	Projectile(double x, double y, double vx, double vy) {
		this->x = x, this->y = y;
		this->vx = vx, this->vy = vy;
	}

	~Projectile() {	// deconstructor
		// All fields are primatives, no work to do
	}

	void update(float delta) {
		this->x += this->vx * this->speed * delta;
		this->y += this->vy * this->speed * delta;
	}

	void draw() {
		DrawRectangle((int)(this->x - this->size / 2), (int)(this->y - this->size / 2), (int)this->size, (int)this->size, this->color);
	}

protected:
	double speed;
	double size;
	Color color;
	int bounces;
};

// Bullet Class Inheirits from Projectile
class Bullet : public Projectile {
public:
	static const int SPEED = 100;
	static const int SIZE = 10;
	Color COLOR = RED;	// No const or static Color :(
	static const int BOUNCES = 1;

	Bullet (double x, double y, double vx, double vy) // This is how cpp implements calling the "super()" constructor
		: Projectile (x, y, vx, vy) {				 // You have to specify which Class to use the constructor from
		this->speed = SPEED;
		this->size = SIZE;
		this->color = COLOR;
		this->bounces = BOUNCES;
	}
};

class Mine : public Projectile {
public:
	static const int SPEED = 0;
	static const int SIZE = Bullet::SIZE * 2;
	Color COLOR = GREEN;
	static const int BOUNCES = 0;

	Mine (double x, double y, double vx, double vy)
		: Projectile(x, y, vx, vy) {
		this->speed = SPEED;
		this->size = SIZE;
		this->color = COLOR;
		this->bounces = BOUNCES;
	}
};

class Missile : public Projectile {
public:
	static const int SPEED = Bullet::SPEED * 2;
	static const int SIZE = (int) Bullet::SIZE * 1.5;
	Color COLOR = YELLOW;
	static const int BOUNCES = 0;

	Missile(double x, double y, double vx, double vy)
		: Projectile(x, y, vx, vy) {
		this->speed = SPEED;
		this->size = SIZE;
		this->color = COLOR;
		this->bounces = BOUNCES;
	}
};