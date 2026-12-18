#include "Draw2DDeregistrationCommand.h"
#include "DrawComponentAttorney.h"

Draw2DDeregistrationCommand::Draw2DDeregistrationCommand(DrawComponent* pDrawComponent)
	: _pDrawComponent(pDrawComponent)
{
	assert(_pDrawComponent != nullptr);
}

void Draw2DDeregistrationCommand::execute()
{
	DrawComponentAttorney::RegistrationAccess::Deregister2DFromScene(_pDrawComponent);
}
