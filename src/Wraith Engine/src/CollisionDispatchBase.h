#ifndef _CollisionDispatchBase
#define _CollisionDispatchBase

// Update to use ONLY CollisionComponent
class Collidable;
class CollisionComponent;

class CollisionDispatchBase
{
public:
	CollisionDispatchBase() = default;
	CollisionDispatchBase(const CollisionDispatchBase&) = default;
	CollisionDispatchBase& operator=(const CollisionDispatchBase&) = default;
	CollisionDispatchBase(CollisionDispatchBase&&) = default;
	CollisionDispatchBase& operator=(CollisionDispatchBase&&) = default;
	virtual ~CollisionDispatchBase() = default;

	virtual void processCallBacks(Collidable*, Collidable*);
	virtual void processCallBacks(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight);;
};
#endif // !_CollisionDispatchBase

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionDispatchBase Comment Template
//-----------------------------------------------------------------------------------------------------------------------------