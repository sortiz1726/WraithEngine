#ifndef WRAITH_UPDATE_MANAGER_H
#define WRAITH_UPDATE_MANAGER_H

#include <list>

class UpdateComponent;

class UpdateManager
{
	typedef std::list<UpdateComponent*> StorageList;

public:
	typedef StorageList::iterator StorageListReference;

public:
	// Big Six
	UpdateManager() = default;
	UpdateManager(const UpdateManager& updateManager) = delete;
	UpdateManager& operator=(const UpdateManager& updateManager) = delete;
	UpdateManager(UpdateManager&& updateManager) = delete;
	UpdateManager& operator=(UpdateManager&& updateManager) = delete;
	~UpdateManager();

	/**********************************************************************************************//**
	 * <summary> Registers an UpdateComponent.</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pUpdateComponent"> the entity UpdateComponent.</param>
	 **************************************************************************************************/
	void registerEntity(UpdateComponent* pUpdateComponent);

	/**********************************************************************************************//**
	 * <summary> Deregisters an UpdateComponent entity.</summary>
	 *
	 * <remarks> .</remarks>
	 *
	 * <param name="pUpdateComponent"> the UpdateComponent entity.</param>
	 **************************************************************************************************/
	void deregisterEntity(UpdateComponent* pUpdateComponent);

	/**********************************************************************************************//**
	 * <summary> Process the registered entities.</summary>
	 *
	 * <remarks> Called only by the current Scene in Scene::Update()</remarks>
	 **************************************************************************************************/
	void processEntities();

private:
	StorageList _registeredEntities;
};

#endif // !WRAITH_UPDATE_MANAGER_H