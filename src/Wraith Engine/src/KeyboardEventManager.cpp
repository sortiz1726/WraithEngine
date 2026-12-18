#include "KeyboardEventManager.h"
#include "SingleKeyEventManager.h"
#include "InputComponentAttorney.h"

//-----------------------------------------------------------------------------------------------------------------------------
// Manager Deletion
//-----------------------------------------------------------------------------------------------------------------------------
KeyboardEventManager::~KeyboardEventManager()
{
	deleteAllSingleKeyEventManagers();
}

// ---> Manager Deletion helper function
void KeyboardEventManager::deleteAllSingleKeyEventManagers()
{
	for (KeyEventPair pair : _singleKeyEventMap)
	{
		SingleKeyEventManager* pSingleKey = pair.second;
		delete pSingleKey;
	}
	_singleKeyEventMap.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------
// Registration/Deregistration functions
//-----------------------------------------------------------------------------------------------------------------------------
void KeyboardEventManager::registerEntityWithKeyAndKeyEvent(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent)
{
	StorageMapReference mapReference = tryToFind(key);
	SingleKeyEventManager* pSingleKey = mapReference->second;
	InputComponentAttorney::FieldAccess::SetKeyboardDeleteReference(pInputComponent, mapReference, key, inputEvent);
	pSingleKey->registerEntity(pInputComponent, inputEvent);
}

void KeyboardEventManager::deregisterEntityWithKeyAndKeyEvent(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent)
{
	StorageMapReference mapReference = InputComponentAttorney::FieldAccess::GetKeyboardDeleteReference(pInputComponent, key, inputEvent);
	SingleKeyEventManager* pSingleKey = mapReference->second;
	pSingleKey->deregisterEntity(pInputComponent, inputEvent);
}

// ---> Registration/Deregistration helper functions
KeyboardEventManager::StorageMapReference KeyboardEventManager::tryToFind(AZUL_KEY key)
{
	StorageMapReference mapReference = _singleKeyEventMap.find(key);
	if (!isIteratorValid(mapReference))
	{
		SingleKeyEventManager* pSingleKey = new SingleKeyEventManager(key);
		mapReference = _singleKeyEventMap.insert(std::make_pair(key, pSingleKey)).first;
	}
	return mapReference;
}

bool KeyboardEventManager::isIteratorValid(const KeyEventMap::iterator& iterator) const
{
	return iterator != _singleKeyEventMap.end();
}

//-----------------------------------------------------------------------------------------------------------------------------
// Proccess Key Event function
//-----------------------------------------------------------------------------------------------------------------------------
void KeyboardEventManager::processKeyEvents()
{
	for (KeyEventPair pair : _singleKeyEventMap)
	{
		SingleKeyEventManager* pSingleKey = pair.second;
		pSingleKey->processEntities();
	}
}
