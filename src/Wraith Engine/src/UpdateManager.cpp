#include "UpdateManager.h"
#include "UpdateComponent.h"
#include "UpdateComponentAttorney.h"

UpdateManager::~UpdateManager()
{
	_registeredEntities.clear();
}

void UpdateManager::registerEntity(UpdateComponent* pUpdateComponent)
{
	assert(pUpdateComponent != nullptr);
	StorageListReference deleteReference = _registeredEntities.insert(_registeredEntities.end(), pUpdateComponent);
	UpdateComponentAttorney::FieldAccess::SetDeleteReference(pUpdateComponent, deleteReference);
}

void UpdateManager::deregisterEntity(UpdateComponent* pUpdateComponent)
{
	assert(pUpdateComponent != nullptr);
	StorageListReference deleteReference = UpdateComponentAttorney::FieldAccess::GetDeleteReference(pUpdateComponent);
	_registeredEntities.erase(deleteReference);
}

void UpdateManager::processEntities()
{
	for (UpdateComponent* pUpdateComponent : _registeredEntities)
	{
		UpdateComponentAttorney::UpdateAccess::Update(pUpdateComponent);
	}
}