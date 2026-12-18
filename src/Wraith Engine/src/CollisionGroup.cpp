#include "CollisionGroup.h"
#include "CollisionComponentAttorney.h"
#include "CollisionVolumeAABB.h"
#include "MathTools.h"

CollisionGroup::CollisionGroup()
	: _pGroupAABB(new CollisionVolumeAABB())
{}

CollisionGroup::~CollisionGroup()
{
	delete _pGroupAABB;
}

//-----------------------------------------------------------------------------------------------------------------------------
// Registration/Deregistration
//-----------------------------------------------------------------------------------------------------------------------------
void CollisionGroup::registerEntity(CollisionComponent* pCollisionComponent, StorageReference& storageReference)
{
	storageReference = _registeredEntities.insert(_registeredEntities.end(), pCollisionComponent);
}

void CollisionGroup::deregisterEntity(const StorageReference& deleteReference)
{
	_registeredEntities.erase(deleteReference);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Getting Collider Collection
//-----------------------------------------------------------------------------------------------------------------------------
const CollisionGroup::Collection& CollisionGroup::getColliderCollection() const
{
	return _registeredEntities;
}

const CollisionVolumeAABB& CollisionGroup::getGroupAABB() const
{
	return *_pGroupAABB;
}

void CollisionGroup::updateGroupAABB()
{
	Vect minVertex = Vect(0.0f, 0.0f, 0.0f);
	Vect maxVertex = Vect(0.0f, 0.0f, 0.0f);

	if (!_registeredEntities.empty())
	{
		CollisionVolumeAABB aabb;
		StorageReference itCollisionComponent = _registeredEntities.begin();

		CollisionComponent* pCollisionComponent = *itCollisionComponent;

		aabb.computeData(pCollisionComponent->getBSphere());

		minVertex = aabb.getMinWorldVertex();
		maxVertex = aabb.getMaxWorldVertex();

		++itCollisionComponent;

		while (itCollisionComponent != _registeredEntities.end())
		{
			pCollisionComponent = *itCollisionComponent;
			aabb.computeData(pCollisionComponent->getBSphere());

			minVertex.set(MathTools::Min(aabb.getMinWorldVertex(), minVertex));
			maxVertex.set(MathTools::Max(aabb.getMaxWorldVertex(), maxVertex));

			++itCollisionComponent;
		}
	}

	_pGroupAABB->setMinMaxWorldVertex(minVertex, maxVertex);
}

bool CollisionGroup::isEmpty() const
{
	return _registeredEntities.empty();
}