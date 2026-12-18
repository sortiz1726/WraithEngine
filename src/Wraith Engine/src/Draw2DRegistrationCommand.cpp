#include "Draw2DRegistrationCommand.h"
#include "DrawComponentAttorney.h"

Draw2DRegistrationCommand::Draw2DRegistrationCommand(DrawComponent* pDrawComponent)
	: _pDrawComponent(pDrawComponent)
{
	assert(pDrawComponent != nullptr);
}

void Draw2DRegistrationCommand::execute()
{
	DrawComponentAttorney::RegistrationAccess::Register2DToScene(_pDrawComponent);
}
