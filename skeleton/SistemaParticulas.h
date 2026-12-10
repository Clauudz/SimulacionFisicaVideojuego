#pragma once
#include "Particula.h"
#include "Generador.h"
#include "ForceGenerator.h"
#include "Limites.h"
#include <vector>

class ParticulaJerarquica;
class SistemaParticulas
{
private:
	std::vector<Particula*> particulas;
	std::vector<Generador*> generadores;
	std::vector<ForceGenerator*> fuerzas;

	//Vector3D gravedad;
	double tiempoTotal;
	bool usarEuler = false;

	Limites limites;
	bool usarLimites = false;
public:
	SistemaParticulas();
	~SistemaParticulas();
	void update(double dt);

	void addGenerador(Generador* g);
	void addParticulas(const std::vector<Particula*>& p);
	void addForceGenerator(ForceGenerator* f);

	void dispararExplosion(Vector3D centro, float K, float R, double tau);

	void setEuler(bool b) { usarEuler = b; }
	double getTiempoTotal() const { return tiempoTotal; }

	void setLimites(const Limites& l) { limites = l; usarLimites = true; }
};

