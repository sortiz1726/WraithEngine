#ifndef _InputEvent
#define _InputEvent

/**********************************************************************************************//**
 * <summary> Values that represent event types.</summary>
 *	\ingroup INPUTS
 * <remarks> To be used in InputComponent::submitKeyRegistration(), InputComponent::submitKeyDeregistration(), 
 * 			 InputComponent::registerKey(), and InputComponent::deregisterKey(). </remarks>
 **************************************************************************************************/

enum class InputEvent
{
	KEY_PRESS, 
	KEY_RELEASE
};

#endif // !_InputEvent