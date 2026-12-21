#pragma once
#include <PxPhysicsAPI.h>
#include <vector>

#include "Vector3D.h"
#include "RenderUtils.hpp"

class DibujoMuelle
{
public:
	DibujoMuelle(float r);
	~DibujoMuelle();

	void actualizar(Vector3D ancla, const physx::PxTransform& poseObjetivo, float l0, float mitadCaja, bool colgado);
private:
	static constexpr int N = 12;

	float radio;

	physx::PxTransform _puntos[N];
	RenderItem* _items[N];
};

