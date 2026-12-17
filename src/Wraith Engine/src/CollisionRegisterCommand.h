#ifndef _CollisionRegisterCommand
#define _CollisionRegisterCommand

#include "SceneRegistrationCommand.h"

class CollisionComponent;

class CollisionRegisterCommand : public SceneRegistrationCommand
{
public:
	CollisionRegisterCommand() = delete;
	CollisionRegisterCommand(const CollisionRegisterCommand&) = default;
	CollisionRegisterCommand& operator=(const CollisionRegisterCommand&) = default;
	CollisionRegisterCommand(CollisionRegisterCommand&&) = default;
	CollisionRegisterCommand& operator=(CollisionRegisterCommand&&) = default;
	// Is it a base class? Should it be virtual?
	~CollisionRegisterCommand() = default;

	CollisionRegisterCommand(CollisionComponent* pCollisionComponent);

	void execute();

private:
	CollisionComponent* _pCollisionComponent;
};
#endif // !_CollisionRegisterCommand

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionRegisterCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------