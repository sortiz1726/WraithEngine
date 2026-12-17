#include "CollidableGroup.h"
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
		StorageReference itCollidable = _registeredEntities.begin();

		CollisionComponent* pCollisionComponent = *itCollidable;

		aabb.computeData(pCollisionComponent->getBSphere());

		minVertex = aabb.getMinWorldVertex();
		maxVertex = aabb.getMaxWorldVertex();

		++itCollidable;

		while (itCollidable != _registeredEntities.end())
		{
			pCollisionComponent = *itCollidable;
			aabb.computeData(pCollisionComponent->getBSphere());

			minVertex.set(MathTools::Min(aabb.getMinWorldVertex(), minVertex));
			maxVertex.set(MathTools::Max(aabb.getMaxWorldVertex(), maxVertex));

			++itCollidable;
		}
	}

	_pGroupAABB->setMinMaxWorldVertex(minVertex, maxVertex);
}

bool CollisionGroup::isEmpty() const
{
	return _registeredEntities.empty();
}