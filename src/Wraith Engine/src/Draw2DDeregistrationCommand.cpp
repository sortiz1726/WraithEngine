#include "Draw2DDeregistrationCommand.h"
#include "DrawableAttorney.h"

Draw2DDeregistrationCommand::Draw2DDeregistrationCommand(DrawComponent* pDrawComponent)
	: _pDrawComponent(pDrawComponent)
{
	assert(_pDrawComponent != nullptr);
}

void Draw2DDeregistrationCommand::execute()
{
	DrawableAttorney::RegistrationAccess::Deregister2DFromScene(_pDrawComponent);
}
