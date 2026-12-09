#pragma once
#include "Vector3D.h"
#include "Particula.h"
#include "Distribucion.h"
#include "ForceGenerator.h"

class Generador
{
private:
	physx::PxTransform pos;
	Vector3D vel;

	Distribucion* dVel;
	Distribucion* dPos;
	Distribucion* tVida;
	Distribucion* dMasa;

	float masaModelo;
	float dampModelo;

	Distribucion* dist;

	float radioModelo = 0.4f;

	Vector4 colorInicio = Vector4(0.3f, 1.f, 0.63f, 1.f); //color de siempre
	Vector4 colorFin = Vector4(0.3f, 1.f, 0.63f, 1.f);// otro igual sin degradado por defecto
	bool usarColores = false;

	std::vector<ForceGenerator*> fuerzas;
public:
	Generador(float masa, float damp, Vector3D velocidad, physx::PxTransform posicion,
		Distribucion* d, Distribucion* v, Distribucion* p, Distribucion* tiempoVida, const std::vector<ForceGenerator*>& f, Distribucion* m = nullptr);
	~Generador();
	std::vector<Particula*> generar();

	void setPosicion(Vector3D p) { pos.p = p; }
	void setRadio(float r) { radioModelo = r; }
	void setColores(Vector4 inicio, Vector4 fin) { colorInicio = inicio; colorFin = fin; usarColores = true; }
};

