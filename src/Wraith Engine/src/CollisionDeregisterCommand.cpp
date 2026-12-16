#include "CollisionDeregisterCommand.h"

#include "CollidableAttorney.h"

// Update to use ONLY CollisionComponent
CollisionDeregisterCommand::CollisionDeregisterCommand(Collidable* pCollidable)
	: _pCollidable(pCollidable)
{}

CollisionDeregisterCommand::CollisionDeregisterCommand(CollisionComponent* pCollisionComponent)
	: _pCollisionComponent(pCollisionComponent)
{
	assert(_pCollisionComponent);
}

void CollisionDeregisterCommand::execute()
{
	// Update to use ONLY CollisionComponent
	CollidableAttorney::RegistrationAccess::DeregisterFromScene(_pCollidable);
	//CollidableAttorney::RegistrationAccess::DeregisterFromScene(_pCollisionComponent);
}
