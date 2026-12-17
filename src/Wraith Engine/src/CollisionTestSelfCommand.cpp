#include "CollisionTestSelfCommand.h"

#include "CollidableGroup.h"
#include "CollisionDispatch.h"
#include "CollisionComponent.h"
#include "CollisionVolumeAABB.h"
#include "CollisionVolumeBSphere.h"
#include "MathTools.h"
#include "Visualizer.h"
#include "Colors.h"

#ifndef CollisionTestSelfCommand_DEBUG
#define CollisionTestSelfCommand_DEBUG 0
#endif // !CollisionTestSelfCommand_DEBUG

CollisionTestSelfCommand::CollisionTestSelfCommand(CollisionGroup* pCollidableGroup, CollisionDispatchBase* pCollisionDispatch)
	: _pCollidableGroup(pCollidableGroup),
	_pCollisionDispatch(pCollisionDispatch)
{}

CollisionTestSelfCommand::~CollisionTestSelfCommand()
{
	delete _pCollisionDispatch;
}

void CollisionTestSelfCommand::execute()
{
	testCollisionGroup(_pCollidableGroup);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Execute helpers
//-----------------------------------------------------------------------------------------------------------------------------
void CollisionTestSelfCommand::testCollisionGroup(CollisionGroup* pCollidableGroup) const
{
	const CollisionGroup::Collection& collection = pCollidableGroup->getColliderCollection();

	for (auto current = collection.begin(); current != collection.end(); current++)
	{
		for (auto afterCurrent = std::next(current); afterCurrent != collection.end(); afterCurrent++)
		{
			CollisionComponent* pCollisionComponent_1 = *current;
			CollisionComponent* pCollisionComponent_2 = *afterCurrent;
			testCollidablesBSphere(pCollisionComponent_1, pCollisionComponent_2);
		}
	}
}

void CollisionTestSelfCommand::testCollidablesBSphere(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const
{
	const CollisionVolumeBSphere& BSphereLeft = pCollisionComponentLeft->getBSphere();
	const CollisionVolumeBSphere& BSphereRight = pCollisionComponentRight->getBSphere();

	// If collisonComponent's Sphere collides with collisionComponent's Sphere then..
	if (MathTools::Intersect(BSphereLeft, BSphereRight))
	{
#if CollisionTestSelfCommand_DEBUG
		Visualizer::ShowCollisionVolume(BSphere_1, Colors::Red);
		Visualizer::ShowCollisionVolume(BSphere_2, Colors::Red);
#endif // CollisionTestSelfCommand_DEBUG

		testCollidablesCollisionVolume(pCollisionComponentLeft, pCollisionComponentRight);
	}
	else
	{
#if CollisionTestSelfCommand_DEBUG
		Visualizer::ShowCollisionVolume(BSphere_1);
		Visualizer::ShowCollisionVolume(BSphere_2);
#endif // CollisionTestSelfCommand_DEBUG
	}
}

void CollisionTestSelfCommand::testCollidablesCollisionVolume(CollisionComponent* pCollsionComponentLeft, CollisionComponent* pCollisionComponentRight) const
{
	const CollisionVolume& collisionVolumeLeft = pCollsionComponentLeft->getCollisionVolume();
	const CollisionVolume& collisionVolumeRight = pCollisionComponentRight->getCollisionVolume();

	// If collidables's collision volume 1 collides with collidables's collision volume 2 then..
	if (MathTools::Intersect(collisionVolumeLeft, collisionVolumeRight))
	{
#if CollisionTestSelfCommand_DEBUG
		Visualizer::ShowCollisionVolume(collisionVolume_1, Colors::Red);
		Visualizer::ShowCollisionVolume(collisionVolume_2, Colors::Red);
#endif // CollisionTestSelfCommand_DEBUG

		_pCollisionDispatch->processCallBacks(pCollsionComponentLeft, pCollisionComponentRight);
	}
	else
	{
#if CollisionTestSelfCommand_DEBUG
		Visualizer::ShowCollisionVolume(collisionVolume_1);
		Visualizer::ShowCollisionVolume(collisionVolume_2);
#endif // CollisionTestSelfCommand_DEBUG
	}
}
