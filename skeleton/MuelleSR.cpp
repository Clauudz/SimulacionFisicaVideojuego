#include "MuelleSR.h"

MuelleSR::MuelleSR(Vector3D pos, float k, float reposo, float b) :
	anclaPos(pos), k(k), longReposo(reposo), amortiguamiento(b)
{
}

void MuelleSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	Vector3D dist = anclaPos - solido->getPosicion();
	float longitud = dist.magnitude();
	if (longitud < 1e-6f) return;

	d->addForce(dist.normalize() * (longitud - longReposo) * k - amortiguamiento * d->getLinearVelocity());
}
