#include "DibujoMuelle.h"

DibujoMuelle::DibujoMuelle(float r) : radio(r)
{
	physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(radio));
	for (int i = 0; i < N; ++i) {
		_puntos[i] = physx::PxTransform(physx::PxIdentity);
		_items[i] = new RenderItem(shape, &_puntos[i], Vector4(0.66f, 0.68f, 0.70f, 1.f)); //gris metalico
	}
}

DibujoMuelle::~DibujoMuelle()
{
	for (auto& i : _items) {
		i->release();
		i = nullptr;
	}
}

void DibujoMuelle::actualizar(Vector3D ancla, const physx::PxTransform& poseObjetivo, float l0, float mitadCaja, bool colgado)
{
	float signo = colgado ? -1.f : 1.f;

	Vector3D arriba = poseObjetivo.q.rotate(physx::PxVec3(0.f, 1.f, 0.f)) * signo;
	Vector3D p0 = ancla;
	Vector3D p1 = p0 + Vector3D(0.f, signo * l0/3.f, 0.f);
	Vector3D p3 = poseObjetivo.p - arriba * mitadCaja;   // centro de la caja - arriba * mitadCaja
	Vector3D p2 = p3 - arriba * (l0/3.f);   // p3 - arriba * (l0/3)

	for (int i = 0; i < N; ++i) {
		float t = static_cast<float>(i) / (N - 1);
		float u = 1.f - t;

		_puntos[i].p = p0 * (u * u * u) + p1 * (3.f * u * u * t) + p2 * (3.f * u * t * t) + p3 * (t * t * t);
	}
}
