#include "CollisionDeregisterCommand.h"

#include "CollidableAttorney.h"

CollisionDeregisterCommand::CollisionDeregisterCommand(CollisionComponent* pCollisionComponent)
	: _pCollisionComponent(pCollisionComponent)
{
	assert(_pCollisionComponent);
}

void CollisionDeregisterCommand::execute()
{
	CollidableAttorney::RegistrationAccess::DeregisterFromScene(_pCollisionComponent);
}
