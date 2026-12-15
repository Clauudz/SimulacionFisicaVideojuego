#pragma once
#include "Practica5/GeneradorFuerzaSR.h"
#include "Vector3D.h"

class ResorteSR : public GeneradorFuerzaSR
{
private:

	Vector3D ancla;
	Vector3D equilibrio;
	float kx;
	float ky;
	float amortiguamientoX;
	float amortiguamientoY;
	float l0;

	float kTheta;
	float bTheta;
public:

	ResorteSR(Vector3D anchor, float longReposo, float kx, float ky, float bx, float by, float kTheta, float bTheta);
	void updateForce(SolidoRigido* solido) override;
};

