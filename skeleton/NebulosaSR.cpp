#include "NebulosaSR.h"

NebulosaSR::NebulosaSR(Vector3D center, float radius, float k1, float k2) :
	centro(center), radio(radius), k1(k1), k2(k2)
{
}

void NebulosaSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	Vector3D puntoACentro = centro - solido->getPosicion();
	if (puntoACentro.magnitude() >= radio) return;

	Vector3D velRelativa = Vector3D(0.f, 0.f, 0.f) -  d->getLinearVelocity();
	Vector3D fuerza = (velRelativa * k1) + (velRelativa * velRelativa.magnitude() * k2);
	d->addForce(fuerza);
}
