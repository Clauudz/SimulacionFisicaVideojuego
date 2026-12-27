#include "EscenaJuego.h"
#include <PxPhysicsAPI.h>
#include <ctype.h>
#include <cstring>
#include <sstream>
#include <iomanip>
#include <iostream>

extern physx::PxScene* gScene;// esta definida en main (con extern dices q gScene existe pero no aqui)
extern physx::PxPhysics* gPhysics;
extern std::string display_text;

void EscenaJuego::init()
{
	_impacto = false;

	gScene->setGravity(physx::PxVec3(0.0f, 0.0f, 0.0f)); //quitar gravedad por defecto para esta escena

	//cañon
	Vector3D pos(-30.f, 15.f, 0.f);
	_canon = new Canon(pos, PxPi/36.f, 10.f, 1.f);

	//prediccion
	_prediccion = new Prediccion(RADIO_PROYECTIL);

	//sistema particulas y generador
	_particulas = new SistemaParticulas();
	_particulas->setLimites(LIMITES_NIVEL);
	_genExplosion = new Generador(1.f, 0.9f, Vector3D(0.f, 0.f, 0.f), PxTransform(PxVec3(0.f)),
		new DistribucionUniforme(80.f, 20.f), new DistribucionUniforme(0.f, 2.f), new DistribucionUniforme(0.f, 0.8f), new DistribucionUniforme(2.f, 0.5f), {}, new DistribucionUniforme(1.f, 0.8f));
	_genExplosion->setRadio(0.25f);
	_genExplosion->setColores(Vector4(1.f, 0.95f, 0.6f, 1.f),// amarillo casi blanco
		Vector4(0.5f, 0.05f, 0.f, 1.f));// rojo oscuro

	//estrellas de fondo
	_estrellas = new FondoEstrellas();

	cargarNivel(1);
}

void EscenaJuego::update(double dt)
{
	if (!_sistema) return;
	_sistema->update(static_cast<float>(dt));

	int planetaRoto = -1; // -1 = ninguno

	for (auto s : _sistema->getSolidos()) {
		const char* nombre = s->getActor()->getName();
		if (nombre == nullptr || strcmp(nombre, "proyectil") != 0) continue;

		PxRigidDynamic* d = s->comprobarDinamico();
		Vector3D pos = s->getPosicion();
		Vector3D vel = d->getLinearVelocity();
		float v = vel.magnitude();

		for (int i = 0; i < (int)_planetas.size(); ++i) {
			const Planeta& pl = _planetas[i];
			Vector3D vec = pl.centro - pos;
			float dist = vec.magnitude(); // del proyectil al centro del planeta
			float umbral = pl.radio + RADIO_PROYECTIL + (v * static_cast<float>(dt));// R + radio del proyectil + lo que avanza en un paso
			if (dist < umbral) {
				float ek = 1.f / 2.f * d->getMass() * (v * v);// 1/2 m v^2
				float u = 3 * pl.gravedad->getG() * (pl.masa * pl.masa) / (5.f * pl.radio);// 3 G M^2 / (5 R)
				if (ek > u) planetaRoto = i;
			}
		}
	}

	if (planetaRoto >= 0) {
		destruirPlaneta(planetaRoto);
	}

	if (_objetivo && _dibujo) {
		bool colgado = (_soporte == Soporte::Colgado);
		float l0 = colgado ? L_MUELLE : L_RESORTE;
		_dibujo->actualizar(_ancla->getPosicion(), _objetivo->getActor()->getGlobalPose(),
			l0, MITAD_OBJETIVO, colgado);
	}
	_particulas->update(dt);
	_particulasNivel->update(dt);

	// solo cuenta el primer impacto
	if (_impacto && _objetivo && !_nivelSuperado) {

		Vector3D centro = _objetivo->getPosicion();
		_genExplosion->setPosicion(centro);
		_particulas->addParticulas(_genExplosion->generar());
		_particulas->dispararExplosion(centro, 20.f, 10.f, 0.3);

		_nivelSuperado = true;
		_tiempoCambio = 2.f; // segs para ver la explosion
	}
	_impacto = false;// fuera del if pq los avisos repetidos se descartan

	if (_nivelSuperado) {
		_tiempoCambio -= static_cast<float>(dt);
		if (_tiempoCambio <= 0.f) {
			int siguiente = 1;
			if (_nivelActual < NUM_NIVELES) siguiente = _nivelActual + 1;
			limpiarNivel();
			cargarNivel(siguiente);
		}
	}

	if (_recarga > 0.f) _recarga -= static_cast<float>(dt);

	if (_ratonSeMueve) {
		_canon->setAngulo(_anguloPedido);
		actualizarPrediccion();
		mostrarEstado();
	}
}

void EscenaJuego::keyPress(unsigned char key, const physx::PxTransform& camera)
{
	switch (toupper(key))
	{
	case 'J': //girar
		_canon->girar(PxPi / 36.f);
		actualizarPrediccion();
		mostrarEstado();
		break;
	case 'L': //girar
		_canon->girar(-(PxPi / 36.f));
		actualizarPrediccion();
		mostrarEstado();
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
		if (_recarga > 0.f) return;
		if (!_sistema) return;

		SolidoRigido* p = SistemaSolidoRigido::crearEsferaDinamica(gPhysics, gScene, PxTransform(_canon->getBoca()), RADIO_PROYECTIL, _canon->getMasa(), Vector4(0.7f, 0.1f, 0.34f, 1.0f), 20.f);
		p->comprobarDinamico()->addForce(_canon->getDireccion() * _canon->getImpulso(), PxForceMode::eIMPULSE);
		p->getActor()->setName("proyectil");

		_sistema->agregar(p);
		for (Planeta const& pl : _planetas) {
			_sistema->agregarFuerza(pl.gravedad, p);
		}

		for (NebulosaSR* neb : _nebulosas) {
			_sistema->agregarFuerza(neb, p);
		}

		_disparos++;
		_recarga = TIEMPO_DISPAROS;
		mostrarEstado();
	}
		break;
	case 'R':
		limpiarNivel();
		cargarNivel(_nivelActual);
		break;
	default:
		break;
	}
}

void EscenaJuego::cleanup()
{
	limpiarNivel();

	delete _canon; _canon = nullptr;
	delete _prediccion; _prediccion = nullptr;
	delete _particulas; _particulas = nullptr;
	delete _genExplosion; _genExplosion = nullptr;
	delete _estrellas; _estrellas = nullptr;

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

void EscenaJuego::mouseMove(int x, int y)
{
	int ancho = glutGet(GLUT_WINDOW_WIDTH);
	int alto = glutGet(GLUT_WINDOW_HEIGHT);

	float n_x = 2.f * x / ancho - 1.f;
	float n_y = 1.f - 2.f * y / alto;

	float H = 50.f * std::tan(physx::PxPi/6.f);
	float Y = 15.f + n_y * H;
	float X = n_x * H * (float(ancho) / alto);

	if (_canon == nullptr) return;
	Vector3D pivot = _canon->getPivote();
	_anguloPedido = std::atan2(Y - pivot.y, X - pivot.x);
	_ratonSeMueve = true;

	//std::cout << "X: " << X << " " << "Y: " << Y << std::endl;
}

void EscenaJuego::crearPlaneta(Vector3D centro, float radio, float masa, Vector4 color)
{
	SolidoRigido* planeta = SistemaSolidoRigido::crearEsferaEstatica(gPhysics, gScene, PxTransform(centro), radio, color);
	Vector4 colorAtm(color.x * 0.6f, color.y * 0.6f, color.z * 0.6f, 0.5f); // alfa < 1 hace q se dibuja en alambre
	RenderItem* atm = new RenderItem(CreateShape(physx::PxSphereGeometry(radio * 1.4f)),
		planeta->getActor(), colorAtm);
	GravedadPlanetariaSR* gravPlaneta = new GravedadPlanetariaSR(centro, masa, RADIO_INFLUENCIA, radio/2.f);
	_planetas.push_back({ planeta, gravPlaneta, centro, radio, atm, masa });
}

void EscenaJuego::crearObjetivo(Vector3D posAncla, Soporte s)
{
	_soporte = s;

	Vector3D posObj = (s == Soporte::Resorte)
		? Vector3D(posAncla.x, posAncla.y + L_RESORTE, posAncla.z)
		: Vector3D(posAncla.x, posAncla.y - (L_MUELLE + AMPLITUD_MUELLE), posAncla.z);

	//objetivo
	_ancla = SistemaSolidoRigido::crearCajaEstatica(gPhysics, gScene, PxTransform(posAncla), { 0.5f, 0.5f, 0.5f }, Vector4(0.63f, 0.36f, 0.5f, 1.f));
	Vector3 mitades(MITAD_OBJETIVO, MITAD_OBJETIVO, MITAD_OBJETIVO);
	float masaObj = 1.f;
	Vector3 inercia = SolidoRigido::calcularInerciaCaja(masaObj, mitades);
	_objetivo = SistemaSolidoRigido::crearCajaDinamicaInerciaManual(gPhysics, gScene, PxTransform(posObj),
		mitades, masaObj, inercia, Vector4(0.2f, 0.8f, 1.0f, 1.0f), -1.f);

	if (s == Soporte::Resorte) {
			_objetivo->comprobarDinamico()->setRigidDynamicLockFlags(
			PxRigidDynamicLockFlag::eLOCK_LINEAR_Z |
			PxRigidDynamicLockFlag::eLOCK_ANGULAR_X |
			PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y);
		//_sistema->agregar(_objetivo);

		_resorte = new ResorteSR(posAncla, L_RESORTE, 80.f, 400.f, 1.1f, 40.f, 200.f, 12.f);
		_sistema->agregarFuerza(_resorte, _objetivo);
	}
	else {
		_objetivo->comprobarDinamico()->setRigidDynamicLockFlags(
			PxRigidDynamicLockFlag::eLOCK_LINEAR_Z |
			PxRigidDynamicLockFlag::eLOCK_ANGULAR_X |
			PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y |
			PxRigidDynamicLockFlag::eLOCK_ANGULAR_Z);

		_muelle = new MuelleSR(posAncla, 4.f, L_MUELLE, 0.2f);
		_sistema->agregarFuerza(_muelle, _objetivo);
	}

	_dibujo = new DibujoMuelle(0.12f);
}

void EscenaJuego::crearAsteroide(Vector3D pos, FormaAsteroide forma, float tamano, float masa)
{
	SolidoRigido* a = nullptr;
	Vector4 color(.45f, 0.48f, 0.55f, 1.f); //azul grisaceo
	switch (forma)
	{
	case FormaAsteroide::Esfera:
	{
		a = SistemaSolidoRigido::crearEsferaDinamica(gPhysics, gScene, PxTransform(pos),
			tamano/2.f, masa, color);
	}
		break;
	case FormaAsteroide::Caja:
	{
		Vector3 mitades(tamano/2.f, tamano / 6.f, tamano / 6.f);
		Vector3 inercia = SolidoRigido::calcularInerciaCaja(masa, mitades);
		a = SistemaSolidoRigido::crearCajaDinamicaInerciaManual(gPhysics, gScene, PxTransform(pos), mitades, masa, inercia, color);
	}
		break;
	case FormaAsteroide::Capsula:
	{
		a = SistemaSolidoRigido::crearCapsulaDinamica(gPhysics, gScene, PxTransform(pos),
			tamano/6.f, tamano/3.f, masa, color);
	}
		break;
	default:
		break;
	}

	if (!a) return;
	a->comprobarDinamico()->setRigidDynamicLockFlags(
		PxRigidDynamicLockFlag::eLOCK_LINEAR_Z |
		PxRigidDynamicLockFlag::eLOCK_ANGULAR_X |
		PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y);
	_sistema->agregar(a);
}

void EscenaJuego::crearNebulosa(Vector3D centro, float radio, float k1, float k2)
{
	_nebulosas.push_back(new NebulosaSR(centro, radio, k1, k2));

	Generador* genNebulosa = new Generador(1.f, 0.9f, Vector3D(0.f, 0.f, 0.f), PxTransform(centro),
		new DistribucionUniforme(2.f, 1.f), new DistribucionGaussiana(0.f, 0.3f), new DistribucionGaussiana(0.f, radio / 2.f), new DistribucionUniforme(1.5f, 0.5f), {});
	genNebulosa->setRadio(0.15f);
	genNebulosa->setColores(Vector4(0.7f, 0.4f, 1.f, 1.f),// violeta claro
		Vector4(0.15f, 0.05f, 0.25f, 1.f));// violeta oscuro

	_particulasNivel->addGenerador(genNebulosa);
}

void EscenaJuego::mostrarEstado()
{
	std::ostringstream ss;
	ss << std::fixed << std::setprecision(1) << "Nivel " << _nivelActual << "\n"
		<< "Angulo " << _canon->getAnguloGrados() << " grados   "
		<< "Impulso " << _canon->getImpulso() << "   "
		<< "Masa " << _canon->getMasa() << "\n"
		<< "Disparos: " << _disparos;
	display_text = ss.str();
}

void EscenaJuego::actualizarPrediccion()
{
	Vector3D vel = _canon->getDireccion() * (_canon->getImpulso() / _canon->getMasa());
	_prediccion->calcular(_canon->getBoca(), vel, _planetas);
}

void EscenaJuego::limpiarNivel()
{
	delete _sistema; _sistema = nullptr;
	for (NebulosaSR * neb : _nebulosas) delete neb;
	_nebulosas.clear();
	delete _objetivo; _objetivo = nullptr;
	for (Planeta const& pl : _planetas) {
		delete pl.cuerpo;
		delete pl.gravedad;
		pl.atmosfera->release();
	}
	_planetas.clear();
	delete _ancla; _ancla = nullptr;
	delete _muelle; _muelle = nullptr;
	delete _resorte; _resorte = nullptr;
	delete _dibujo; _dibujo = nullptr;
	delete _particulasNivel; _particulasNivel = nullptr;

	_nivelSuperado = false;
	_impacto = false;
}

void EscenaJuego::cargarNivel(int n)
{
	_nivelActual = n;
	_sistema = new SistemaSolidoRigido(gPhysics, gScene);
	_sistema->setLimites(LIMITES_NIVEL);
	_particulasNivel = new SistemaParticulas();
	_particulasNivel->setLimites(LIMITES_NIVEL);
	_disparos = 0;

	switch (n)
	{
	case 1:
		crearPlaneta(Vector3D(0.f, 15.f, 0.f), 3.f, 1000.f, Vector4(1.0f, 0.6f, 0.1f, 1.0f));
		crearObjetivo(Vector3D(35.f, 8.f, 0.f), Soporte::Resorte);// el objetivo queda en (35, 11)
		break;
	case 2:
		//dos planetas: uno pequeño arriba y uno grande y pesado abajo
		crearPlaneta(Vector3D(-5.f, 26.f, 0.f), 2.5f, 800.f, Vector4(0.4f, 0.7f, 1.0f, 1.f)); // azul
		crearPlaneta(Vector3D(14.f, 6.f, 0.f), 3.5f, 1800.f, Vector4(0.9f, 0.3f, 0.2f, 1.f));// rojo
		crearObjetivo(Vector3D(42.f, 24.f, 0.f), Soporte::Resorte);// objetivo en (42, 27)

		crearAsteroide(Vector3D(-14.f, 8.f, 0.f), FormaAsteroide::Esfera, 2.f, 3.f);
		crearAsteroide(Vector3D(2.f, 14.f, 0.f), FormaAsteroide::Caja, 2.f, 3.f);
		crearAsteroide(Vector3D(22.f, 20.f, 0.f), FormaAsteroide::Capsula, 2.f, 3.f);
		crearAsteroide(Vector3D(28.f, 10.f, 0.f), FormaAsteroide::Esfera, 2.f, 2.f);
		crearAsteroide(Vector3D(8.f, 32.f, 0.f), FormaAsteroide::Caja, 2.f, 4.f);
		break;
	case 3:
		crearPlaneta(Vector3D(8.f, 8.f, 0.f), 3.f, 1500.f, Vector4(0.9f, 0.6f, 0.2f, 1.f)); // grande, abajo
		crearPlaneta(Vector3D(22.f, 34.f, 0.f), 2.f, 600.f, Vector4(0.5f, 0.9f, 0.6f, 1.f)); // pequeno, arriba
		crearNebulosa(Vector3D(-10.f, 18.f, 0.f), 6.f, 0.7f, 0.01f); //justo delante del cañon
		crearObjetivo(Vector3D(40.f, 32.f, 0.f), Soporte::Colgado);// oscila entre y = 25 y 29
		break;
	default:
		break;
	}
	actualizarPrediccion();
	mostrarEstado();
}

void EscenaJuego::destruirPlaneta(int i)
{
	Planeta pl = _planetas[i];
	_sistema->quitarFuerza(pl.gravedad);
	delete pl.gravedad; delete pl.cuerpo;
	pl.atmosfera->release();

	Vector3D centro = pl.centro;
	_planetas.erase(_planetas.begin() + i);

	_genExplosion->setPosicion(centro);
	_particulas->addParticulas(_genExplosion->generar());
	_particulas->addParticulas(_genExplosion->generar());
	_particulas->addParticulas(_genExplosion->generar());
	_particulas->dispararExplosion(centro, 200.f, 20.f, 0.3);

	actualizarPrediccion();
}
