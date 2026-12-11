#ifndef _DrawableManager
#define _DrawableManager

#include <list>
#include "Drawable2DManager.h"

class DrawComponent;

class DrawableManager
{
private:
	typedef std::list<DrawComponent*> StorageList;
public:
	typedef StorageList::iterator StorageListReference;

public:
	DrawableManager() = default;
	DrawableManager(const DrawableManager&) = delete;
	DrawableManager& operator=(const DrawableManager&) = delete;
	DrawableManager(DrawableManager&&) = delete;
	DrawableManager& operator=(DrawableManager&&) = delete;
	~DrawableManager();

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
	 * 			 Also calls on Drawable2DManager::processEntities() 
	 * 			 after processing its own entities. </remarks>
	 **************************************************************************************************/
	void processEntities();

private:
	StorageList _registeredEntities;

	Drawable2DManager _drawable2DManager;
};

#endif // !_DrawableManager

//-----------------------------------------------------------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------------------------------------------------------