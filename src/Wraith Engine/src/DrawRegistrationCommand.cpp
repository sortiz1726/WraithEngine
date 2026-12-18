#include "DrawRegistrationCommand.h"
#include "DrawComponentAttorney.h"

DrawRegistrationCommand::DrawRegistrationCommand(DrawComponent* pDrawComponent)
	: _pDrawComponent(pDrawComponent)
{
	assert(pDrawComponent != nullptr);
}

void DrawRegistrationCommand::execute()
{
	DrawComponentAttorney::RegistrationAccess::RegisterToScene(_pDrawComponent);
}
