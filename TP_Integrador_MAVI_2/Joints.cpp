#include "Joints.h"
#include "box2d.h"
#include "raylib.h"


void Joints::conexion_joints(b2World& world, b2Body* bodyA, b2Body* bodyB, int tipo) {//Definición de la función para crear joints entre dos cuerpos

	posicion_a = bodyA->GetPosition();
	posicion_b = bodyB->GetPosition();

	tamano_a = bodyA->GetWorldCenter() + b2Vec2(0.0f, -1.0f);

	conexion = true;
	
	if (tipo == 1) {//Segun el tipo de joint que se quiera crear, se define el joint correspondiente
		b2RevoluteJointDef revoluteDef;
		
		revoluteDef.Initialize(bodyA, bodyB, tamano_a);

		joints = world.CreateJoint(&revoluteDef);
	}
	else if (tipo == 2) {
		b2DistanceJointDef distanceDef;
		distanceDef.Initialize(bodyA, bodyB, tamano_a, bodyB->GetWorldCenter());

		distanceDef.stiffness = 80.0f; // Frecuencia de oscilación
		distanceDef.damping = 5.0f; // Amortiguamiento

		joints = world.CreateJoint(&distanceDef);
	}
	else if (tipo == 3) {
		b2WeldJointDef weldDef;
		weldDef.Initialize(bodyA, bodyB, tamano_a);
		joints = world.CreateJoint(&weldDef);
	}
}
void Joints::impulso(float fuerza) {//Se le da impulso al cuerpo B del joint para que se mueva
	if (joints) {
		b2Body* bodyA = joints->GetBodyA();
		b2Body* bodyB = joints->GetBodyB();
		b2Vec2 impulse(fuerza, fuerza/3.0f); // Impulso en la dirección X
		bodyB->ApplyAngularImpulse(impulse.x, true); // Aplica el impulso al cuerpo B
	}
}

void Joints::reinicio() {//Reinicia la posición del cuerpo B del joint a su posición inicial
	if(joints) {
		b2Body* bodyA = joints->GetBodyA();
		b2Body* bodyB = joints->GetBodyB();
		bodyB->SetLinearVelocity(b2Vec2(0.0f, 0.0f)); // Detener el movimiento
		bodyB->SetTransform(posicion_b, 0.0f); // Volver a la posición inicial

		conexion = true;
	}
}

void Joints::separacion(b2World& world) {//Separa los cuerpos conectados por el joint

	if (joints) {
	world.DestroyJoint(joints);
	joints = nullptr;
	conexion = false;
    }
}