#ifndef _Drawable2DManager
#define _Drawable2DManager

#include <list>

class DrawComponent;

class Drawable2DManager
{
private:
	typedef std::list<DrawComponent*> StorageList;
public:
	typedef StorageList::iterator StorageListReference;

public:
	Drawable2DManager() = default;
	Drawable2DManager(const Drawable2DManager&) = delete;
	Drawable2DManager& operator=(const Drawable2DManager&) = delete;
	Drawable2DManager(Drawable2DManager&&) = delete;
	Drawable2DManager& operator=(Drawable2DManager&&) = delete;
	~Drawable2DManager();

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

#endif // !_Drawable2DManager