#include "SingleKeyEventManager.h"
#include "InputableAttorney.h"

SingleKeyEventManager::SingleKeyEventManager(AZUL_KEY key)
	: _key(key),
	_previousKeyState(getKeyState())
{}

SingleKeyEventManager::~SingleKeyEventManager()
{
	_registeredKeyPressEntites.clear();
	_registeredKeyReleaseEntites.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------
// Registration/Deregistration functions
//-----------------------------------------------------------------------------------------------------------------------------
// TODO: Update to use ONLY InputComponent
void SingleKeyEventManager::registerEntity(Inputable* pInputable, InputEvent eventType)
{
	StorageListReference deleteReference;
	switch (eventType)
	{
	case InputEvent::KEY_PRESS:
		deleteReference = _registeredKeyPressEntites.insert(_registeredKeyPressEntites.end(), pInputable);
		break;
	case InputEvent::KEY_RELEASE:
		deleteReference = _registeredKeyReleaseEntites.insert(_registeredKeyReleaseEntites.end(), pInputable);
		break;
	}
	InputableAttorney::FieldAccess::SetSingleKeyDeleteRerefence(pInputable, deleteReference, _key, eventType);
}

void SingleKeyEventManager::deregisterEntity(Inputable* pInputable, InputEvent eventType)
{
	StorageListReference deleteRefereence = InputableAttorney::FieldAccess::GetSingleKeyDeleteRerefence(pInputable, _key, eventType);
	switch (eventType)
	{
	case InputEvent::KEY_PRESS:
		_registeredKeyPressEntites.erase(deleteRefereence);
		break;
	case InputEvent::KEY_RELEASE:
		_registeredKeyReleaseEntites.erase(deleteRefereence);
		break;
	}
}

void SingleKeyEventManager::registerEntity(InputComponent* pInputComponent, InputEvent inputEvent)
{
	StorageListReference deleteReference;
	switch (inputEvent)
	{
	case InputEvent::KEY_PRESS:
		//deleteReference = _registeredKeyPressEntites.insert(_registeredKeyPressEntites.end(), pInputComponent);
		break;
	case InputEvent::KEY_RELEASE:
		//deleteReference = _registeredKeyReleaseEntites.insert(_registeredKeyReleaseEntites.end(), pInputComponent);
		break;
	}
	InputableAttorney::FieldAccess::SetSingleKeyDeleteRerefence(pInputComponent, deleteReference, _key, inputEvent);
}

void SingleKeyEventManager::deregisterEntity(InputComponent* pInputComponent, InputEvent inputEvent)
{
	StorageListReference deleteRefereence = InputableAttorney::FieldAccess::GetSingleKeyDeleteRerefence(pInputComponent, _key, inputEvent);
	switch (inputEvent)
	{
	case InputEvent::KEY_PRESS:
		_registeredKeyPressEntites.erase(deleteRefereence);
		break;
	case InputEvent::KEY_RELEASE:
		_registeredKeyReleaseEntites.erase(deleteRefereence);
		break;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------
// Process Entities function
//-----------------------------------------------------------------------------------------------------------------------------
void SingleKeyEventManager::processEntities()
{
	KeyState _currentKeyState = getKeyState();
	if (isKeyPressed(_currentKeyState))
	{
		processKeyPressedEntities();
	}
	else if (isKeyReleased(_currentKeyState))
	{
		processKeyReleasedEntities();
	}
	_previousKeyState = _currentKeyState;
}

// ---> Process Entities helper functions
SingleKeyEventManager::KeyState SingleKeyEventManager::getKeyState() const
{
	return Keyboard::GetKeyState(_key) ? KeyState::KEY_DOWN : KeyState::KEY_UP;
}

bool SingleKeyEventManager::isKeyPressed(KeyState currentKeyState) const
{
	return (currentKeyState == KeyState::KEY_DOWN) && (_previousKeyState == KeyState::KEY_UP);
}

void SingleKeyEventManager::processKeyPressedEntities()
{
	// TODO: Update to use ONLY InputComponent
	for (Inputable* pInputable : _registeredKeyPressEntites)
	//for (InputComponent* InputComponent : _registeredKeyPressEntites)
	{
		InputableAttorney::InputAccess::KeyPressed(pInputable, _key);
	}
}

bool SingleKeyEventManager::isKeyReleased(KeyState currentKeyState) const
{
	return (currentKeyState == KeyState::KEY_UP) && (_previousKeyState == KeyState::KEY_DOWN);
}

void SingleKeyEventManager::processKeyReleasedEntities()
{
	// TODO: Update to use ONLY InputComponent
	for (Inputable* pInputable : _registeredKeyReleaseEntites)
	//for (InputComponent* pInputComponent : _registeredKeyReleaseEntites)
	{
		InputableAttorney::InputAccess::KeyReleased(pInputable, _key);
	}
}