#ifndef _KeyDeregistrationCommand
#define _KeyDeregistrationCommand

#include "AzulCore.h"
#include "SceneRegistrationCommand.h"
#include "InputTypes.h"

// TODO: Update to use ONLY InputComponent
class Inputable;
class InputComponent;

class KeyDeregistrationCommand : public SceneRegistrationCommand
{
public:
	// Big Six
	KeyDeregistrationCommand() = delete;
	KeyDeregistrationCommand(const KeyDeregistrationCommand&) = default;
	KeyDeregistrationCommand& operator=(const KeyDeregistrationCommand&) = default;
	KeyDeregistrationCommand(KeyDeregistrationCommand&&) = default;
	KeyDeregistrationCommand& operator=(KeyDeregistrationCommand&&) = default;
	~KeyDeregistrationCommand() = default;

	// TODO: Update to use ONLY InputComponent
	KeyDeregistrationCommand(Inputable*, AZUL_KEY, InputEvent);
	KeyDeregistrationCommand(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent);

	// Inherited via SceneRegistrationCommand
	virtual void execute() override;

private:
	Inputable* _pInputable;
	InputComponent* _pInputComponent;
	AZUL_KEY _key;
	InputEvent _inputEvent;
};
#endif // !_KeyDeregistrationCommand

//-----------------------------------------------------------------------------------------------------------------------------
// KeyDeregistrationCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------