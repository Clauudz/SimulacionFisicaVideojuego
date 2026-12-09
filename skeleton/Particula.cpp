#include "Particula.h"
#include "ForceGenerator.h"
#include <algorithm>

Particula::Particula(Vector3D posi, Vector3D velo, Vector3D ac, float damp, float mass, double lifeTime, bool caja, float lado) :
	pos(posi), acc(ac), dampi(damp), posAnt(posi),masa(mass), vel(velo),
	tiempoVida(lifeTime), vidaInicial(lifeTime)
{
	physx::PxShape* shape = caja ? CreateShape(physx::PxBoxGeometry(1.f, 1.f, 1.f)) : CreateShape(physx::PxSphereGeometry(lado));
	m_item = new RenderItem(shape, &pos, colorInicio);
}

Particula::~Particula()
{
	m_item->release();
	m_item = nullptr;
}

void Particula::actualizarColor()
{
	if (vidaInicial <= 0) return;

	float f = static_cast<float>(tiempoVida / vidaInicial);
	f = std::clamp(f, 0.f, 1.f);
	m_item->color = colorFin + (colorInicio - colorFin) * f;
}

void Particula::integrate(double d, double tTotal)
{
	for (ForceGenerator* fg : fuerzas) {
		if (fg->estaActivo()) {
			fg->aplicaFuerzaAhora(this, tTotal);
		}
	}

	pos.p = pos.p + vel * d; // pos.p es la pos en la matriz
	vel = vel + acc * d;

	vel = vel * std::pow(dampi, d);
	acc = Vector3D(0, 0, 0);
	tiempoVida -= d;
	actualizarColor();
}

void Particula::semiIntegrate(double d, double tTotal)
{
	for (ForceGenerator* fg : fuerzas) {
		if (fg->estaActivo()) {
			fg->aplicaFuerzaAhora(this, tTotal);
		}
	}

	vel = vel + acc * d;
	vel = vel * std::pow(dampi, d);

	pos.p = pos.p + vel * d;	
	acc = Vector3D(0, 0, 0);
	tiempoVida -= d;
	actualizarColor();
}

void Particula::verletIntegrate(double d, double tTotal)
{
	for (ForceGenerator* fg : fuerzas) {
		if (fg->estaActivo()) {
			fg->aplicaFuerzaAhora(this, tTotal);
		}
	}

	physx::PxTransform prev = pos;

	pos.p = (2.f * pos.p) - posAnt.p + acc * (d * d);
	vel = (pos.p - posAnt.p) * (1.f / (d * 2.f));

	acc = Vector3D(0, 0, 0);

	posAnt = prev;
	tiempoVida -= d;
	actualizarColor();
}

bool Particula::estaViva() const
{
	return tiempoVida > 0;
}

void Particula::aplicarFuerza(Vector3D fuerza)
{
	acc += fuerza / masa;
}

void Particula::addFuerza(ForceGenerator* f)
{
	fuerzas.push_back(f);
}

void Particula::setColores(Vector4 inicio, Vector4 fin)
{
	m_item->color = inicio;
	colorInicio = inicio;
	colorFin = fin;
}
