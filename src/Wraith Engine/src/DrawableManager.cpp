#include "DrawableManager.h"
#include "DrawComponent.h"
#include "DrawableAttorney.h"

DrawableManager::~DrawableManager()
{
	_registeredEntities.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------
//  Registration/Deregistration
//-----------------------------------------------------------------------------------------------------------------------------
void DrawableManager::registerEntity(DrawComponent* pDrawComponent)
{
	assert(pDrawComponent != nullptr);
	StorageListReference deleteReference = _registeredEntities.insert(_registeredEntities.end(), pDrawComponent);
	DrawableAttorney::FieldAccess::SetDeleteReference(pDrawComponent, deleteReference);
}

void DrawableManager::deregisterEntity(DrawComponent* pDrawComponent)
{
	assert(pDrawComponent != nullptr);
	_registeredEntities.erase(DrawableAttorney::FieldAccess::GetDeleteReference(pDrawComponent));
}

void DrawableManager::register2DEntity(DrawComponent* pDrawComponent)
{
	_drawable2DManager.registerEntity(pDrawComponent);
}

void DrawableManager::deregister2DEntity(DrawComponent* pDrawComponent)
{
	_drawable2DManager.deregisterEntity(pDrawComponent);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Processing Entities
//-----------------------------------------------------------------------------------------------------------------------------
void DrawableManager::processEntities()
{
	for (DrawComponent* pDrawComponent : _registeredEntities)
	{
		DrawableAttorney::DrawAccess::Draw(pDrawComponent);
	}

	_drawable2DManager.processEntities();
}
