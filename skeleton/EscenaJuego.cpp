#include "EscenaJuego.h"
#include <PxPhysicsAPI.h>
#include <ctype.h>
#include <iostream>

extern physx::PxScene* gScene;// esta definida en main (con extern dices q gScene existe pero no aqui)
extern physx::PxPhysics* gPhysics;

void EscenaJuego::init()
{
	gScene->setGravity(physx::PxVec3(0.0f, 0.0f, 0.0f)); //quitar gravedad por defecto para esta escena

	_sistema = new SistemaSolidoRigido(gPhysics, gScene); //sistema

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
}

void EscenaJuego::update(double dt)
{
	_sistema->update(static_cast<float>(dt));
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
	gScene->setGravity(physx::PxVec3(0.0f, -9.8f, 0.0f)); //dejarla como estaba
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
