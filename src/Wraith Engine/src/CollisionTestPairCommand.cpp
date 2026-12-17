#include "CollisionTestPairCommand.h"

#include "CollidableGroup.h"
#include "CollisionDispatch.h"
#include "CollisionComponent.h"
#include "CollisionVolumeAABB.h"
#include "CollisionVolumeBSphere.h"
#include "MathTools.h"
#include "Visualizer.h"
#include "Colors.h"

#ifndef CollisionTestPairCommand_DEBUG
#define CollisionTestPairCommand_DEBUG 0
#endif // !CollisionTestPairCommand_DEBUG

CollisionTestPairCommand::CollisionTestPairCommand(CollisionGroup* pCollidableGroup1, CollisionGroup* pCollidableGroup2, CollisionDispatchBase* pCollisionDispatch)
	: _pCollidableGroup_1(pCollidableGroup1),
	_pCollidableGroup_2(pCollidableGroup2),
	_pCollisionDispatch(pCollisionDispatch)
{}

CollisionTestPairCommand::~CollisionTestPairCommand()
{
	delete _pCollisionDispatch;
}

void CollisionTestPairCommand::execute()
{
	testCollisionGroups(_pCollidableGroup_1, _pCollidableGroup_2);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Execute helpers
//-----------------------------------------------------------------------------------------------------------------------------

void CollisionTestPairCommand::testCollisionGroups(CollisionGroup* pCollidableGroup_1, CollisionGroup* pCollidableGroup_2) const
{
	if (pCollidableGroup_1->isEmpty() || pCollidableGroup_2->isEmpty()) return;

	const CollisionVolumeAABB& groupAABB_1 = pCollidableGroup_1->getGroupAABB();
	const CollisionVolumeAABB& groupAABB_2 = pCollidableGroup_2->getGroupAABB();

	// If group AABB 1 collides with group AABB 2 then...
	if (MathTools::Intersect(groupAABB_1, groupAABB_2))
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(groupAABB_1, Colors::Red);
		Visualizer::ShowCollisionVolume(groupAABB_2, Colors::Red);
#endif // CollisionTestPairCommand_DEBUG

		const CollisionGroup::Collection& collection_1 = _pCollidableGroup_1->getColliderCollection();
		for (CollisionComponent* pCollisionComponent : collection_1)
		{
			testCollidableAgainstCollisionGroup(pCollisionComponent, pCollidableGroup_2);
		}
	}
	else
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(groupAABB_1);
		Visualizer::ShowCollisionVolume(groupAABB_2);
#endif // CollisionTestPairCommand_DEBUG
	}
}

void CollisionTestPairCommand::testCollidableAgainstCollisionGroup(CollisionComponent* pCollisionComponent, CollisionGroup* pCollisionGroup) const
{
	const CollisionVolumeBSphere& collisionComponentBSphere = pCollisionComponent->getBSphere();
	const CollisionVolumeAABB& collisionGroupAABB = pCollisionGroup->getGroupAABB();

	// If collisionComponent's Sphere collides with collisionGroups's AABB then...
	if (MathTools::Intersect(collisionComponentBSphere, collisionGroupAABB))
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(BSphere_1, Colors::Red);
		Visualizer::ShowCollisionVolume(groupAABB_2, Colors::Red);
#endif // CollisionTestPairCommand_DEBUG
		const CollisionGroup::Collection& colliderCollection = _pCollidableGroup_2->getColliderCollection();
		for (CollisionComponent* pOtherCollisionComponent : colliderCollection)
		{
			testCollidablesBSphere(pCollisionComponent, pOtherCollisionComponent);
		}
	}
	else
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(BSphere_1);
		Visualizer::ShowCollisionVolume(groupAABB_2);
#endif // CollisionTestPairCommand_DEBUG
	}
}

void CollisionTestPairCommand::testCollidablesBSphere(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const
{
	const CollisionVolumeBSphere& BSphereLeft = pCollisionComponentLeft->getBSphere();
	const CollisionVolumeBSphere& BSphereRight = pCollisionComponentRight->getBSphere();

	// If collisionComponent's Sphere collides with collisionComponent's Sphere then..
	if (MathTools::Intersect(BSphereLeft, BSphereRight))
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(BSphere_1, Colors::Red);
		Visualizer::ShowCollisionVolume(BSphere_2, Colors::Red);
#endif // CollisionTestPairCommand_DEBUG

		testCollidablesCollisionVolume(pCollisionComponentLeft, pCollisionComponentRight);
	}
	else
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(BSphere_1);
		Visualizer::ShowCollisionVolume(BSphere_2);
#endif // CollisionTestPairCommand_DEBUG
	}
}

void CollisionTestPairCommand::testCollidablesCollisionVolume(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const
{
	const CollisionVolume& collisionVolumeLeft = pCollisionComponentLeft->getCollisionVolume();
	const CollisionVolume& collisionVolumeRight = pCollisionComponentRight->getCollisionVolume();

	// If collidables's collision volume 1 collides with collidables's collision volume 2 then..
	if (MathTools::Intersect(collisionVolumeLeft, collisionVolumeRight))
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(collisionVolume_1, Colors::Red);
		Visualizer::ShowCollisionVolume(collisionVolume_2, Colors::Red);
#endif // CollisionTestPairCommand_DEBUG

		_pCollisionDispatch->processCallBacks(pCollisionComponentLeft, pCollisionComponentRight);
	}
	else
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(collisionVolume_1, Colors::Green);
		Visualizer::ShowCollisionVolume(collisionVolume_2, Colors::Green);
#endif // CollisionTestPairCommand_DEBUG
	}
}
