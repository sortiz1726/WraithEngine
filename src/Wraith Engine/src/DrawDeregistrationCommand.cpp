#include "DrawDeregistrationCommand.h"
#include "DrawComponentAttorney.h"

DrawDeregistrationCommand::DrawDeregistrationCommand(DrawComponent* pDrawComponent)
	: _pDrawComponent(pDrawComponent)
{
	assert(_pDrawComponent != nullptr);
}

void DrawDeregistrationCommand::execute()
{
	DrawComponentAttorney::RegistrationAccess::DeregisterFromScene(_pDrawComponent);
}
