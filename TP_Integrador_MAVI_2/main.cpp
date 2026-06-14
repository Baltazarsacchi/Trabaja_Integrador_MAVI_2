#include "raylib.h"
#include <box2d.h>
#include "raylib.h"
#include "Juego.h"

using namespace std;

int main() {


	Juego juego(600, 800);

	juego.crearJoints();

	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		
		juego.actualizar();
		juego.dibujar();

	}

	CloseWindow();

	return 0;
}