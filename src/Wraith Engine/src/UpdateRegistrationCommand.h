#ifndef WRAITH_UPDATE_REGISTRATION_COMMAND
#define WRAITH_UPDATE_REGISTRATION_COMMAND

#include "SceneRegistrationCommand.h"

class UpdateComponent;

/**********************************************************************************************//**
 * <summary> A update registration command.</summary>
 * \ingroup UPDATE_INTERNALS
 * <remarks> Responsible for calling on UpdateComponent::registerToScene(). </remarks>
 **************************************************************************************************/
class UpdateRegistrationCommand : public SceneRegistrationCommand
{
public:
	// Big Six
	UpdateRegistrationCommand() = delete;
	UpdateRegistrationCommand(const UpdateRegistrationCommand&) = default;
	UpdateRegistrationCommand& operator=(const UpdateRegistrationCommand&) = default;
	UpdateRegistrationCommand(UpdateRegistrationCommand&&) = default;
	UpdateRegistrationCommand& operator=(UpdateRegistrationCommand&&) = default;
	~UpdateRegistrationCommand() = default;

	/**********************************************************************************************//**
	* <summary> Constructor getting a pointer to a UpdateComponent.</summary>
	*
	* <remarks> Initialzed ONLY by UpdateComponent::UpdateComponent(). </remarks>
	*
	* <param name="pUpdateComponent"> an UpdateComponent pointer.</param>
	**************************************************************************************************/
	UpdateRegistrationCommand(UpdateComponent* pUpdateComponent);

	// Inherited via SceneRegistrationCommand

	/**********************************************************************************************//**
	 * <summary> Calls on UpdateComponent::registerToScene() to its current UpdateComponent pointer.</summary>
	 *
	 * <remarks> Called ONLY by SceneRegistrationBroker::executeCommands(). </remarks>
	 **************************************************************************************************/
	virtual void execute() override;

private:
	UpdateComponent* _pUpdateComponent;
};
#endif // !WRAITH_UPDATE_REGISTRATION_COMMAND

//-----------------------------------------------------------------------------------------------------------------------------
// UpdateRegistrationCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------