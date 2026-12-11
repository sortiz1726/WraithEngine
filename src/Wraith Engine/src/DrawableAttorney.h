#ifndef _DrawableAttorney
#define _DrawableAttorney

#include "DrawComponent.h"

class DrawableAttorney
{
private:
	DrawableAttorney() = delete;
	DrawableAttorney(const DrawableAttorney&) = delete;
	DrawableAttorney& operator=(const DrawableAttorney&) = delete;
	DrawableAttorney(DrawableAttorney&&) = delete;
	DrawableAttorney& operator=(DrawableAttorney&&) = delete;
	~DrawableAttorney() = delete;

public:
	class DrawAccess
	{
		friend class DrawableManager;
		friend class Drawable2DManager;

		static void Draw(DrawComponent* pDrawComponent) { pDrawComponent->draw(); }
		static void Draw2D(DrawComponent* pDrawComponent) { pDrawComponent->draw2D(); };
	};

	class RegistrationAccess
	{
		friend class DrawRegistrationCommand;
		friend class DrawDeregistrationCommand;
		friend class Draw2DRegistrationCommand;
		friend class Draw2DDeregistrationCommand;

		static void RegisterToScene(DrawComponent* pDrawComponent) { pDrawComponent->registerToScene(); }
		static void DeregisterFromScene(DrawComponent* pDrawComponent) { pDrawComponent->deregisterFromScene(); }
		static void Register2DToScene(DrawComponent* pDrawComponent) { pDrawComponent->register2DToScene(); }
		static void Deregister2DFromScene(DrawComponent* pDrawComponent) { pDrawComponent->deregister2DFromScene(); }
	};

	class FieldAccess
	{
		friend class DrawableManager;
		friend class Drawable2DManager;

		static void SetDeleteReference(DrawComponent* pDrawComponent, const DrawableManager::StorageListReference& deleteReference)
		{
			pDrawComponent->setDeleteReference(deleteReference);
		}

		static DrawableManager::StorageListReference GetDeleteReference(DrawComponent* pDrawComponent)
		{
			return pDrawComponent->getDeleteReference();
		}

		static void SetDeleteReference2D(DrawComponent* pDrawComponent, const Drawable2DManager::StorageListReference& deleteReference2D)
		{
			pDrawComponent->setDeleteReference2D(deleteReference2D);
		}

		static Drawable2DManager::StorageListReference GetDeleteReference2D(DrawComponent* pDrawComponent)
		{
			return pDrawComponent->getDeleteReference2D();
		}
	};

};
#endif // !_DrawableAttorney

//-----------------------------------------------------------------------------------------------------------------------------
// DrawableAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------