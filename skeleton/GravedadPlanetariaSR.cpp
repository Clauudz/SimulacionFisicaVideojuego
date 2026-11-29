#include "GravedadPlanetariaSR.h"

#include <iostream>

GravedadPlanetariaSR::GravedadPlanetariaSR(Vector3D center, float mass, float radius, float e) :
	centro(center), masa(mass), radio(radius), epsilon(e)
{
}

void GravedadPlanetariaSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	Vector3D a = aceleracionEn(solido->getPosicion());
	d->addForce(a * d->getMass());
}

Vector3D GravedadPlanetariaSR::aceleracionEn(const Vector3D& punto) const
{
	Vector3D puntoACentro = centro - punto;
	float r = puntoACentro.magnitude();
	if (r > radio) return {0.f,0.f,0.f};

	float aceleracion = (G * masa) / ((r * r) + (epsilon * epsilon));
	return puntoACentro.normalize() * aceleracion;
}
