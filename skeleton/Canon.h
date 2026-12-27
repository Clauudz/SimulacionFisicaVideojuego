#pragma once
#include <PxPhysicsAPI.h>
#include "Vector3D.h"
#include "RenderUtils.hpp"

class Canon
{
private:
	static constexpr float IMPULSO_MIN = 4.f;
	static constexpr float IMPULSO_MAX = 25.f;
	static constexpr float MASA_MIN = 1.f;
	static constexpr float MASA_MAX = 2000.f;
	static constexpr float MEDIA_LONGITUD = 1.f;

	physx::PxTransform pos;
	float angulo;
	float impulso;
	float masa;
	Vector3D pivote;
	physx::PxTransform posBase;

	RenderItem* m_item = nullptr;
	RenderItem* m_base = nullptr;

	void actualizarOrientacion();

public:
	Canon(Vector3D position, float angle, float impulse, float mass);
	~Canon();

	void girar(float delta);
	Vector3D getDireccion() const;
	Vector3D getBoca();

	float getImpulso() const { return impulso; }
	float getMasa() { return masa; }
	float getAnguloGrados() const { return angulo * 180.f / physx::PxPi; }
	Vector3D getPivote() const { return pivote; }

	void cambiarImpulso(float factor);
	void cambiarMasa(float factor);

	void setAngulo(float a);
};

