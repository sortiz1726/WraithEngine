#ifndef _Draw2DDeregistrationCommand
#define _Draw2DDeregistrationCommand

#include "SceneRegistrationCommand.h"

class DrawComponent;

class Draw2DDeregistrationCommand : public SceneRegistrationCommand
{
public:
	// Big Six
	Draw2DDeregistrationCommand() = delete;
	Draw2DDeregistrationCommand(const Draw2DDeregistrationCommand&) = default;
	Draw2DDeregistrationCommand& operator=(const Draw2DDeregistrationCommand&) = default;
	Draw2DDeregistrationCommand(Draw2DDeregistrationCommand&&) = default;
	Draw2DDeregistrationCommand& operator=(Draw2DDeregistrationCommand&&) = default;
	~Draw2DDeregistrationCommand() = default;

	Draw2DDeregistrationCommand(DrawComponent*);

	// Inherited via SceneRegistrationCommand
	virtual void execute() override;

private:
	DrawComponent* _pDrawComponent;
};
#endif // !_Draw2DDeregistrationCommand

//-----------------------------------------------------------------------------------------------------------------------------
// Draw2DDeregistrationCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------