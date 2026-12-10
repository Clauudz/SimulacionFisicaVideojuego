#pragma once
#include "Vector3D.h"

struct Limites {
	Vector3D min;
	Vector3D max;

	bool contiene(const Vector3D& p) const {
		if (p.x < min.x || p.x > max.x) return false;
		if (p.y < min.y || p.y > max.y) return false;
		if (p.z < min.z || p.z > max.z) return false;
		return true;
	}
};