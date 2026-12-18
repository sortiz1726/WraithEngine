#include "CollisionTestPairCommand.h"

#include "CollisionGroup.h"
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

CollisionTestPairCommand::CollisionTestPairCommand(CollisionGroup* pCollisionGroupLeft, CollisionGroup* pCollisionGroupRight, CollisionDispatchBase* pCollisionDispatch)
	: _pCollisionGroupLeft(pCollisionGroupLeft),
	_pCollisionGroupRight(pCollisionGroupRight),
	_pCollisionDispatch(pCollisionDispatch)
{}

CollisionTestPairCommand::~CollisionTestPairCommand()
{
	delete _pCollisionDispatch;
}

void CollisionTestPairCommand::execute()
{
	testCollisionGroups(_pCollisionGroupLeft, _pCollisionGroupRight);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Execute helpers
//-----------------------------------------------------------------------------------------------------------------------------

void CollisionTestPairCommand::testCollisionGroups(CollisionGroup* pCollisionGroupLeft, CollisionGroup* pCollisionGroupRight) const
{
	if (pCollisionGroupLeft->isEmpty() || pCollisionGroupRight->isEmpty()) return;

	const CollisionVolumeAABB& collisionVolumeGroupAABBLeft = pCollisionGroupLeft->getGroupAABB();
	const CollisionVolumeAABB& collisionVolumeGroupAABBRight = pCollisionGroupRight->getGroupAABB();

	// If group AABB 1 collides with group AABB 2 then...
	if (MathTools::Intersect(collisionVolumeGroupAABBLeft, collisionVolumeGroupAABBRight))
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(groupAABB_1, Colors::Red);
		Visualizer::ShowCollisionVolume(groupAABB_2, Colors::Red);
#endif // CollisionTestPairCommand_DEBUG

		const CollisionGroup::Collection& colliderCollectionLeft = _pCollisionGroupLeft->getColliderCollection();
		for (CollisionComponent* pCollisionComponentLeft : colliderCollectionLeft)
		{
			testCollisionAgainstCollisionGroup(pCollisionComponentLeft, pCollisionGroupRight);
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

void CollisionTestPairCommand::testCollisionAgainstCollisionGroup(CollisionComponent* pCollisionComponent, CollisionGroup* pCollisionGroup) const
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
		const CollisionGroup::Collection& colliderCollection = _pCollisionGroupRight->getColliderCollection();
		for (CollisionComponent* pOtherCollisionComponent : colliderCollection)
		{
			testCollisionBSpheres(pCollisionComponent, pOtherCollisionComponent);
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

void CollisionTestPairCommand::testCollisionBSpheres(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const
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

		testCollisionVolumes(pCollisionComponentLeft, pCollisionComponentRight);
	}
	else
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(BSphere_1);
		Visualizer::ShowCollisionVolume(BSphere_2);
#endif // CollisionTestPairCommand_DEBUG
	}
}

void CollisionTestPairCommand::testCollisionVolumes(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const
{
	const CollisionVolume& collisionVolumeLeft = pCollisionComponentLeft->getCollisionVolume();
	const CollisionVolume& collisionVolumeRight = pCollisionComponentRight->getCollisionVolume();

	// If collisionVolumeLeft collides with collisionVolume right then..
	if (MathTools::Intersect(collisionVolumeLeft, collisionVolumeRight))
	{
#if CollisionTestPairCommand_DEBUG
		Visualizer::ShowCollisionVolume(collisionVolumeLeft, Colors::Red);
		Visualizer::ShowCollisionVolume(collisionVolumeRight, Colors::Red);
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
