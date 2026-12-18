#include "CollisionTestSelfCommand.h"

#include "CollisionGroup.h"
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

CollisionTestSelfCommand::CollisionTestSelfCommand(CollisionGroup* pCollisionGroup, CollisionDispatchBase* pCollisionDispatch)
	: _pCollisionGroup(pCollisionGroup),
	_pCollisionDispatch(pCollisionDispatch)
{}

CollisionTestSelfCommand::~CollisionTestSelfCommand()
{
	delete _pCollisionDispatch;
}

void CollisionTestSelfCommand::execute()
{
	testCollisionGroup(_pCollisionGroup);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Execute helpers
//-----------------------------------------------------------------------------------------------------------------------------
void CollisionTestSelfCommand::testCollisionGroup(CollisionGroup* pCollisionGroup) const
{
	const CollisionGroup::Collection& collection = pCollisionGroup->getColliderCollection();

	for (auto current = collection.begin(); current != collection.end(); current++)
	{
		for (auto afterCurrent = std::next(current); afterCurrent != collection.end(); afterCurrent++)
		{
			CollisionComponent* pCollisionComponentLeft = *current;
			CollisionComponent* pCollisionComponentRight = *afterCurrent;
			testCollisionBSpheres(pCollisionComponentLeft, pCollisionComponentRight);
		}
	}
}

void CollisionTestSelfCommand::testCollisionBSpheres(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const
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

		testCollisionVolume(pCollisionComponentLeft, pCollisionComponentRight);
	}
	else
	{
#if CollisionTestSelfCommand_DEBUG
		Visualizer::ShowCollisionVolume(BSphere_1);
		Visualizer::ShowCollisionVolume(BSphere_2);
#endif // CollisionTestSelfCommand_DEBUG
	}
}

void CollisionTestSelfCommand::testCollisionVolume(CollisionComponent* pCollsionComponentLeft, CollisionComponent* pCollisionComponentRight) const
{
	const CollisionVolume& collisionVolumeLeft = pCollsionComponentLeft->getCollisionVolume();
	const CollisionVolume& collisionVolumeRight = pCollisionComponentRight->getCollisionVolume();

	// If collisionVolumeLeft collides with collisionVolumeRight then..
	if (MathTools::Intersect(collisionVolumeLeft, collisionVolumeRight))
	{
#if CollisionTestSelfCommand_DEBUG
		Visualizer::ShowCollisionVolume(collisionVolumeLeft, Colors::Red);
		Visualizer::ShowCollisionVolume(collisionVolumeRight, Colors::Red);
#endif // CollisionTestSelfCommand_DEBUG

		_pCollisionDispatch->processCallBacks(pCollsionComponentLeft, pCollisionComponentRight);
	}
	else
	{
#if CollisionTestSelfCommand_DEBUG
		Visualizer::ShowCollisionVolume(collisionVolumeLeft);
		Visualizer::ShowCollisionVolume(collisionVolumeRight);
#endif // CollisionTestSelfCommand_DEBUG
	}
}
