#include "UpdateDeregistrationCommand.h"
#include "UpdateComponentAttorney.h"

UpdateDeregistrationCommand::UpdateDeregistrationCommand(UpdateComponent* pUpdateComponent)
	: _pUpdateComponent(pUpdateComponent)
{
	assert(_pUpdateComponent != nullptr);
}

void UpdateDeregistrationCommand::execute()
{
	UpdateComponentAttorney::RegistrationAccess::DeregisterFromScene(_pUpdateComponent);
}
