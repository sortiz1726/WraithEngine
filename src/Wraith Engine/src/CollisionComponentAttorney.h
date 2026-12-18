#ifndef WRAITH_COLLISION_COMPONENT_ATTORNEY_H
#define WRAITH_COLLISION_COMPONENT_ATTORNEY_H

#include "CollisionComponent.h"

/**********************************************************************************************//**
 * <summary> A CollisionComponent attorney used to grant access to private functions
 * 			 of CollisionComponent to some other classes.</summary>
 *
 * <remarks> NEVER called by the user.  </remarks>
 **************************************************************************************************/
class CollisionComponentAttorney
{
private:
	CollisionComponentAttorney() = delete;
	CollisionComponentAttorney(const CollisionComponentAttorney& collisionComponentAttorney) = delete;
	CollisionComponentAttorney& operator=(const CollisionComponentAttorney& collisionComponentAttorney) = delete;
	CollisionComponentAttorney(CollisionComponentAttorney&& collisionComponentAttorney) = delete;
	CollisionComponentAttorney& operator=(CollisionComponentAttorney&& collisionComponentAttorney) = delete;
	~CollisionComponentAttorney() = delete;

public:	
	/**********************************************************************************************//**
	* <summary> Provides registration access to CollisionComponent.</summary>
	*
	* <remarks> </remarks>
	**************************************************************************************************/
	class RegistrationAccess
	{
		friend class CollisionRegisterCommand;
		friend class CollisionDeregisterCommand;

		static void RegisterToScene(CollisionComponent* pCollisionComponent) { pCollisionComponent->registerToScene(); }
		static void DeregisterFromScene(CollisionComponent* pCollisionComponent) { pCollisionComponent->deregisterFromScene(); }
	};
};

#endif // !WRAITH_COLLISION_COMPONENT_ATTORNEY_H

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionComponentAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------