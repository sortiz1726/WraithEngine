#include "CollisionDeregisterCommand.h"

#include "CollisionComponentAttorney.h"

CollisionDeregisterCommand::CollisionDeregisterCommand(CollisionComponent* pCollisionComponent)
	: _pCollisionComponent(pCollisionComponent)
{
	assert(_pCollisionComponent);
}

void CollisionDeregisterCommand::execute()
{
	CollisionComponentAttorney::RegistrationAccess::DeregisterFromScene(_pCollisionComponent);
}
