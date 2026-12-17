#ifndef _CollisionTestPairCommand
#define _CollisionTestPairCommand

#include "CollisionTestCommand.h"

class CollisionGroup;
class CollisionDispatchBase;
class CollisionComponent;

class CollisionTestPairCommand : public CollisionTestCommand
{
public:
	CollisionTestPairCommand() = delete;
	CollisionTestPairCommand(const CollisionTestPairCommand&) = default;
	CollisionTestPairCommand& operator=(const CollisionTestPairCommand&) = default;
	CollisionTestPairCommand(CollisionTestPairCommand&&) = default;
	CollisionTestPairCommand& operator=(CollisionTestPairCommand&&) = default;
	~CollisionTestPairCommand();

	CollisionTestPairCommand(CollisionGroup*, CollisionGroup*, CollisionDispatchBase*);

	// Inherited via CollisionTestCommand
	virtual void execute() override;

private:
	// Execute helpers
	void testCollisionGroups(CollisionGroup*, CollisionGroup*) const;

	void testCollidableAgainstCollisionGroup(CollisionComponent* pCollisionComponent, CollisionGroup* pCollisionGroup) const;
	void testCollidablesBSphere(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const;
	void testCollidablesCollisionVolume(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const;

private:
	CollisionGroup* _pCollidableGroup_1;
	CollisionGroup* _pCollidableGroup_2;
	CollisionDispatchBase* _pCollisionDispatch;

};
#endif // !_CollisionTestPairCommand

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionTestPairCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------