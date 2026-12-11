#include "Drawable2DManager.h"
#include "DrawComponent.h"
#include "DrawableAttorney.h"

Drawable2DManager::~Drawable2DManager()
{
	_registeredEntities.clear();
}

void Drawable2DManager::registerEntity(DrawComponent* pDrawComponent)
{
	assert(pDrawComponent != nullptr);
	StorageListReference deleteReference = _registeredEntities.insert(_registeredEntities.end(), pDrawComponent);
	DrawableAttorney::FieldAccess::SetDeleteReference2D(pDrawComponent, deleteReference);
}

void Drawable2DManager::deregisterEntity(DrawComponent* pDrawComponent)
{
	assert(pDrawComponent != nullptr);
	_registeredEntities.erase(DrawableAttorney::FieldAccess::GetDeleteReference2D(pDrawComponent));
}

void Drawable2DManager::processEntities()
{
	for (DrawComponent* pDrawComponent : _registeredEntities)
	{
		DrawableAttorney::DrawAccess::Draw2D(pDrawComponent);
	}
}
