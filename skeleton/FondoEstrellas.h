#pragma once
#include <PxPhysicsAPI.h>
#include <vector>
#include "Distribucion.h"
#include "Vector3D.h"
#include "RenderUtils.hpp"

class FondoEstrellas {
public:
	FondoEstrellas();
	~FondoEstrellas();
private:
	static constexpr int N = 200;
	physx::PxTransform _pos[N];
	RenderItem* _items[N];
};

