#pragma once
#include "Practica5/GeneradorFuerzaSR.h"
#include "Vector3D.h"

class NebulosaSR : public GeneradorFuerzaSR
{
private:
	Vector3D centro;
	float radio;
	float k1;
	float k2;
public:
	NebulosaSR(Vector3D center, float radius, float k1, float k2);
	void updateForce(SolidoRigido* solido) override;
};

