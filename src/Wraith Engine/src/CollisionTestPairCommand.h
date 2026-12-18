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
	void testCollisionGroups(CollisionGroup* pCollisionGroupLeft, CollisionGroup* pCollisionGroupRight) const;

	void testCollisionAgainstCollisionGroup(CollisionComponent* pCollisionComponent, CollisionGroup* pCollisionGroup) const;
	void testCollisionBSpheres(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const;
	void testCollisionVolumes(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const;

private:
	CollisionGroup* _pCollisionGroupLeft;
	CollisionGroup* _pCollisionGroupRight;
	CollisionDispatchBase* _pCollisionDispatch;

};
#endif // !_CollisionTestPairCommand

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionTestPairCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------