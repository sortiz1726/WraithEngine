#ifndef _CollidableGroup
#define _CollidableGroup

#include <list>

class CollisionComponent;
class CollisionVolumeAABB;

/**********************************************************************************************//**
 * <summary> A collision group holding CollisionComponent of a specific type</summary>
 *
 * <remarks> </remarks>
 **************************************************************************************************/
class CollisionGroup
{
public:
	typedef std::list<CollisionComponent*> Collection;
	typedef Collection::iterator StorageReference;

public:
	CollisionGroup();
	CollisionGroup(const CollisionGroup&) = default;
	CollisionGroup& operator=(const CollisionGroup&) = default;
	CollisionGroup(CollisionGroup&&) = default;
	CollisionGroup& operator=(CollisionGroup&&) = default;
	~CollisionGroup();

	/**********************************************************************************************//**
	 * <summary> Registers the entity.</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pCollisionComponent"> the CollisionComponent.</param>
	 * <param name="rStorageReference"> [in,out] The storage reference.</param>
	 **************************************************************************************************/
	void registerEntity(CollisionComponent* pCollisionComponent, StorageReference& storageReference);

	/**********************************************************************************************//**
	 * <summary> Deregisters the entity described by StorageReference.</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="StorageReference"> The storage reference.</param>
	 **************************************************************************************************/
	void deregisterEntity(const StorageReference& StorageReference);

	void updateGroupAABB();

	// Getting Collider Collection
	const Collection& getColliderCollection() const;

	const CollisionVolumeAABB& getGroupAABB() const;

	bool isEmpty() const;

private:
	Collection _registeredEntities;
	CollisionVolumeAABB* _pGroupAABB;
};
#endif // !_CollidableGroup

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionGroup Comment Template
//-----------------------------------------------------------------------------------------------------------------------------