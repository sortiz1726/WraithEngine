#include "KeyDeregistrationCommand.h"
#include "InputableAttorney.h"

KeyDeregistrationCommand::KeyDeregistrationCommand(Inputable* pInputable, AZUL_KEY key, InputEvent eventType)
	: _pInputable(pInputable),
	_key(key),
	_inputEvent(eventType)
{
	assert(_pInputable != nullptr);
}

KeyDeregistrationCommand::KeyDeregistrationCommand(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent)
	: _pInputComponent(pInputComponent),
	_key(key),
	_inputEvent(inputEvent)
{
	assert(_pInputComponent != nullptr);
}

void KeyDeregistrationCommand::execute()
{
	InputableAttorney::RegistrationAccess::DeregisterKey(_pInputable, _key, _inputEvent);
}
