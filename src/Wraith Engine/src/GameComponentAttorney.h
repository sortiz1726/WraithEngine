#ifndef _GameComponentAttorney
#define _GameComponentAttorney

#include "GameComponent.h"

/**********************************************************************************************//**
 * <summary> A Game Component Attorney giving access to certain GameComponent functions
 * 			 to certain classes.</summary>
 *  \ingroup GAMEOBJECT_INTERNALS
 *
 * <remarks> NEVER called by the user. </remarks>
 **************************************************************************************************/
class GameComponentAttorney
{
private:
	GameComponentAttorney() = delete;
	GameComponentAttorney(const GameComponentAttorney&) = delete;
	GameComponentAttorney& operator=(const GameComponentAttorney&) = delete;
	GameComponentAttorney(GameComponentAttorney&&) = delete;
	GameComponentAttorney& operator=(GameComponentAttorney&&) = delete;
	~GameComponentAttorney() = delete;

public:

	/**********************************************************************************************//**
	 * <summary> Provides property access to GameComponent functions.</summary>
	 *
	 * <remarks> </remarks>
	 **************************************************************************************************/
	class PropertyAccess
	{
		friend class GameObject;
		/**********************************************************************************************//**
		 * <summary> For setting GameObject on GameComponent to its owner. </summary>
		 *
		 * <remarks> ONLY GameObject access. </remarks>
		 *
		 * <param name="pGameComponent"> a game object pointer.</param>
		 **************************************************************************************************/
		static void SetGameObject(GameComponent* pGameComponent, GameObject* pGameObject) { pGameComponent->setGameObject(pGameObject); }
	};
};
#endif // !_GameComponentAttorney

//-----------------------------------------------------------------------------------------------------------------------------
// GameComponentAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------