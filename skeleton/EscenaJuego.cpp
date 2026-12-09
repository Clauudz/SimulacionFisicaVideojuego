#include "EscenaJuego.h"
#include <PxPhysicsAPI.h>
#include <ctype.h>
#include <cstring>
#include <iostream>

extern physx::PxScene* gScene;// esta definida en main (con extern dices q gScene existe pero no aqui)
extern physx::PxPhysics* gPhysics;

void EscenaJuego::init()
{
	gScene->setGravity(physx::PxVec3(0.0f, 0.0f, 0.0f)); //quitar gravedad por defecto para esta escena

	_sistema = new SistemaSolidoRigido(gPhysics, gScene); //sistema
	_impacto = false;

	//planetas
	Vector3D centro(0.0f, 15.0f, 0.0f);
	crearPlaneta(centro, 2.f, 1000.0f, Vector4(1.0f, 0.6f, 0.1f, 1.0f));

	//cañon
	Vector3D pos(-30.f, 15.f, 0.f);
	_canon = new Canon(pos, PxPi/36.f, 10.f, 1.f);

	//prediccion
	_prediccion = new Prediccion(RADIO_PROYECTIL);
	actualizarPrediccion();// para que se vea nada mas empezar

	//objetivo
	Vector3D posi(30.f, 7.f, 0.f);
	_ancla = SistemaSolidoRigido::crearCajaEstatica(gPhysics, gScene, PxTransform(posi), {0.5f, 0.5f, 0.5f}, Vector4(0.63f, 0.36f, 0.5f, 1.f));

	Vector3D posi2(30.f, 0.f, 0.f);
	Vector3 mitades(0.7f, 0.7f, 0.7f);
	float masaObj = 1.f;
	Vector3 inercia = SolidoRigido::calcularInerciaCaja(masaObj, mitades);
	_objetivo = SistemaSolidoRigido::crearCajaDinamicaInerciaManual(gPhysics, gScene, PxTransform(posi2),
		mitades, masaObj, inercia, Vector4(0.2f, 0.8f, 1.0f, 1.0f), -1.f);
	_objetivo->comprobarDinamico()->setRigidDynamicLockFlags(
		PxRigidDynamicLockFlag::eLOCK_LINEAR_Z |
		PxRigidDynamicLockFlag::eLOCK_ANGULAR_X |
		PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y);
	_sistema->agregar(_objetivo);

	_muelle = new MuelleSR(posi, 4.f, 5.f, 0.2f);
	_sistema->agregarFuerza(_muelle, _objetivo);

	//sistema particulas y generador
	_particulas = new SistemaParticulas();
	_genExplosion = new Generador(1.f, 0.9f, Vector3D(0.f, 0.f, 0.f), PxTransform(PxVec3(0.f)),
		new DistribucionUniforme(80.f, 20.f), new DistribucionUniforme(0.f, 2.f), new DistribucionUniforme(0.f, 0.8f), new DistribucionUniforme(2.f, 0.5f), {}, new DistribucionUniforme(1.f, 0.8f));
	_genExplosion->setRadio(0.25f);
	_genExplosion->setColores(Vector4(1.f, 0.95f, 0.6f, 1.f),// amarillo casi blanco
		Vector4(0.5f, 0.05f, 0.f, 1.f));// rojo oscuro
}

void EscenaJuego::update(double dt)
{
	_sistema->update(static_cast<float>(dt));
	_particulas->update(dt);
	if (_impacto) {
		_impacto = false;
		
		Vector3D centro = _objetivo->getPosicion();
		_genExplosion->setPosicion(centro);
		_particulas->addParticulas(_genExplosion->generar());
		_particulas->dispararExplosion(centro, 20.f, 10.f, 0.3);
	}
}

void EscenaJuego::keyPress(unsigned char key, const physx::PxTransform& camera)
{
	switch (toupper(key))
	{
	case 'J': //girar
		_canon->girar(PxPi / 36.f);
		actualizarPrediccion();
		break;
	case 'L': //girar
		_canon->girar(-(PxPi / 36.f));
		actualizarPrediccion();
		break;
	case 'I': //mas impulso
		_canon->cambiarImpulso(1.2f);
		actualizarPrediccion();
		mostrarEstado();
		break;
	case 'K': //menos impulso
		_canon->cambiarImpulso(1.f/1.2f);
		actualizarPrediccion();
		mostrarEstado();
		break;
	case 'M': // mas masa
		_canon->cambiarMasa(1.2f);
		actualizarPrediccion();
		mostrarEstado();
		break;
	case 'N': //menos masa
		_canon->cambiarMasa(1.f/1.2f);
		actualizarPrediccion();
		mostrarEstado();
		break;
	case ' ':
	{
		SolidoRigido* p = SistemaSolidoRigido::crearEsferaDinamica(gPhysics, gScene, PxTransform(_canon->getBoca()), RADIO_PROYECTIL, _canon->getMasa(), Vector4(0.7f, 0.1f, 0.34f, 1.0f), 30.f);
		p->comprobarDinamico()->addForce(_canon->getDireccion() * _canon->getImpulso(), PxForceMode::eIMPULSE);
		p->getActor()->setName("proyectil");

		_sistema->agregar(p);
		for (Planeta const& pl : _planetas) {
			_sistema->agregarFuerza(pl.gravedad, p);
		}
	}
		break;
	default:
		break;
	}
}

void EscenaJuego::cleanup()
{
	delete _sistema; _sistema = nullptr;
	for (Planeta const& pl : _planetas) {
		delete pl.cuerpo;
		delete pl.gravedad;
	}
	_planetas.clear();
	delete _canon; _canon = nullptr;
	delete _prediccion; _prediccion = nullptr;
	delete _ancla; _ancla = nullptr;
	_objetivo = nullptr;
	delete _muelle; _muelle = nullptr;
	delete _genExplosion; _genExplosion = nullptr;
	gScene->setGravity(physx::PxVec3(0.0f, -9.8f, 0.0f)); //dejarla como estaba
}

void EscenaJuego::onCollision(physx::PxActor* actor1, physx::PxActor* actor2)
{
	if (!_objetivo) return;
	if (_objetivo->getActor() == actor1) {
		const char* nombre = actor2->getName();
		if (nombre != nullptr && strcmp(nombre, "proyectil") == 0) _impacto = true;
	}
	else if (_objetivo->getActor() == actor2) {
		const char* nombre = actor1->getName();
		if (nombre != nullptr && strcmp(nombre, "proyectil") == 0) _impacto = true;
	}
}

void EscenaJuego::crearPlaneta(Vector3D centro, float radio, float masa, Vector4 color)
{
	SolidoRigido* planeta = SistemaSolidoRigido::crearEsferaEstatica(gPhysics, gScene, PxTransform(centro), radio, color);
	GravedadPlanetariaSR* gravPlaneta = new GravedadPlanetariaSR(centro, masa, RADIO_INFLUENCIA, radio/2.f);
	_planetas.push_back({ planeta, gravPlaneta, centro, radio });
}

void EscenaJuego::mostrarEstado()
{
	std::cout << "Impulso: " << _canon->getImpulso() << "   Masa: " << _canon->getMasa() << std::endl;
}

void EscenaJuego::actualizarPrediccion()
{
	Vector3D vel = _canon->getDireccion() * (_canon->getImpulso() / _canon->getMasa());
	_prediccion->calcular(_canon->getBoca(), vel, _planetas);
}
