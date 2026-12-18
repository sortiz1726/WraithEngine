#ifndef _CollisionDeregisterCommand
#define _CollisionDeregisterCommand

#include "SceneRegistrationCommand.h"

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

	CollisionDeregisterCommand(CollisionComponent* pCollisionComponent);

	void execute();

private:
	CollisionComponent* _pCollisionComponent;
};
#endif // !_CollisionDeregisterCommand

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionDeregisterCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------