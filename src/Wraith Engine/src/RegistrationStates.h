#ifndef WRAITH_REGISTRATION_STATE_H
#define WRAITH_REGISTRATION_STATE_H

/**********************************************************************************************//**
 * <summary> Values that represent registration states.</summary>
 *	\ingroup GAMEOBJECT_INTERNALS
 *	
 * <remarks> Internally used ONLY by GameObject, UpdateComponent, DrawComponent, 
 * 			 AlarmComponent, InputComponent, and CollisionComponent. </remarks>
 **************************************************************************************************/
enum class RegistrationState
{
	CURRENTLY_DEREGISTERED,
	PENDING_REGISTRATION,
	CURRENTLY_REGISTERED,
	PENDING_DEREGISTRATION
};

#endif // !WRAITH_REGISTRATION_STATE_H