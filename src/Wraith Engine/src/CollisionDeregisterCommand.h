#ifndef _CollisionDeregisterCommand
#define _CollisionDeregisterCommand

#include "SceneRegistrationCommand.h"

// Update to use ONLY CollisionComponent
class Collidable;
class CollisionComponent;

class CollisionDeregisterCommand : public SceneRegistrationCommand
{
public:
	CollisionDeregisterCommand() = delete;
	CollisionDeregisterCommand(const CollisionDeregisterCommand&) = default;
	CollisionDeregisterCommand& operator=(const CollisionDeregisterCommand&) = default;
	CollisionDeregisterCommand(CollisionDeregisterCommand&&) = default;
	CollisionDeregisterCommand& operator=(CollisionDeregisterCommand&&) = default;
	virtual ~CollisionDeregisterCommand() = default;

	// Update to use ONLY CollisionComponent
	CollisionDeregisterCommand(Collidable*);
	CollisionDeregisterCommand(CollisionComponent* pCollisionComponent);

	void execute();

private:
	// Update to use ONLY CollisionComponent
	Collidable* _pCollidable;
	CollisionComponent* _pCollisionComponent;
};
#endif // !_CollisionDeregisterCommand

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionDeregisterCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------