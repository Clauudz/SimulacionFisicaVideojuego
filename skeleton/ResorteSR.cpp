#include "ResorteSR.h"
#include <cmath>

ResorteSR::ResorteSR(Vector3D anchor, float longReposo, float kx, float ky, float bx, float by, float kTheta, float bTheta) :
	ancla(anchor), equilibrio(anchor.x, anchor.y + longReposo, anchor.z), kx(kx), ky(ky), amortiguamientoX(bx), amortiguamientoY(by), l0(longReposo), kTheta(kTheta), bTheta(bTheta)
{
}

void ResorteSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	Vector3D pos = solido->getPosicion();
	Vector3D desp = pos - equilibrio;
	Vector3D vel = d->getLinearVelocity();

	physx::PxQuat quat = d->getGlobalPose().q;
	if (quat.w < 0.f) quat = -quat;
	float theta = 2.f * atan2(quat.z, quat.w);
	float objTheta = -atan2(desp.x, l0);
	float omega = d->getAngularVelocity().z;

	float diff = theta - objTheta;
	while (diff > physx::PxPi) diff -= 2.f * physx::PxPi;
	while (diff < -physx::PxPi) diff += 2.f * physx::PxPi;

	d->addTorque({ 0.f, 0.f, -kTheta * diff - bTheta * omega });

	Vector3D fuerza(-kx * desp.x - amortiguamientoX * vel.x, -ky * desp.y - amortiguamientoY * vel.y, 0.f);
	d->addForce(fuerza);
}
