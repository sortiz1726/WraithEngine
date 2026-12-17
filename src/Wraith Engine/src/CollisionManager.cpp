#include "CollisionManager.h"
#include "CollidableGroup.h"
#include "CollisionTestCommand.h"
#include "CollisionVolumeAABB.h"
#include "Visualizer.h"
#include "Colors.h"

CollisionManager::CollisionTypeID CollisionManager::NextCollisionIDNumber = 0;
const size_t CollisionManager::MAX_GROUP_SIZE = 20;

CollisionManager::CollisionManager()
{
	_collisionGroups.resize(CollisionManager::MAX_GROUP_SIZE, nullptr);

	for (CollisionGroup*& pCollidableGroups : _collisionGroups)
	{
		pCollidableGroups = new CollisionGroup();
	}
}

//-----------------------------------------------------------------------------------------------------------------------------
// Deinitialization
//-----------------------------------------------------------------------------------------------------------------------------
CollisionManager::~CollisionManager()
{
	deinitializeCollisionGroups();
	deinitializeCollisionTestCommands();
}

void CollisionManager::deinitializeCollisionGroups()
{
	for (CollisionGroup* pCollidableGroup : _collisionGroups)
	{
		delete pCollidableGroup;
	}
	_collisionGroups.clear();
}

void CollisionManager::deinitializeCollisionTestCommands()
{
	for (CollisionTestCommand* pCommand : _collisionTestCommands)
	{
		delete pCommand;
	}
	_collisionTestCommands.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------
// Process Collision
//-----------------------------------------------------------------------------------------------------------------------------
void CollisionManager::processCollisions()
{
	// First update all group AABBs before...
	for (CollisionGroup* pCollidableGroup : _collisionGroups)
	{
		pCollidableGroup->updateGroupAABB();
	}

	// Executing the commands to test the collision
	for (CollisionTestCommand* pCommand : _collisionTestCommands)
	{
		pCommand->execute();
	}
}

//-----------------------------------------------------------------------------------------------------------------------------
// Setting/Getting Collision Groups
//-----------------------------------------------------------------------------------------------------------------------------
CollisionGroup* CollisionManager::getCollisionGroup(CollisionTypeID collisionIDIndex) const
{
	return _collisionGroups.at(collisionIDIndex);
}

void CollisionManager::setGroupForTypeID(CollisionTypeID collisionIDIndex)
{
	if (_collisionGroups.at(collisionIDIndex) == nullptr)
	{
		_collisionGroups.at(collisionIDIndex) = new CollisionGroup();
	}
}

// ---> Setting Collision Groups helper
void CollisionManager::checkAndAdjustForIndex(CollisionTypeID collisionIDIndex)
{
	if (!isValidIndex(collisionIDIndex))
	{
		resizeToFit(collisionIDIndex);
	}
}

bool CollisionManager::isValidIndex(CollisionTypeID collisionIDIndex) const
{
	return (_collisionGroups.size() > static_cast<size_t>(collisionIDIndex));
}

void CollisionManager::resizeToFit(CollisionTypeID collisionIDIndex)
{
	_collisionGroups.resize(collisionIDIndex + 1, nullptr);
}