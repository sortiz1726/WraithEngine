#include "KeyRegistrationCommand.h"
#include "InputableAttorney.h"

// TODO: Update to use ONLY InputComponent
KeyRegistrationCommand::KeyRegistrationCommand(Inputable* pInputable, AZUL_KEY key, InputEvent eventType)
	: _pInputable(pInputable),
	_key(key),
	_inputEvent(eventType)
{
	assert(pInputable != nullptr);
}

KeyRegistrationCommand::KeyRegistrationCommand(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent)
	: _pInputComponent(pInputComponent),
	_key(key),
	_inputEvent(inputEvent)
{
	assert(_pInputComponent != nullptr);
}

void KeyRegistrationCommand::execute()
{
	// TODO: Update to use ONLY InputComponent
	InputableAttorney::RegistrationAccess::RegisterKey(_pInputable, _key, _inputEvent);
	//InputableAttorney::RegistrationAccess::RegisterKey(_pInputComponent, _key, _eventType);
}
