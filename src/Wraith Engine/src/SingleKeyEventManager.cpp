#include "SingleKeyEventManager.h"
#include "InputComponentAttorney.h"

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
void SingleKeyEventManager::registerEntity(InputComponent* pInputComponent, InputEvent inputEvent)
{
	StorageListReference deleteReference;
	switch (inputEvent)
	{
	case InputEvent::KEY_PRESS:
		deleteReference = _registeredKeyPressEntites.insert(_registeredKeyPressEntites.end(), pInputComponent);
		break;
	case InputEvent::KEY_RELEASE:
		deleteReference = _registeredKeyReleaseEntites.insert(_registeredKeyReleaseEntites.end(), pInputComponent);
		break;
	}
	InputComponentAttorney::FieldAccess::SetSingleKeyDeleteRerefence(pInputComponent, deleteReference, _key, inputEvent);
}

void SingleKeyEventManager::deregisterEntity(InputComponent* pInputComponent, InputEvent inputEvent)
{
	StorageListReference deleteRefereence = InputComponentAttorney::FieldAccess::GetSingleKeyDeleteRerefence(pInputComponent, _key, inputEvent);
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
	for (InputComponent* pInputComponent : _registeredKeyPressEntites)
	{
		InputComponentAttorney::InputAccess::KeyPressed(pInputComponent, _key);
	}
}

bool SingleKeyEventManager::isKeyReleased(KeyState currentKeyState) const
{
	return (currentKeyState == KeyState::KEY_UP) && (_previousKeyState == KeyState::KEY_DOWN);
}

void SingleKeyEventManager::processKeyReleasedEntities()
{
	for (InputComponent* pInputComponent : _registeredKeyReleaseEntites)
	{
		InputComponentAttorney::InputAccess::KeyReleased(pInputComponent, _key);
	}
}