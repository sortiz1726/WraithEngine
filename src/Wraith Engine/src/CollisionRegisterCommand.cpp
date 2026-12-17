#include "CollisionRegisterCommand.h"

#include "CollidableAttorney.h"

CollisionRegisterCommand::CollisionRegisterCommand(CollisionComponent* pCollisionComponent)
	: _pCollisionComponent(pCollisionComponent)
{
}

void CollisionRegisterCommand::execute()
{
	CollisionComponentAttorney::RegistrationAccess::RegisterToScene(_pCollisionComponent);
}
