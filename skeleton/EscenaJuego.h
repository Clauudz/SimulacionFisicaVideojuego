#pragma once
#include "Scene.h"
#include "Practica5/SolidoRigido.h"
#include "Practica5/SistemaSolidoRigido.h"
#include "GravedadPlanetariaSR.h"
#include "Canon.h"
#include "Planeta.h"
#include "Prediccion.h"
#include "MuelleSR.h"

using namespace physx;

class EscenaJuego : public Scene
{
public:
    explicit EscenaJuego(std::string name) : Scene(std::move(name)) {}

    void init() override;

    void update(double dt) override;

    void keyPress(unsigned char key, const physx::PxTransform& camera) override;

    void cleanup() override;

private:
    static constexpr float RADIO_INFLUENCIA = 100.f;
    static constexpr float RADIO_PROYECTIL = 0.5f;

    SistemaSolidoRigido* _sistema = nullptr;
    Canon* _canon;
    Prediccion* _prediccion = nullptr;
    std::vector<Planeta> _planetas;

    //objetivo
    SolidoRigido* _ancla;
    SolidoRigido* _objetivo;
    MuelleSR* _muelle;

    void crearPlaneta(Vector3D centro, float radio, float masa, Vector4 color);
    void mostrarEstado();
    void actualizarPrediccion();
};

