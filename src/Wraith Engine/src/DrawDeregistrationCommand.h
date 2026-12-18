#ifndef _DrawDeregistrationCommand
#define _DrawDeregistrationCommand

#include "SceneRegistrationCommand.h"

class DrawComponent;

class DrawDeregistrationCommand : public SceneRegistrationCommand
{
public:
	// Big Six
	DrawDeregistrationCommand() = delete;
	DrawDeregistrationCommand(const DrawDeregistrationCommand&) = default;
	DrawDeregistrationCommand& operator=(const DrawDeregistrationCommand&) = default;
	DrawDeregistrationCommand(DrawDeregistrationCommand&&) = default;
	DrawDeregistrationCommand& operator=(DrawDeregistrationCommand&&) = default;
	~DrawDeregistrationCommand() = default;

	DrawDeregistrationCommand(DrawComponent*);

	// Inherited via SceneRegistrationCommand
	virtual void execute() override;

private:
	DrawComponent* _pDrawComponent;
};
#endif // !_DrawDeregistrationCommand

//-----------------------------------------------------------------------------------------------------------------------------
// DrawDeregistrationCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------