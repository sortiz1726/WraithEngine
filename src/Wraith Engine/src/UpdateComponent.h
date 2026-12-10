#ifndef _UpdateComponent
#define _UpdateComponent

#include <functional>

#include "GameComponent.h"
#include "UpdatableManager.h"
#include "RegistrationStates.h"

class UpdateRegistrationCommand;
class UpdateDeregistrationCommand;

/**********************************************************************************************//**
 * <summary> UpdateComponent control update callback and registration/deregistration. </summary>
 *	\ingroup UPDATABLE_INTERNALS
 * <remarks> </remarks>
 **************************************************************************************************/
class UpdateComponent : public GameComponent
{
	friend class UpdatableAttorney;

public:
	using UpdateCallback = std::function<void()>;

public:
	/**********************************************************************************************//**
	 * <summary> Default constructor.</summary>
	 *
	 * <remarks> Initializes its UpdateRegistrationCommand and UpdateDeregistrationCommand.
	 * 			 Also sets its RegistrationState to RegistrationState::CURRENTLY_DEREGISTERED. </remarks>
	 **************************************************************************************************/
	UpdateComponent();
	UpdateComponent(const UpdateComponent&) = default;
	UpdateComponent& operator=(const UpdateComponent&) = default;
	UpdateComponent(UpdateComponent&&) = default;
	UpdateComponent& operator=(UpdateComponent&&) = default;
	virtual ~UpdateComponent();

	void setCallback(UpdateCallback callback) { _callback = std::move(callback); };

	/**********************************************************************************************//**
	 * <summary> Submit update registration to current scene.</summary>
	 * \ingroup UPDATE
	 * <remarks> </remarks>
	 **************************************************************************************************/
	void submitRegistration();

	/**********************************************************************************************//**
	 * <summary> Submit update deregistration to current scene.</summary>
	 * \ingroup UPDATE
	 * <remarks> .</remarks>
	 **************************************************************************************************/
	void submitDeregistration();

	/**********************************************************************************************//**
	 * <summary> Query if this component is registered for update.</summary>
	 * \ingroup UPDATE
	 * <remarks> </remarks>
	 *
	 * <returns> True if registered for update, false if not.</returns>
	 **************************************************************************************************/
	bool isRegisteredForUpdate() const { return _currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED; };

private:
	// Setter/Getters of Terminate Reference
	void setDeleteReference(const UpdatableManager::StorageListReference& deleteReference) { _deleteReference = deleteReference; };
	UpdatableManager::StorageListReference getDeleteReference() const { return _deleteReference; };

	/**********************************************************************************************//**
	 * <summary> Registers to the current scene.</summary>
	 * \ingroup UPDATABLE_INTERNALS
	 * <remarks> DELAYED called with a command. NOT called by the user. </remarks>
	 **************************************************************************************************/
	void registerToScene();

	/**********************************************************************************************//**
	 * <summary> Deregisters from the current scene.</summary>
	 * \ingroup UPDATABLE_INTERNALS
	 * <remarks> DELAYED called with a command. NOT called by the user. </remarks>
	 **************************************************************************************************/
	void deregisterFromScene();

	/**********************************************************************************************//**
	 * <summary> Update callback for this object.</summary>
	 * \ingroup UPDATE
	 *
	 * <remarks> To be implemented by user in object derived from GameObject (NOT directly derived from Updatable).
	 * 			 Called ONLY by current active scene.
	 * 			 </remarks>
	 **************************************************************************************************/
	virtual void update();

private:
	UpdateCallback _callback;

	UpdatableManager::StorageListReference _deleteReference;

	UpdateRegistrationCommand* _pUpdateRegistrationCommand;
	UpdateDeregistrationCommand* _pUpdateDeregistrationCommand;

	RegistrationState _currentRegistrationState;
};

#endif // !_UpdateComponent

// For personal debugging
#ifndef Updatable_DEBUG
#define Updatable_DEBUG false
#endif // !Updatable_DEBUG

//-----------------------------------------------------------------------------------------------------------------------------
//  UPDATABLE COMMENT TEMPLATE
//-----------------------------------------------------------------------------------------------------------------------------
