#ifndef _SceneAttorney
#define _SceneAttorney

#include "Scene.h"
#include "SceneManager.h"
#include "InputTypes.h"

class SceneRegistrationCommand;
class CollisionManager;
class TerrainManager;

class SceneAttorney
{
private:
	SceneAttorney() = delete;
	SceneAttorney(const SceneAttorney&) = delete;
	SceneAttorney& operator=(const SceneAttorney&) = delete;
	SceneAttorney(SceneAttorney&&) = delete;
	SceneAttorney& operator=(SceneAttorney&&) = delete;
	~SceneAttorney() = delete;

public:
	class InitializeAccess
	{
		friend class SceneManager;

		static void Initialize(Scene* pScene) { pScene->initialize(); }
	};

	class GameLoopAccess
	{
		friend class SceneManager;

		static void Update(Scene* pScene) { pScene->update(); }
		static void Draw(Scene* pScene) { pScene->draw(); }
	};

	class RegistrationAccess
	{
		friend class UpdateComponent;
		friend class DrawComponent;
		friend class AlarmComponent;
		// TODO: Update to use ONLY InputComponent
		friend class Inputable;
		friend class InputComponent;
		friend class Collidable;
		friend class GameObject;

		static void SubmitCommand(Scene* pScene, SceneRegistrationCommand* pCommand) { pScene->submitCommand(pCommand); }

		static void RegisterEntity(Scene* pScene, UpdateComponent* pUpdatable) { pScene->registerEntity(pUpdatable); }
		static void RegisterEntity(Scene* pScene, DrawComponent* pDrawComponent) { pScene->registerEntity(pDrawComponent); }
		static void Register2DEntity(Scene* pScene, DrawComponent* pDrawComponent) { pScene->register2DEntity(pDrawComponent); }
		static void RegisterEntity(Scene* pScene, AlarmComponent* pAlarmComponent, float timeDelay) { pScene->registerEntity(pAlarmComponent, timeDelay); }
		// TODO: Update to use ONLY InputComponent
		static void RegisterEntity(Scene* pScene, Inputable* pInputable, AZUL_KEY key, InputEvent eventType) { pScene->registerEntity(pInputable, key, eventType); }
		static void RegisterEntity(Scene* pScene, InputComponent* pInputComponent, AZUL_KEY key, InputEvent eventType) { pScene->registerEntity(pInputComponent, key, eventType); }

		static void DeregisterEntity(Scene* pScene, UpdateComponent* pUpdatable) { pScene->deregisterEntity(pUpdatable); }
		static void DeregisterEntity(Scene* pScene, DrawComponent* pDrawComponent) { pScene->deregisterEntity(pDrawComponent); }
		static void Deregister2DEntity(Scene* pScene, DrawComponent* pDrawComponent) { pScene->deregister2DEntity(pDrawComponent); }
		static void DeregisterEntity(Scene* pScene, AlarmComponent* pAlarmComponent) { pScene->deregisterEntity(pAlarmComponent); }
		// TODO: Update to use ONLY InputComponent
		static void DeregisterEntity(Scene* pScene, Inputable* pInputable, AZUL_KEY key, InputEvent eventType) { pScene->deregisterEntity(pInputable, key, eventType); }
		static void DeregisterEntity(Scene* pScene, InputComponent* pInputComponent, AZUL_KEY key, InputEvent eventType) { pScene->deregisterEntity(pInputComponent, key, eventType); }

		static CollisionManager& GetCollisionManager(Scene* pScene) { return pScene->getCollisionManager(); }
		static CollisionManager& GetCollisionManager() { return SceneManager::GetCurrentScene()->getCollisionManager(); }
	};

	class EndAccess
	{
		friend class SceneManager;

		static void DeregisterTerrain(Scene* pScene) { pScene->_terrainManager.deregisterTerrain(); }
		static void ExecuteCommands(Scene* pScene) { pScene->executeCommands(); };
		static void SceneEnd(Scene* pScene) { pScene->sceneEnd(); }
	};
};
#endif // !_SceneAttorney

//-----------------------------------------------------------------------------------------------------------------------------
// SceneAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------