#ifndef WRAITH_INPUT_COMPONENT_ATTORNEY_H
#define WRAITH_INPUT_COMPONENT_ATTORNEY_H

#include "InputComponent.h"

class InputComponentAttorney
{
public:
	InputComponentAttorney() = delete;
	InputComponentAttorney(const InputComponentAttorney& inputComponentAttorney) = delete;
	InputComponentAttorney& operator=(const InputComponentAttorney& inputComponentAttorney) = delete;
	InputComponentAttorney(InputComponentAttorney&& inputComponentAttorney) = delete;
	InputComponentAttorney& operator=(InputComponentAttorney&& inputComponentAttorney) = delete;
	~InputComponentAttorney() = delete;

public:
	class InputAccess
	{
		friend class SingleKeyEventManager;

		static void KeyPressed(InputComponent* pInputComponent, AZUL_KEY key) { pInputComponent->keyPressed(key); }
		static void KeyReleased(InputComponent* pInputComponent, AZUL_KEY key) { pInputComponent->keyReleased(key); }
	};

	class RegistrationAccess
	{
		friend class KeyRegistrationCommand;
		friend class KeyDeregistrationCommand;

		static void RegisterKey(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent) { pInputComponent->registerKey(key, inputEvent); }
		static void DeregisterKey(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent) { pInputComponent->deregisterKey(key, inputEvent); }
	};

	class FieldAccess
	{
		friend class KeyboardEventManager;
		friend class SingleKeyEventManager;

		static void SetKeyboardDeleteReference(InputComponent* pInputComponent, const KeyboardEventManager::StorageMapReference& keyboardReference, AZUL_KEY key, InputEvent inputEvent)
		{
			pInputComponent->setKeyboardDeleteReference(keyboardReference, key, inputEvent);
		}

		static KeyboardEventManager::StorageMapReference GetKeyboardDeleteReference(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent)
		{
			return pInputComponent->getKeyboardDeleteReference(key, inputEvent);
		}

		static void SetSingleKeyDeleteRerefence(InputComponent* pInputComponent, const SingleKeyEventManager::StorageListReference& singleKeyReference, AZUL_KEY key, InputEvent inputEvent)
		{
			pInputComponent->setSingleKeyDeleteReference(singleKeyReference, key, inputEvent);
		}
		static SingleKeyEventManager::StorageListReference GetSingleKeyDeleteRerefence(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent)
		{
			return pInputComponent->getSingleKeyDeleteReference(key, inputEvent);
		}
	};

};
#endif // !WRAITH_INPUT_COMPONENT_ATTORNEY_H

//-----------------------------------------------------------------------------------------------------------------------------
// InputComponentAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------