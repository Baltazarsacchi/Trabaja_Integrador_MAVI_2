#ifndef OBJETOS_H
#define OBJETOS_H	
#include "box2d.h"
#include "raylib.h"

const float ESCALE = 30.0f;

class Objetos {

private:

	b2Body* cuerpo;
	b2Vec2 posicion;
	b2Vec2 tamano;
	Color color;

public:

	void crear_objetos(b2World& world, b2Vec2 posicion,b2Vec2 tamano, bool esEstatico,Color col);
	b2Body* obtenerCuerpo() { return cuerpo; }
	void dibujar();
	b2Vec2 obtenerPosicionX();

	float angulo();
	void reiniciarPosicion();

};


#endif 