#pragma once
#include "Scene.h"
#include "Practica5/SolidoRigido.h"
#include "Practica5/SistemaSolidoRigido.h"
#include "GravedadPlanetariaSR.h"
#include "Canon.h"
#include "Planeta.h"
#include "Prediccion.h"
#include "MuelleSR.h"
#include "ResorteSR.h"
#include "SistemaParticulas.h"
#include "NebulosaSR.h"
#include "DibujoMuelle.h"
#include "FondoEstrellas.h"

using namespace physx;

class EscenaJuego : public Scene
{
public:
    explicit EscenaJuego(std::string name) : Scene(std::move(name)) {}

    void init() override;

    void update(double dt) override;

    void keyPress(unsigned char key, const physx::PxTransform& camera) override;

    void cleanup() override;

    void onCollision(physx::PxActor* actor1, physx::PxActor* actor2) override;

    void mouseMove(int x, int y) override;

private:
    static constexpr float RADIO_INFLUENCIA = 100.f;
    static constexpr float RADIO_PROYECTIL = 0.5f;
    static constexpr float L_RESORTE = 3.f;
    static constexpr int NUM_NIVELES = 3;
    static constexpr float MITAD_OBJETIVO = 0.7f;
    static constexpr float L_MUELLE = 5.f;
    static constexpr float AMPLITUD_MUELLE = 2.f;
    static constexpr float TIEMPO_DISPAROS = 0.8f;
    const Limites LIMITES_NIVEL = { Vector3D(-70.f, -28.f, -10.f), Vector3D(70.f, 58.f, 10.f) };

    SistemaSolidoRigido* _sistema = nullptr;
    Canon* _canon = nullptr;
    Prediccion* _prediccion = nullptr;
    std::vector<Planeta> _planetas;
    std::vector<NebulosaSR*> _nebulosas;
    FondoEstrellas* _estrellas = nullptr;

    //objetivo
    SolidoRigido* _ancla = nullptr;
    SolidoRigido* _objetivo = nullptr;
    DibujoMuelle* _dibujo;
    MuelleSR* _muelle = nullptr;
    ResorteSR* _resorte = nullptr;

    bool _impacto = false;
    float _recarga = 0.f;
    int _disparos = 0;

    //particulas
    SistemaParticulas* _particulas = nullptr;
    SistemaParticulas* _particulasNivel = nullptr;
    Generador* _genExplosion = nullptr;

    int _nivelActual = 0;
    bool _nivelSuperado = false;
    float _tiempoCambio = 0.f;

    float _anguloPedido = 0.f;
    bool _ratonSeMueve = false;

    enum class FormaAsteroide { Esfera, Caja, Capsula };
    enum class Soporte { Resorte, Colgado };

    Soporte _soporte = Soporte::Resorte;

    void crearPlaneta(Vector3D centro, float radio, float masa, Vector4 color);
    void crearObjetivo(Vector3D posAncla, Soporte s);
    void crearAsteroide(Vector3D pos, FormaAsteroide forma, float tamano, float masa);
    void crearNebulosa(Vector3D centro, float radio, float k1, float k2);

    void mostrarEstado();
    void actualizarPrediccion();

    void limpiarNivel();
    void cargarNivel(int n);

    void destruirPlaneta(int i);
};

