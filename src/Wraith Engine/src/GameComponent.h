#ifndef _GameComponent
#define _GameComponent

class GameObject;

/**********************************************************************************************//**
 * <summary> A game component.
 * 			 Base class for all engine/user defined game components that will be owned by the GameObject.
 *			 Will contain modular functionality to be defined by the engine or user.
 *			 Must be created via GameObject::AddNewComponent<T>() and one must never create GameComponent directly
 * 			 Also contains function to register or deregister specific game component related operations
 * 			 to the current scene.
 * 			 </summary>
 *
 * \ingroup GAMEOBJECT_INTERNALS
 *
 * <remarks> </remarks>
 **************************************************************************************************/
class GameComponent
{
	friend class GameComponentAttorney;

public:
	GameComponent() = default;
	GameComponent(const GameComponent&) = default;
	GameComponent& operator=(const GameComponent&) = default;
	GameComponent(GameComponent&&) = default;
	GameComponent& operator=(GameComponent&&) = default;
	virtual ~GameComponent() = 0;

public:
	GameObject* getGameObject() const { return _gameObject; };

private:
	void setGameObject(GameObject* gameObject) { _gameObject = gameObject; };

private:
	GameObject* _gameObject = nullptr;
};

#endif // !_GameComponent
