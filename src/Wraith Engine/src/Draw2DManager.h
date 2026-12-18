#ifndef WRAITH_DRAW_2D_MANAGER_H
#define WRAITH_DRAW_2D_MANAGER_H

#include <list>

class DrawComponent;

class Draw2DManager
{
	typedef std::list<DrawComponent*> StorageList;

public:
	typedef StorageList::iterator StorageListReference;

public:
	Draw2DManager() = default;
	Draw2DManager(const Draw2DManager&) = delete;
	Draw2DManager& operator=(const Draw2DManager&) = delete;
	Draw2DManager(Draw2DManager&&) = delete;
	Draw2DManager& operator=(Draw2DManager&&) = delete;
	~Draw2DManager();

	/**********************************************************************************************//**
	 * <summary> Registers a DrawComponent entity .</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pDrawComponent"> a DrawComponent entity.</param>
	 **************************************************************************************************/
	void registerEntity(DrawComponent* pDrawComponent);

	/**********************************************************************************************//**
	 * <summary> Deregisters a DrawComponent entity.</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pDrawComponent"> a DrawComponent entity.</param>
	 **************************************************************************************************/
	void deregisterEntity(DrawComponent* pDrawComponent);

	/**********************************************************************************************//**
	 * <summary> Process the registered entities.</summary>
	 *
	 * <remarks> Called only by the current Scene in Scene::Update() </remarks>
	 **************************************************************************************************/
	void processEntities();

private:
	StorageList _registeredEntities;
};

#endif // !WRAITH_DRAW_2D_MANAGER_H