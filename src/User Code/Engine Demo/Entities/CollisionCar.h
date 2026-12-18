#ifndef _CollisionCar
#define _CollisionCar

#include "GameObject.h"

class OtherCollisionCar;

class CollisionCar : public GameObject
{
public:
	CollisionCar();
	CollisionCar(const CollisionCar&) = default;
	CollisionCar& operator=(const CollisionCar&) = default;
	CollisionCar(CollisionCar&&) = default;
	CollisionCar& operator=(CollisionCar&&) = default;
	~CollisionCar();

	void collision(OtherCollisionCar*);

private:
	void update();
	void draw();

private:
	UpdateComponent* _pUpdateComponent;
	DrawComponent* _pDrawComponent;
	CollisionComponent* _pCollisionComponent;

	GraphicsObject_TextureFlat* _pCarGraphicsObject;

	bool _hasCollidedDebug;
};
#endif // !_CollisionCar

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionCar Comment Template
//-----------------------------------------------------------------------------------------------------------------------------