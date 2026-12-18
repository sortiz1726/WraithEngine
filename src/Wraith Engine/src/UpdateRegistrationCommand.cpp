#include "UpdateRegistrationCommand.h"
#include "UpdateComponentAttorney.h"

UpdateRegistrationCommand::UpdateRegistrationCommand(UpdateComponent* pUpdateComponent)
	: _pUpdateComponent(pUpdateComponent)
{
	assert(_pUpdateComponent != nullptr);
}

void UpdateRegistrationCommand::execute()
{
	UpdateComponentAttorney::RegistrationAccess::RegisterToScene(_pUpdateComponent);
}
