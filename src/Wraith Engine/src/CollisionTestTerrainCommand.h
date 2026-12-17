#ifndef _CollisionTestTerrainCommand
#define _CollisionTestTerrainCommand

#include "CollisionTestCommand.h"

class CollisionGroup;
class CollisionDispatchBase;
class CollisionComponent;
class Terrain;

class CollisionTestTerrainCommand : public CollisionTestCommand
{
public:
	CollisionTestTerrainCommand() = delete;
	CollisionTestTerrainCommand(const CollisionTestTerrainCommand&) = default;
	CollisionTestTerrainCommand& operator=(const CollisionTestTerrainCommand&) = default;
	CollisionTestTerrainCommand(CollisionTestTerrainCommand&&) = default;
	CollisionTestTerrainCommand& operator=(CollisionTestTerrainCommand&&) = default;
	~CollisionTestTerrainCommand();

	CollisionTestTerrainCommand(CollisionGroup*);

	// Inherited via CollisionTestCommand
	virtual void execute() override;

private:
	void testCollisionGroup(CollisionGroup*) const;
	void debugTestCollisionGroup(CollisionGroup*) const;
	void processCallback(CollisionComponent* pCollisionComponent) const;

private:
	CollisionGroup* _pCollidableGroup;

};
#endif // !_CollisionTestTerrainCommand

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionTestTerrainCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------