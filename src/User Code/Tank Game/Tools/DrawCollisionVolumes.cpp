#include "DrawCollisionVolumes.h"
#include "Visualizer.h"

#include "UpdateComponent.h"

DrawCollisionVolumes::DrawCollisionVolumes()
{
	_pUpdateComponent = AddNewComponent<UpdateComponent>();
	_pUpdateComponent->setCallback([this]() { update(); });
	_pUpdateComponent->submitRegistration();
}

void DrawCollisionVolumes::addCollisionVolume(const CollisionVolumeOBB& collisionVolume)
{
	_collisionVolumes.push_back(collisionVolume);
}

void DrawCollisionVolumes::update()
{
	for (auto& collisionVolume : _collisionVolumes)
	{
		Visualizer::ShowCollisionVolume(collisionVolume);
	}
}
