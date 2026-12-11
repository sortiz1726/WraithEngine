#ifndef _Draw2DRegistrationCommand
#define _Draw2DRegistrationCommand

#include "SceneRegistrationCommand.h"

class DrawComponent;

class Draw2DRegistrationCommand : public SceneRegistrationCommand
{
public:
	// Big Six
	Draw2DRegistrationCommand() = delete;
	Draw2DRegistrationCommand(const Draw2DRegistrationCommand&) = default;
	Draw2DRegistrationCommand& operator=(const Draw2DRegistrationCommand&) = default;
	Draw2DRegistrationCommand(Draw2DRegistrationCommand&&) = default;
	Draw2DRegistrationCommand& operator=(Draw2DRegistrationCommand&&) = default;
	~Draw2DRegistrationCommand() = default;

	Draw2DRegistrationCommand(DrawComponent*);

	// Inherited via SceneRegistrationCommand
	virtual void execute() override;

private:
	DrawComponent* _pDrawComponent;
};
#endif // !_Draw2DRegistrationCommand

//-----------------------------------------------------------------------------------------------------------------------------
// Draw2DRegistrationCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------