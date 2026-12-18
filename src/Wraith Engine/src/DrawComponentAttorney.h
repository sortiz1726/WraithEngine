#ifndef WRAITH_DRAW_COMPONENT_ATTORNEY_H
#define WRAITH_DRAW_COMPONENT_ATTORNEY_H

#include "DrawComponent.h"

class DrawComponentAttorney
{
private:
	DrawComponentAttorney() = delete;
	DrawComponentAttorney(const DrawComponentAttorney& drawComponentAttorney) = delete;
	DrawComponentAttorney& operator=(const DrawComponentAttorney& drawComponentAttorney) = delete;
	DrawComponentAttorney(DrawComponentAttorney&& drawComponentAttorney) = delete;
	DrawComponentAttorney& operator=(DrawComponentAttorney&& drawComponentAttorney) = delete;
	~DrawComponentAttorney() = delete;

public:
	class DrawAccess
	{
		friend class DrawManager;
		friend class Draw2DManager;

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
		friend class DrawManager;
		friend class Draw2DManager;

		static void SetDeleteReference(DrawComponent* pDrawComponent, const DrawManager::StorageListReference& deleteReference)
		{
			pDrawComponent->setDeleteReference(deleteReference);
		}

		static DrawManager::StorageListReference GetDeleteReference(DrawComponent* pDrawComponent)
		{
			return pDrawComponent->getDeleteReference();
		}

		static void SetDeleteReference2D(DrawComponent* pDrawComponent, const Draw2DManager::StorageListReference& deleteReference2D)
		{
			pDrawComponent->setDeleteReference2D(deleteReference2D);
		}

		static Draw2DManager::StorageListReference GetDeleteReference2D(DrawComponent* pDrawComponent)
		{
			return pDrawComponent->getDeleteReference2D();
		}
	};

};
#endif // !WRAITH_DRAW_COMPONENT_ATTORNEY_H

//-----------------------------------------------------------------------------------------------------------------------------
// DrawComponentAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------