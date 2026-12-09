#pragma once
#include "Vector3D.h"
#include "RenderUtils.hpp"

class RenderItem;
class ForceGenerator;
class Particula
{
private:
	std::vector<ForceGenerator*> fuerzas;
	void actualizarColor();
public:
	Particula(Vector3D posi, Vector3D velo, Vector3D ac, float damp, float mass, double lifeTime, bool caja = false, float lado = 0.4f);
	virtual ~Particula();

	virtual void integrate(double d, double tTotal);
	virtual void semiIntegrate(double d, double tTotal);
	virtual void verletIntegrate(double d, double tTotal);

	virtual std::vector<Particula*> generarHijas() { return {}; }

	bool estaViva() const;

	physx::PxTransform getPos() const { return pos; }
	Vector3D getVel() const { return vel; }
	float getMass() const { return masa; }
	void setMass(float m) { masa = m; }
	void aplicarFuerza(Vector3D fuerza);
	void addFuerza(ForceGenerator* f);
	void setColores(Vector4 inicio, Vector4 fin);

protected:

	physx::PxTransform pos;
	Vector3D vel;
	Vector3D acc;
	float masa;
	float dampi;
	RenderItem* m_item = nullptr;

	physx::PxTransform posAnt;

	double tiempoVida;

	//color
	double vidaInicial;
	Vector4 colorInicio = Vector4(0.3f, 1.f, 0.63f, 1.f); //color de siempre
	Vector4 colorFin = Vector4(0.3f, 1.f, 0.63f, 1.f);// otro igual sin degradado por defecto
};

