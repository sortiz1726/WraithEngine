#include "DrawManager.h"
#include "DrawComponent.h"
#include "DrawComponentAttorney.h"

DrawManager::~DrawManager()
{
	_registeredEntities.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------
//  Registration/Deregistration
//-----------------------------------------------------------------------------------------------------------------------------
void DrawManager::registerEntity(DrawComponent* pDrawComponent)
{
	assert(pDrawComponent != nullptr);
	StorageListReference deleteReference = _registeredEntities.insert(_registeredEntities.end(), pDrawComponent);
	DrawComponentAttorney::FieldAccess::SetDeleteReference(pDrawComponent, deleteReference);
}

void DrawManager::deregisterEntity(DrawComponent* pDrawComponent)
{
	assert(pDrawComponent != nullptr);
	_registeredEntities.erase(DrawComponentAttorney::FieldAccess::GetDeleteReference(pDrawComponent));
}

void DrawManager::register2DEntity(DrawComponent* pDrawComponent)
{
	_drawable2DManager.registerEntity(pDrawComponent);
}

void DrawManager::deregister2DEntity(DrawComponent* pDrawComponent)
{
	_drawable2DManager.deregisterEntity(pDrawComponent);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Processing Entities
//-----------------------------------------------------------------------------------------------------------------------------
void DrawManager::processEntities()
{
	for (DrawComponent* pDrawComponent : _registeredEntities)
	{
		DrawComponentAttorney::DrawAccess::Draw(pDrawComponent);
	}

	_drawable2DManager.processEntities();
}
