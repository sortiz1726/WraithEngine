#ifndef WRAITH_UPDATE_DEREGISTRATION_COMMAND_H
#define WRAITH_UPDATE_DEREGISTRATION_COMMAND_H

#include "SceneRegistrationCommand.h"

class UpdateComponent;

/**********************************************************************************************//**
 * <summary> A update deregistration command.</summary>
 * \ingroup UPDATE_INTERNALS
 * <remarks> Responsible for calling on UpdateComponent::deregisterFromScene(). </remarks>
 **************************************************************************************************/
class UpdateDeregistrationCommand : public SceneRegistrationCommand
{
public:
	// Big Six
	UpdateDeregistrationCommand() = delete;
	UpdateDeregistrationCommand(const UpdateDeregistrationCommand&) = default;
	UpdateDeregistrationCommand& operator=(const UpdateDeregistrationCommand&) = default;
	UpdateDeregistrationCommand(UpdateDeregistrationCommand&&) = default;
	UpdateDeregistrationCommand& operator=(UpdateDeregistrationCommand&&) = default;
	~UpdateDeregistrationCommand() = default;


	/**********************************************************************************************//**
	* <summary> Constructor getting a pointer to a UpdateComponent.</summary>
	*
	* <remarks> Initialzed ONLY by UpdateComponent::UpdateComponent(). </remarks>
	*
	* <param name="pUpdateComponent"> an UpdateComponent pointer.</param>
	**************************************************************************************************/
	UpdateDeregistrationCommand(UpdateComponent* pUpdateComponent);

	// Inherited via SceneRegistrationCommand
	
	/**********************************************************************************************//**
	 * <summary> Calls on UpdateComponent::registerFromScene() to its current UpdateComponent pointer.</summary>
	 *
	 * <remarks> Called ONLY by SceneRegistrationBroker::executeCommands(). </remarks>
	 **************************************************************************************************/
	virtual void execute() override;

private:
	UpdateComponent* _pUpdateComponent;
};
#endif // !WRAITH_UPDATE_DEREGISTRATION_COMMAND_H

//-----------------------------------------------------------------------------------------------------------------------------
// UpdateDeregistrationCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------