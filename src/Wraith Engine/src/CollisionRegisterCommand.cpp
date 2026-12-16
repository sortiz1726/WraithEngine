#include "CollisionRegisterCommand.h"

#include "CollidableAttorney.h"

// Update to use ONLY CollisionComponent
CollisionRegisterCommand::CollisionRegisterCommand(Collidable* pCollidable)
	: _pCollidable(pCollidable)
{}

CollisionRegisterCommand::CollisionRegisterCommand(CollisionComponent* pCollisionComponent)
	: _pCollisionComponent(pCollisionComponent)
{
}

void CollisionRegisterCommand::execute()
{
	// Update to use ONLY CollisionComponent
	CollidableAttorney::RegistrationAccess::RegisterToScene(_pCollidable);
	//CollidableAttorney::RegistrationAccess::RegisterToScene(_pCollisionComponent);
}
