#ifndef JOINTS_H
#define JOINTS_H
#include "box2d.h"


class Joints {

private:

	b2Joint* joints;
	b2Vec2 posicion_a;
	b2Vec2 posicion_b;
	b2Vec2 tamano_a;

	bool conexion;

public:

	Joints() : joints(nullptr) {};
	void conexion_joints(b2World& world, b2Body* bodyA, b2Body* bodyB, int tipo);
	void impulso(float fuerza);
	void reinicio();
	void separacion(b2World& world);

};

#endif 


