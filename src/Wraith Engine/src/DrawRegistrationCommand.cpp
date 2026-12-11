#include "DrawRegistrationCommand.h"
#include "DrawableAttorney.h"

DrawRegistrationCommand::DrawRegistrationCommand(DrawComponent* pDrawComponent)
	: _pDrawComponent(pDrawComponent)
{
	assert(pDrawComponent != nullptr);
}

void DrawRegistrationCommand::execute()
{
	DrawableAttorney::RegistrationAccess::RegisterToScene(_pDrawComponent);
}
