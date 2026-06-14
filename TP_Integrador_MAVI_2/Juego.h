#ifndef JUEGO_H
#define JUEGo_H
#include "raylib.h"
#include <box2d.h>
#include "Joints.h"
#include "Objetos.h"
#include <vector>

using namespace std;
class Juego {


private:

	bool disparo;

	float fuerza;
	float nivel_fuerza;
	float angulo_maximo;

	b2World world;

	b2Body* suelo;

	Objetos personaje;
	Objetos base;
	Objetos brazo;
	Objetos piso;
	Objetos pared;
	
	Joints conexion1;
	Joints conexion2;
	Joints conexion3;
	

public:

	Juego(int alto, int ancho);

	void crearJoints();
	void actualizar();
	void dibujar();



};



#endif
