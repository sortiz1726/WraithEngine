#ifndef _InputComponent
#define _InputComponent

#include "GameComponent.h"

#include <map>
#include <functional>

#include "AzulCore.h"
#include "InputTypes.h"
#include "KeyboardEventManager.h"
#include "RegistrationStates.h"
#include "SingleKeyEventManager.h"

class KeyRegistrationCommand;
class KeyDeregistrationCommand;

class InputComponent : public GameComponent
{
	friend class InputComponentAttorney;

	using KeyPressedCallback = std::function<void(AZUL_KEY)>;
	using KeyReleasedCallback = std::function<void(AZUL_KEY)>;

private:
	/**********************************************************************************************//**
	 * <summary> A registration data.</summary>
	 *
	 * <remarks> holds information for delete reference, registration/deregistration commands,
	 * 			 and current registration state for each KeyEventPair. </remarks>
	 **************************************************************************************************/
	struct RegistrationData
	{
		KeyboardEventManager::StorageMapReference _keyboardDeleteReference;

		SingleKeyEventManager::StorageListReference _singleKeyDeleteReference;
		KeyRegistrationCommand* _pKeyRegistrationCommand;
		KeyDeregistrationCommand* _pKeyDeregistrationCommand;
		RegistrationState _currentRegistrationState;
	};

	typedef std::pair<AZUL_KEY, InputEvent> KeyEventPair;
	typedef std::map<KeyEventPair, RegistrationData> InputDataMap;

	typedef std::pair<InputDataMap::key_type, InputDataMap::mapped_type> MapPair;

public:
	InputComponent() = default;
	InputComponent(const InputComponent& inputComponent) = default;
	InputComponent& operator=(const InputComponent& inputComponent) = default;
	InputComponent(InputComponent&& inputComponent) = default;
	InputComponent& operator=(InputComponent&& inputComponent) = default;
	virtual ~InputComponent();

	// Registration/Deregistration

	/**********************************************************************************************//**
	 * <summary> Submit key registration to current scene.</summary>
	 * \ingroup INPUTS
	 * <remarks> </remarks>
	 *
	 * <param name="key">	    The key.</param>
	 * <param name="eventType"> Type of the event.</param>
	 **************************************************************************************************/
	void submitKeyRegistration(AZUL_KEY key, InputEvent eventType);

	/**********************************************************************************************//**
	 * <summary> Submit key deregistration to current scene.</summary>
	 * \ingroup INPUTS
	 * <remarks> </remarks>
	 *
	 * <param name="key">	   The key.</param>
	 * <param name="eventType"> The event typ.</param>
	 **************************************************************************************************/
	void submitKeyDeregistration(AZUL_KEY key, InputEvent eventType);

	/**********************************************************************************************//**
	 * <summary> Query if 'key' is register for key with event.</summary>
	 * \ingroup INPUTS
	 * <remarks> </remarks>
	 *
	 * <param name="key">	    The key.</param>
	 * <param name="eventType"> Type of the event.</param>
	 *
	 * <returns> True if register for key with event, false if not.</returns>
	 **************************************************************************************************/
	bool isRegisterForKeyWithEvent(AZUL_KEY key, InputEvent eventType);


	/**********************************************************************************************//**
	 * <summary> Set key pressed callback.</summary>
	 * \ingroup INPUTS
	 * <remarks> Set user's callback function for key pressed presses </remarks>
	 *
	 * <param name="keyPressedCallback"> The key.</param>
	 **************************************************************************************************/
	void setkeyPressedCallback(KeyPressedCallback&& keyPressedCallback) { _keyPressedCallback = std::move(keyPressedCallback); };

	/**********************************************************************************************//**
	 * <summary> Set key released callback.</summary>
	 * \ingroup INPUTS
	 * <remarks> Set user's callback function for key released presses </remarks>
	 *
	 * <param name="keyReleasedCallback"> The key.</param>
	 **************************************************************************************************/
	void setkeyReleasedCallback(KeyReleasedCallback&& keyReleasedCallback) { _keyReleasedCallback = std::move(keyReleasedCallback); };

private:
	/**********************************************************************************************//**
	 * <summary> //Registers a key with a event type to the current scene.</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="key">	    The key.</param>
	 * <param name="eventType"> Type of the event.</param>
	 **************************************************************************************************/
	void registerKey(AZUL_KEY key, InputEvent eventType);

	/**********************************************************************************************//**
	 * <summary> Deregisters a key with a event type from the current scene.</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="key">	    The key.</param>
	 * <param name="eventType"> Type of the event.</param>
	 **************************************************************************************************/
	void deregisterKey(AZUL_KEY key, InputEvent eventType);

	// Setter/Getter Terminate Reference
	void setKeyboardDeleteReference(const KeyboardEventManager::StorageMapReference&, AZUL_KEY, InputEvent);
	KeyboardEventManager::StorageMapReference getKeyboardDeleteReference(AZUL_KEY, InputEvent);

	void setSingleKeyDeleteReference(const SingleKeyEventManager::StorageListReference&, AZUL_KEY, InputEvent);
	SingleKeyEventManager::StorageListReference getSingleKeyDeleteReference(AZUL_KEY, InputEvent);

	// Get Registration Data functions
	RegistrationData getRegistrationData(AZUL_KEY, InputEvent);
	RegistrationData& getRegistrationDataReference(AZUL_KEY, InputEvent);

	//	---> Get Registration Data helper functions
	InputDataMap::iterator tryToFind(AZUL_KEY, InputEvent);
	bool isIteratorValid(const InputDataMap::iterator&) const;
	RegistrationData createRegistrationData(AZUL_KEY, InputEvent);

	/**********************************************************************************************//**
	 * <summary> Key pressed callback.</summary>
	 * \ingroup INPUTS
	 * <remarks> Calls _keyPressedCallback set by the user </remarks>
	 *
	 * <param name="key"> The key.</param>
	 **************************************************************************************************/
	void keyPressed(AZUL_KEY key);

	/**********************************************************************************************//**
	 * <summary> Key released callback.</summary>
	 * \ingroup INPUTS
	 * <remarks> Calls _keyReleasedCallback set by the user </remarks>
	 *
	 * <param name="key"> The key.</param>
	 **************************************************************************************************/
	void keyReleased(AZUL_KEY key);

	void deinitializeRegistrationData();

private:
	InputDataMap _registeredInputKeys;

	KeyPressedCallback _keyPressedCallback;
	KeyReleasedCallback _keyReleasedCallback;

private:
	// For personal debugging
	static const std::string DEBUG_TITLE_MESSAGE;
	static void DebugPrint(const std::string& message);
};

#endif // !_InputComponent
