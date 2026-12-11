#include "DrawDeregistrationCommand.h"
#include "DrawableAttorney.h"

DrawDeregistrationCommand::DrawDeregistrationCommand(DrawComponent* pDrawComponent)
	: _pDrawComponent(pDrawComponent)
{
	assert(_pDrawComponent != nullptr);
}

void DrawDeregistrationCommand::execute()
{
	DrawableAttorney::RegistrationAccess::DeregisterFromScene(_pDrawComponent);
}
