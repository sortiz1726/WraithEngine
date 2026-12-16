#include "CollisionDispatchBase.h"

void CollisionDispatchBase::processCallBacks(Collidable*, Collidable*)
{
}

void CollisionDispatchBase::processCallBacks(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight)
{
	(void) pCollisionComponentLeft;
	(void) pCollisionComponentRight;
}
