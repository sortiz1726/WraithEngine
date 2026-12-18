#ifndef WRAITH_UPDATE_COMPONENT_ATTORNEY_H
#define WRAITH_UPDATE_COMPONENT_ATTORNEY_H

#include "UpdateComponent.h"

/**********************************************************************************************//**
 * <summary> A UpdateComponentAttorney giving access to certain UpdateComponent functions
 * 			 to certain classes.</summary>
 *  \ingroup UPDATE_INTERNALS
 *
 * <remarks> NEVER called by the user. </remarks>
 **************************************************************************************************/
class UpdateComponentAttorney
{
private:
	UpdateComponentAttorney() = delete;
	UpdateComponentAttorney(const UpdateComponentAttorney& updateComponentAttorney) = delete;
	UpdateComponentAttorney& operator=(const UpdateComponentAttorney& updateComponentAttorney) = delete;
	UpdateComponentAttorney(UpdateComponentAttorney&& updateComponentAttorney) = delete;
	UpdateComponentAttorney& operator=(UpdateComponentAttorney&& updateComponentAttorney) = delete;
	~UpdateComponentAttorney() = delete;

public:

	/**********************************************************************************************//**
	 * <summary> Provides update access to UpdateComponent functions.</summary>
	 *
	 * <remarks> </remarks>
	 **************************************************************************************************/
	class UpdateAccess
	{
		friend class UpdateManager;

		/**********************************************************************************************//**
		 * <summary> update access of UpdateComponent::update() callback. </summary>
		 *
		 * <remarks> ONLY UpdateManager have access. </remarks>
		 *
		 * <param name="pUpdateComponent"> an UpdateComponent pointer.</param>
		 **************************************************************************************************/
		static void Update(UpdateComponent* pUpdateComponent) { pUpdateComponent->update(); }
	};

	/**********************************************************************************************//**
	* <summary> Provides registration access to UpdateComponent functions.</summary>
	*
	* <remarks> </remarks>
	**************************************************************************************************/
	class RegistrationAccess
	{
		friend class UpdateRegistrationCommand;
		friend class UpdateDeregistrationCommand;

		/**********************************************************************************************//**
		* <summary> Registration access for connecting to the scene. </summary>
		*
		* <remarks> ONLY UpdateRegistrationCommand and UpdateDeregistrationCommand have access. </remarks>
		*
		* <param name="pUpdateComponent"> an UpdateComponent pointer.</param>
		**************************************************************************************************/
		static void RegisterToScene(UpdateComponent* pUpdateComponent) { pUpdateComponent->registerToScene(); }

		/**********************************************************************************************//**
		* <summary> Registration access for connecting to the scene. </summary>
		*
		* <remarks> ONLY UpdateRegistrationCommand and UpdateDeregistrationCommand have access. </remarks>
		*
		* <param name="pUpdateComponent"> an UpdateComponent pointer.</param>
		**************************************************************************************************/
		static void DeregisterFromScene(UpdateComponent* pUpdateComponent) { pUpdateComponent->deregisterFromScene(); }
	};


	/**********************************************************************************************//**
	* <summary> Provides field access to UpdateComponent.</summary>
	*
	* <remarks> </remarks>
	**************************************************************************************************/
	class FieldAccess
	{
		friend class UpdateManager;

		/**********************************************************************************************//**
		 * <summary> Sets delete reference.</summary>
		 *
		 * <remarks> ONLY UpdateManager have access. </remarks>
		 *
		 * <param name="pUpdateComponent"> an UpdateComponent pointer.</param>
		 * <param name="deleteReference"> The delete reference.</param>
		 **************************************************************************************************/
		static void SetDeleteReference(UpdateComponent* pUpdateComponent, const UpdateManager::StorageListReference& deleteReference)
		{
			pUpdateComponent->setDeleteReference(deleteReference);
		}

		/**********************************************************************************************//**
		 * <summary> Gets delete reference.</summary>
		 *
		 * <remarks> ONLY UpdateManager have access.</remarks>
		 *
		 * <param name="pUpdateComponent"> an UpdateComponent pointer. </param>
		 *
		 * <returns> The delete reference.</returns>
		 **************************************************************************************************/
		static UpdateManager::StorageListReference GetDeleteReference(UpdateComponent* pUpdateComponent)
		{
			return pUpdateComponent->getDeleteReference();
		}
	};

};
#endif // !WRAITH_UPDATE_COMPONENT_ATTORNEY_H

//-----------------------------------------------------------------------------------------------------------------------------
// UpdateComponentAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------