#include "KeyRegistrationCommand.h"
#include "InputComponentAttorney.h"

KeyRegistrationCommand::KeyRegistrationCommand(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent)
	: _pInputComponent(pInputComponent),
	_key(key),
	_inputEvent(inputEvent)
{
	assert(_pInputComponent != nullptr);
}

void KeyRegistrationCommand::execute()
{
	InputComponentAttorney::RegistrationAccess::RegisterKey(_pInputComponent, _key, _inputEvent);
}
