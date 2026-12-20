#include "Prediccion.h"
#include "GravedadPlanetariaSR.h"

Prediccion::Prediccion(float r) : radioProyectil(r)
{
	physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(RADIO_PUNTOS));
	for (int i = 0; i < N_PUNTOS; ++i) {
		_puntos[i] = physx::PxTransform(physx::PxIdentity);
		_items[i] = new RenderItem(shape, &_puntos[i], Vector4(0.180f, 0.545f, 0.341f, 1.0f)); //verde grisaceo
	}
}

Prediccion::~Prediccion()
{
	for (auto& i : _items) {
		i->release();
		i = nullptr;
	}
}

void Prediccion::calcular(Vector3D pos, Vector3D vel, const std::vector<Planeta>& planetas)
{
	const float dt = 1.f / 60.f;//el mismo paso que physx
	int punto = 0; // siguiente punto por colocar
	bool choca = false;

	int paso = 1;
	float recorrido = 0.f;
	float siguientePunto = SEPARACION;
	while (paso <= N_PASOS && !choca && recorrido < LONGITUD_MAX) {

		//la aceleracion total empieza en cero y suma la de cada planeta
		Vector3D a(0.f, 0.f, 0.f);
		for (const Planeta& pl : planetas) {
			a += pl.gravedad->aceleracionEn(pos);
		}

		//aqui euler semiimplicito, asiq primero la velocidad, luego la posicion
		vel = vel + a * dt;
		pos = pos + vel * dt;

		recorrido += (vel * dt).magnitude();

		// choca?
		for (const Planeta& pl : planetas) {
			if ((pos - pl.centro).magnitude() < pl.radio + radioProyectil) choca = true;
		}

		if (recorrido >= siguientePunto && punto < N_PUNTOS) {
			_puntos[punto].p = pos;
			++punto;
			siguientePunto += SEPARACION;   // LONGITUD_MAX / N_PUNTOS
		}

		paso++;
	}

	//si no se usan todos los puntos, se van fuera de la vista, por ej:
	for (; punto < N_PUNTOS; ++punto) {
		_puntos[punto].p = physx::PxVec3(0.f, -1000.f, 0.f);
	}
}
