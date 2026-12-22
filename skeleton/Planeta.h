#pragma once
#include "Practica5/SolidoRigido.h"
#include "GravedadPlanetariaSR.h"

struct Planeta {
	SolidoRigido* cuerpo;
	GravedadPlanetariaSR* gravedad;
	Vector3D centro;
	float radio;
	RenderItem* atmosfera;
	float masa;
};