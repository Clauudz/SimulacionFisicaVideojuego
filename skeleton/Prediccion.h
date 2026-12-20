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
	static constexpr int N_PASOS = 600;
	static constexpr int CADA = 3; //dibujar uno cada 3 pasos
	static constexpr int N_PUNTOS = 20;
	static constexpr float RADIO_PUNTOS = 0.15f;
	static constexpr float LONGITUD_MAX = 25.f;
	static constexpr float SEPARACION = LONGITUD_MAX / N_PUNTOS;

	float radioProyectil;

	physx::PxTransform _puntos[N_PUNTOS];
	RenderItem* _items[N_PUNTOS];
};

