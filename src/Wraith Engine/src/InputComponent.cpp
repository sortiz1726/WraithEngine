#include "InputComponent.h"

#include "SceneManager.h"
#include "SceneAttorney.h"
#include "KeyRegistrationCommand.h"
#include "KeyDeregistrationCommand.h"

InputComponent::~InputComponent()
{
	InputComponent::DebugPrint("Destructor Called");
	deinitializeRegistrationData();
}

void InputComponent::deinitializeRegistrationData()
{
	for (MapPair pair : _registeredInputKeys)
	{
		RegistrationData& data = pair.second;
		delete data._pKeyRegistrationCommand;
		delete data._pKeyDeregistrationCommand;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------
// Registration/Deregistration functions
//-----------------------------------------------------------------------------------------------------------------------------
void InputComponent::submitKeyRegistration(AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData& data = getRegistrationDataReference(key, inputEvent);

	assert(data._currentRegistrationState == RegistrationState::CURRENTLY_DEREGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), data._pKeyRegistrationCommand);
	data._currentRegistrationState = RegistrationState::PENDING_REGISTRATION;
}

void InputComponent::registerKey(AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData& data = getRegistrationDataReference(key, inputEvent);

	assert(data._currentRegistrationState == RegistrationState::PENDING_REGISTRATION);
	SceneAttorney::RegistrationAccess::RegisterEntity(SceneManager::GetCurrentScene(), this, key, inputEvent);
	data._currentRegistrationState = RegistrationState::CURRENTLY_REGISTERED;
}

void InputComponent::submitKeyDeregistration(AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData& data = getRegistrationDataReference(key, inputEvent);

	assert(data._currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), data._pKeyDeregistrationCommand);
	data._currentRegistrationState = RegistrationState::PENDING_DEREGISTRATION;
}

bool InputComponent::isRegisterForKeyWithEvent(AZUL_KEY key, InputEvent inputEvent)
{
	return getRegistrationData(key, inputEvent)._currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED;
}

void InputComponent::deregisterKey(AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData& data = getRegistrationDataReference(key, inputEvent);

	assert(data._currentRegistrationState == RegistrationState::PENDING_DEREGISTRATION);
	SceneAttorney::RegistrationAccess::DeregisterEntity(SceneManager::GetCurrentScene(), this, key, inputEvent);
	data._currentRegistrationState = RegistrationState::CURRENTLY_DEREGISTERED;
}

//-----------------------------------------------------------------------------------------------------------------------------
// Setter/Getter Terminate Reference
//-----------------------------------------------------------------------------------------------------------------------------
void InputComponent::setKeyboardDeleteReference(const KeyboardEventManager::StorageMapReference& keyboardReference, AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData& data = getRegistrationDataReference(key, inputEvent);
	data._keyboardDeleteReference = keyboardReference;
}

KeyboardEventManager::StorageMapReference InputComponent::getKeyboardDeleteReference(AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData& data = getRegistrationDataReference(key, inputEvent);
	return data._keyboardDeleteReference;
}

void InputComponent::setSingleKeyDeleteReference(const SingleKeyEventManager::StorageListReference& singleKeyReference, AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData& data = getRegistrationDataReference(key, inputEvent);
	data._singleKeyDeleteReference = singleKeyReference;
}

SingleKeyEventManager::StorageListReference InputComponent::getSingleKeyDeleteReference(AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData& data = getRegistrationDataReference(key, inputEvent);
	return data._singleKeyDeleteReference;
}

//-----------------------------------------------------------------------------------------------------------------------------
// Get Registration Data functions
//-----------------------------------------------------------------------------------------------------------------------------
InputComponent::RegistrationData InputComponent::getRegistrationData(AZUL_KEY key, InputEvent inputEvent)
{
	InputDataMap::iterator iterator = tryToFind(key, inputEvent);
	return iterator->second;
}

InputComponent::RegistrationData& InputComponent::getRegistrationDataReference(AZUL_KEY key, InputEvent inputEvent)
{
	InputDataMap::iterator iterator = tryToFind(key, inputEvent);
	RegistrationData& data = iterator->second;
	return data;
}

// ---> Get Registration Data helper functions
InputComponent::InputDataMap::iterator InputComponent::tryToFind(AZUL_KEY key, InputEvent inputEvent)
{
	InputDataMap::iterator iterator = _registeredInputKeys.find(std::make_pair(key, inputEvent));
	if (isIteratorValid(iterator))
	{
		return iterator;
	}
	else
	{
		RegistrationData data = createRegistrationData(key, inputEvent);
		iterator = _registeredInputKeys.insert(std::make_pair(KeyEventPair(key, inputEvent), data)).first;
		return iterator;
	}
}

bool InputComponent::isIteratorValid(const InputDataMap::iterator& iterator) const
{
	return iterator != _registeredInputKeys.end();
}

InputComponent::RegistrationData InputComponent::createRegistrationData(AZUL_KEY key, InputEvent inputEvent)
{
	RegistrationData data;
	data._pKeyRegistrationCommand = new KeyRegistrationCommand(this, key, inputEvent);
	data._pKeyDeregistrationCommand = new KeyDeregistrationCommand(this, key, inputEvent);
	data._currentRegistrationState = RegistrationState::CURRENTLY_DEREGISTERED;
	return data;
}


void InputComponent::keyPressed(AZUL_KEY key)
{
	_keyPressedCallback(key);
}

void InputComponent::keyReleased(AZUL_KEY key)
{
	_keyReleasedCallback(key);
}

//-----------------------------------------------------------------------------------------------------------------------------
// For personal debugging
//-----------------------------------------------------------------------------------------------------------------------------
static const std::string DEBUG_TITLE_MESSAGE = "InputComponent_DEBUG: ";

void InputComponent::DebugPrint(const std::string& message)
{
	(void(message));
#if InputComponent_DEBUG
	if (message.size() == 0)
	{
		Trace::out("\n");
	}
	else
	{
		std::string finalMessage = Inputabel::DEBUG_TITLE_MESSAGE + message + std::string("\n");
		Trace::out("%s", finalMessage.c_str());
	}
#endif // !InputComponent_DEBUG
}