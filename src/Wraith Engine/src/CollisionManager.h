#ifndef _CollisionManager
#define _CollisionManager

#include <vector>
#include <list>

#include "CollisionDispatch.h"
#include "CollisionTestPairCommand.h"
#include "CollisionTestSelfCommand.h"
#include "CollisionTestTerrainCommand.h"
#include "TypeID.h"

class CollisionGroup;

class CollisionManager
{
private:
	typedef WraithTypes::TypeID CollisionTypeID;
public:
	static const CollisionTypeID ID_UNDEFINED = -1;
private:
	typedef std::vector<CollisionGroup*> GroupCollection;
	typedef std::list<CollisionTestCommand*> StorageList;

public:
	CollisionManager();
	CollisionManager(const CollisionManager&) = delete;
	CollisionManager& operator=(const CollisionManager&) = delete;
	CollisionManager(CollisionManager&&) = delete;
	CollisionManager& operator=(CollisionManager&&) = delete;
	~CollisionManager();

	/**********************************************************************************************//**
	 * <summary> Sets collision pair test for the current scene</summary>
	 *
	 * <typeparam name="UserClass1"> Type of the user class 1.</typeparam>
	 * <typeparam name="UserClass2"> Type of the user class 2.</typeparam>
	 **************************************************************************************************/
	template<class UserClass1, class UserClass2>
	void setCollisionPair(WraithTypes::TypeID classTypeIDLeft, WraithTypes::TypeID classTypeIDRight)
	{
		setGroupForTypeID(classTypeIDLeft);
		setGroupForTypeID(classTypeIDRight);
		CollisionGroup* pCollisionGroupLeft = _collisionGroups.at(classTypeIDLeft);
		CollisionGroup* pCollisionGroupRight = _collisionGroups.at(classTypeIDRight);
	
		CollisionDispatch<UserClass1, UserClass2>* pDispatch = new CollisionDispatch<UserClass1, UserClass2>();
	
		_collisionTestCommands.push_back(new CollisionTestPairCommand(pCollisionGroupLeft, pCollisionGroupRight, pDispatch));
	}

	/**********************************************************************************************//**
	 * <summary> Sets collision self test for current scene</summary>
	 *
	 * <typeparam name="UserClass"> Type of the user class.</typeparam>
	 **************************************************************************************************/
	template<class UserClass>
	void setCollisionSelf(WraithTypes::TypeID classTypeID)
	{
		setGroupForTypeID(classTypeID);
		CollisionGroup* pCollisionGroup = _collisionGroups.at(classTypeID);
	
		CollisionDispatch<UserClass, UserClass>* pDispatch = new CollisionDispatch<UserClass, UserClass>();
	
		_collisionTestCommands.push_back(new CollisionTestSelfCommand(pCollisionGroup, pDispatch));
	}

	/**********************************************************************************************//**
	* <summary> Sets collision terrain test for current scene</summary>
	*
	* <typeparam name="UserClass"> Type of the user class.</typeparam>
	**************************************************************************************************/
	template<class UserClass>
	void setCollisionTerrain()
	{
		CollisionGroup* pCollisiongroup = _collisionGroups.at(getCollisionTypeID<UserClass>());

		_collisionTestCommands.push_back(new CollisionTestTerrainCommand(pCollisiongroup));
	}

	/**********************************************************************************************//**
	 * <summary> Gets collision group.</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="id"> The identifier.</param>
	 *
	 * <returns> the collision group.</returns>
	 **************************************************************************************************/
	CollisionGroup* getCollisionGroup(CollisionTypeID id) const;

	/**********************************************************************************************//**
	 * <summary> Process the registered collisions.</summary>
	 *
	 * <remarks> Called only by the current Scene in Scene::Update(). </remarks>
	 **************************************************************************************************/
	void processCollisions();

private:	
	// Setting Collision Group
	void setGroupForTypeID(CollisionTypeID);
	// ---> Set Collision Group helper
	void checkAndAdjustForIndex(CollisionTypeID);
	bool isValidIndex(CollisionTypeID) const;
	void resizeToFit(CollisionTypeID);

	// Deinitializaton
	void deinitializeCollisionGroups();
	void deinitializeCollisionTestCommands();

private:
	static CollisionTypeID NextCollisionIDNumber;

	GroupCollection _collisionGroups;
	StorageList _collisionTestCommands;
	
	static const size_t MAX_GROUP_SIZE;
};
#endif // !_CollisionManager

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionManager Comment Template
//-----------------------------------------------------------------------------------------------------------------------------