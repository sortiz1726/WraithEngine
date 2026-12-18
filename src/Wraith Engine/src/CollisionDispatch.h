#ifndef _CollisionDispatch
#define _CollisionDispatch

#include "CollisionDispatchBase.h"
#include "CollisionComponent.h"

template<class UserClass1, class UserClass2>
class CollisionDispatch : public CollisionDispatchBase
{
public:
	CollisionDispatch() = default;
	CollisionDispatch(const CollisionDispatch&) = default;
	CollisionDispatch& operator=(const CollisionDispatch&) = default;
	CollisionDispatch(CollisionDispatch&&) = default;
	CollisionDispatch& operator=(CollisionDispatch&&) = default;
	~CollisionDispatch() = default;

	virtual void processCallBacks(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight)
	{
		UserClass1* pGameObjectLeft = static_cast<UserClass1*>(pCollisionComponentLeft->getGameObject());
		UserClass2* pGameObjectRight = static_cast<UserClass2*>(pCollisionComponentRight->getGameObject());

		pGameObjectLeft->collision(pGameObjectRight);
		pGameObjectRight->collision(pGameObjectLeft);
	}

};
#endif // !_CollisionDispatch

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionDispatch Comment Template
//-----------------------------------------------------------------------------------------------------------------------------