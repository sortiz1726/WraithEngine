#ifndef _KeyRegistrationCommand
#define _KeyRegistrationCommand

#include "AzulCore.h"
#include "SceneRegistrationCommand.h"
#include "InputTypes.h"

// TODO: Update to use ONLY InputComponent
class Inputable;
class InputComponent;

class KeyRegistrationCommand : public SceneRegistrationCommand
{
public:
	// Big Six
	KeyRegistrationCommand() = delete;
	KeyRegistrationCommand(const KeyRegistrationCommand&) = default;
	KeyRegistrationCommand& operator=(const KeyRegistrationCommand&) = default;
	KeyRegistrationCommand(KeyRegistrationCommand&&) = default;
	KeyRegistrationCommand& operator=(KeyRegistrationCommand&&) = default;
	~KeyRegistrationCommand() = default;

	// TODO: Update to use ONLY InputComponent
	KeyRegistrationCommand(Inputable*, AZUL_KEY, InputEvent);
	KeyRegistrationCommand(InputComponent* pInputComponent, AZUL_KEY key, InputEvent inputEvent);

	// Inherited via SceneRegistrationCommand
	virtual void execute() override;

private:
	Inputable* _pInputable;
	InputComponent* _pInputComponent;
	AZUL_KEY _key;
	InputEvent _inputEvent;
};
#endif // !_KeyRegistrationCommand

//-----------------------------------------------------------------------------------------------------------------------------
// KeyRegistrationCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------