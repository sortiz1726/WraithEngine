#ifndef WRAITH_COLLISION_TEST_SELF_COMMAND_H
#define WRAITH_COLLISION_TEST_SELF_COMMAND_H

#include "CollisionTestCommand.h"

class CollisionGroup;
class CollisionDispatchBase;
class CollisionComponent;

class CollisionTestSelfCommand : public CollisionTestCommand
{
public:
	CollisionTestSelfCommand() = delete;
	CollisionTestSelfCommand(const CollisionTestSelfCommand&) = default;
	CollisionTestSelfCommand& operator=(const CollisionTestSelfCommand&) = default;
	CollisionTestSelfCommand(CollisionTestSelfCommand&&) = default;
	CollisionTestSelfCommand& operator=(CollisionTestSelfCommand&&) = default;
	// Is it a base class? Should it be virtual?
	~CollisionTestSelfCommand();

	CollisionTestSelfCommand(CollisionGroup*, CollisionDispatchBase*);

	// Inherited via CollisionTestCommand
	virtual void execute() override;

private:
	// Execute helpers
	void testCollisionGroup(CollisionGroup*) const;

	void testCollisionBSpheres(CollisionComponent* pCollisionComponentLeft, CollisionComponent* pCollisionComponentRight) const;
	void testCollisionVolume(CollisionComponent* pCollsionComponentLeft, CollisionComponent* pCollisionComponentRight) const;

private:
	CollisionGroup* _pCollisionGroup;
	CollisionDispatchBase* _pCollisionDispatch;

};
#endif // !WRAITH_COLLISION_TEST_SELF_COMMAND_H

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionTestSelfCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------