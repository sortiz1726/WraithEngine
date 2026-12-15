#include "KeyDeregistrationCommand.h"
#include "InputableAttorney.h"

KeyDeregistrationCommand::KeyDeregistrationCommand(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent)
	: _pInputComponent(pInputComponent),
	_key(key),
	_inputEvent(inputEvent)
{
	assert(_pInputComponent != nullptr);
}

void KeyDeregistrationCommand::execute()
{
	InputableAttorney::RegistrationAccess::DeregisterKey(_pInputComponent, _key, _inputEvent);
}
