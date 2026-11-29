#pragma once
#include <PxPhysicsAPI.h>
#include <vector>

#include "Vector3D.h"
#include "RenderUtils.hpp"
#include "Planeta.h"

class Prediccion
{
public:
	Prediccion(float r);
	~Prediccion();

	void calcular(Vector3D pos, Vector3D vel, const std::vector<Planeta>& planetas);

private:
	static constexpr int N_PASOS = 90;
	static constexpr int CADA = 3; //dibujar uno cada 3 pasos
	static constexpr int N_PUNTOS = N_PASOS / CADA;
	static constexpr float RADIO_PUNTOS = 0.15f;

	float radioProyectil;

	physx::PxTransform _puntos[N_PUNTOS];
	RenderItem* _items[N_PUNTOS];
};

