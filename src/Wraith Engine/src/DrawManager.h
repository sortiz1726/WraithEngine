#ifndef WRAITH_DRAW_MANAGER_H
#define WRAITH_DRAW_MANAGER_H

#include <list>
#include "Draw2DManager.h"

class DrawComponent;

class DrawManager
{
	typedef std::list<DrawComponent*> StorageList;

public:
	typedef StorageList::iterator StorageListReference;

public:
	DrawManager() = default;
	DrawManager(const DrawManager& drawManager) = delete;
	DrawManager& operator=(const DrawManager& drawManager) = delete;
	DrawManager(DrawManager&& drawManager) = delete;
	DrawManager& operator=(DrawManager&& drawManager) = delete;
	~DrawManager();

	/**********************************************************************************************//**
	 * <summary> Registers a DrawComponent entity for DrawComponent::draw(). </summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pDrawComponent"> a DrawComponent entity pointer.</param>
	 **************************************************************************************************/
	void registerEntity(DrawComponent* pDrawComponent);

	/**********************************************************************************************//**
	 * <summary> Deregisters a DrawComponent entity from DrawCopmonent::draw(). </summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pDrawComponent"> a DrawComponent entity pointer. </param>
	 **************************************************************************************************/
	void deregisterEntity(DrawComponent* pDrawComponent);

	/**********************************************************************************************//**
	 * <summary> Registers a DrawComponent entity for DrawComponent::draw2D(). </summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pDrawComponent"> a DrawComponent entity pointer. </param>
	 **************************************************************************************************/
	void register2DEntity(DrawComponent* pDrawComponent);

	/**********************************************************************************************//**
	 * <summary> Deregisters a DrawComponent entity from DrawComponent::draw2D(). </summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pDrawComponent"> a DrawComponent entity pointer. </param>
	 **************************************************************************************************/
	void deregister2DEntity(DrawComponent* pDrawComponent);

	/**********************************************************************************************//**
	 * <summary> Process the registered entities.</summary>
	 *
	 * <remarks> Called ONLY by the current Scene in Scene::Update().
	 * 			 Also calls on Draw2DManager::processEntities() 
	 * 			 after processing its own entities. </remarks>
	 **************************************************************************************************/
	void processEntities();

private:
	StorageList _registeredEntities;

	Draw2DManager _drawable2DManager;
};

#endif // !WRAITH_DRAW_MANAGER_H

//-----------------------------------------------------------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------------------------------------------------------