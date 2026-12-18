#include "Draw2DManager.h"
#include "DrawComponent.h"
#include "DrawComponentAttorney.h"

Draw2DManager::~Draw2DManager()
{
	_registeredEntities.clear();
}

void Draw2DManager::registerEntity(DrawComponent* pDrawComponent)
{
	assert(pDrawComponent != nullptr);
	StorageListReference deleteReference = _registeredEntities.insert(_registeredEntities.end(), pDrawComponent);
	DrawComponentAttorney::FieldAccess::SetDeleteReference2D(pDrawComponent, deleteReference);
}

void Draw2DManager::deregisterEntity(DrawComponent* pDrawComponent)
{
	assert(pDrawComponent != nullptr);
	_registeredEntities.erase(DrawComponentAttorney::FieldAccess::GetDeleteReference2D(pDrawComponent));
}

void Draw2DManager::processEntities()
{
	for (DrawComponent* pDrawComponent : _registeredEntities)
	{
		DrawComponentAttorney::DrawAccess::Draw2D(pDrawComponent);
	}
}
