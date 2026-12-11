#include "Draw2DRegistrationCommand.h"
#include "DrawableAttorney.h"

Draw2DRegistrationCommand::Draw2DRegistrationCommand(DrawComponent* pDrawComponent)
	: _pDrawComponent(pDrawComponent)
{
	assert(pDrawComponent != nullptr);
}

void Draw2DRegistrationCommand::execute()
{
	DrawableAttorney::RegistrationAccess::Register2DToScene(_pDrawComponent);
}
