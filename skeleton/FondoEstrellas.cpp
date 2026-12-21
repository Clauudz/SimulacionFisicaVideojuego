#include "FondoEstrellas.h"

FondoEstrellas::FondoEstrellas()
{
	DistribucionUniforme dRadio(0.125f, 0.075f);
	DistribucionUniforme dx(0.f, 90.f);// x de -90 a 90
	DistribucionUniforme dy(15.f, 65.f);// y de -50 a 80
	DistribucionUniforme dz(-60.f, 20.f);// z de -80 a -40
	DistribucionUniforme dColor(0.5f, 0.5f); //0 a 1

	for (int i = 0; i < N; ++i) {
		_pos[i] = physx::PxTransform(dx.siguiente(), dy.siguiente(), dz.siguiente());
		physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(dRadio.siguiente()));
		float color = dColor.siguiente();
		Vector4 col;
		if (color < 0.15f) col = Vector4(0.7f, 0.8f, 1.f, 1.0f); //azulada
		else if (color > 0.85f) col = Vector4(1.f, 0.95f, 0.7f, 1.0f); //amarillenta
		else col = Vector4(1.f, 1.f, 1.f, 1.0f); //blanca

		_items[i] = new RenderItem(shape, &_pos[i], col);
	}
}

FondoEstrellas::~FondoEstrellas()
{
	for (auto& i : _items) {
		i->release();
		i = nullptr;
	}
}
