#pragma once
#include "Practica5/GeneradorFuerzaSR.h"
#include "Vector3D.h"

class MuelleSR : public GeneradorFuerzaSR
{
private:
	Vector3D anclaPos;
	float k;
	float longReposo;
	float amortiguamiento;
public:

	MuelleSR(Vector3D pos, float k, float reposo, float b);
	void updateForce(SolidoRigido* solido) override;
};

