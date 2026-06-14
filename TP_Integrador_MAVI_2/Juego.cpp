#include "Juego.h"
#include "raylib.h"
#include <box2d.h>
#include "Joints.h"
#include "Objetos.h"
#include <vector>

Juego::Juego(int alto, int ancho) : world(b2Vec2(0.0f, 9.81f)) {//Constructor de la clase Juego, inicializa el mundo Box2D con gravedad
	

	InitWindow(ancho, alto, "TP Integrador De MAVI 2");
	SetTargetFPS(60);

	disparo = true;

	angulo_maximo = 50.0f;

	fuerza = 300.0f;

	nivel_fuerza = 1.0f;

	personaje.crear_objetos(world, b2Vec2(3.0f, 17.0f),b2Vec2(1.0f, 1.0f), false, GREEN);
	base.crear_objetos(world, b2Vec2(7.0f, 17.5f), b2Vec2(1.0f, 1.0f), true, BROWN);
	brazo.crear_objetos(world, b2Vec2(3.0f, 18.0f), b2Vec2(1.0f, 1.0f), false, DARKBROWN);
	piso.crear_objetos(world, b2Vec2(25.0f, 20.0f), b2Vec2(30.0f, 1.0f), true, GRAY);
	pared.crear_objetos(world, b2Vec2(26.0f, 20.0f), b2Vec2(1.0f, 30.0f), true, GRAY);

}

void Juego::crearJoints() {//Creacion de los Joints que se utilizan para conectar los objetos en el mundo Box2D


	conexion1.conexion_joints(world, base.obtenerCuerpo(), brazo.obtenerCuerpo(), 1);
	conexion2.conexion_joints(world, base.obtenerCuerpo(), brazo.obtenerCuerpo(), 2);
	
}

void Juego::actualizar() {//Función para actualizar el estado del juego, incluyendo la lógica de disparo y la actualización del mundo

	world.Step(1.0f / 60.0f, 6, 2);

	b2Vec2 pos = personaje.obtenerPosicionX();

	if (brazo.angulo() > angulo_maximo){
		conexion3.separacion(world);
	}

	if (IsKeyPressed(KEY_UP) && angulo_maximo < 95.0f) {

		angulo_maximo += 5.0f;
	}
	else if (IsKeyPressed(KEY_DOWN) && angulo_maximo >20.0f) {
		angulo_maximo -= 5.0f;
	}
	else if (IsKeyPressed(KEY_LEFT) && nivel_fuerza>1.0f) {
		
		fuerza-=25.0f;
		nivel_fuerza -= 1.0f;

	}
	else if (IsKeyPressed(KEY_RIGHT) && nivel_fuerza < 8.0f){
		fuerza += 25.0f;
		nivel_fuerza += 1.0f;
	}

	if (IsKeyPressed(KEY_R)) { // ajustá este valor a tu mundo
		
		conexion1.reinicio();
		conexion2.reinicio();
		personaje.reiniciarPosicion();
		disparo = true;
	}
	if (IsKeyPressed(KEY_SPACE) && (disparo)) {
		disparo = false;
		conexion1.impulso(fuerza); // ajustá este valor a tu mundo
		conexion3.conexion_joints(world, brazo.obtenerCuerpo(), personaje.obtenerCuerpo(), 3);
	}

}

void Juego::dibujar() {//Dibujar los objetos en la pantalla
	BeginDrawing();
	ClearBackground(RAYWHITE);

	DrawText("Presiona R para reiniciar el jugador", 10, 10, 20, DARKGRAY);
	DrawText("Presiona SPACE para saltar", 10, 40, 20, DARKGRAY);
	DrawText(TextFormat("Angulo de disparo: %.0f", angulo_maximo), 10, 70, 20, DARKGRAY);
	DrawText(TextFormat("Nivel de Fuerza : %.0f", nivel_fuerza), 10, 100, 20, DARKGRAY);

	base.dibujar();
	brazo.dibujar();
	piso.dibujar();
	pared.dibujar();
	personaje.dibujar();
	EndDrawing();
}
