#ifndef _CollisionRegisterCommand
#define _CollisionRegisterCommand

#include "SceneRegistrationCommand.h"

// Update to use ONLY CollisionComponent
class Collidable;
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

	// Update to use ONLY CollisionComponent
	CollisionRegisterCommand(Collidable*);
	CollisionRegisterCommand(CollisionComponent* pCollisionComponent);

	void execute();

private:
	Collidable* _pCollidable;
	CollisionComponent* _pCollisionComponent;
};
#endif // !_CollisionRegisterCommand

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionRegisterCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------