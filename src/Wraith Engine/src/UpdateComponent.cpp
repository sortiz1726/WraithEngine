#include "UpdateComponent.h"

#include "SceneAttorney.h"
#include "UpdateRegistrationCommand.h"
#include "UpdateDeregistrationCommand.h"

UpdateComponent::UpdateComponent()
	: _pUpdateRegistrationCommand(new UpdateRegistrationCommand(this)),
	_pUpdateDeregistrationCommand(new UpdateDeregistrationCommand(this)),
	_currentRegistrationState(RegistrationState::CURRENTLY_DEREGISTERED)
{
}

UpdateComponent::~UpdateComponent()
{
	//UpdateComponent::DebugPrint("Destructor Called");
	delete _pUpdateRegistrationCommand;
	delete _pUpdateDeregistrationCommand;
}

//-----------------------------------------------------------------------------------------------------------------------------
//  Registration/Deregistration
//-----------------------------------------------------------------------------------------------------------------------------
void UpdateComponent::submitRegistration()
{
	assert(_currentRegistrationState == RegistrationState::CURRENTLY_DEREGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pUpdateRegistrationCommand);
	_currentRegistrationState = RegistrationState::PENDING_REGISTRATION;
}

void UpdateComponent::registerToScene()
{
	assert(_currentRegistrationState == RegistrationState::PENDING_REGISTRATION);
	SceneAttorney::RegistrationAccess::RegisterEntity(SceneManager::GetCurrentScene(), this);
	_currentRegistrationState = RegistrationState::CURRENTLY_REGISTERED;
}

void UpdateComponent::submitDeregistration()
{
	assert(_currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pUpdateDeregistrationCommand);
	_currentRegistrationState = RegistrationState::PENDING_DEREGISTRATION;
}

void UpdateComponent::deregisterFromScene()
{
	assert(_currentRegistrationState == RegistrationState::PENDING_DEREGISTRATION);
	SceneAttorney::RegistrationAccess::DeregisterEntity(SceneManager::GetCurrentScene(), this);
	_currentRegistrationState = RegistrationState::CURRENTLY_DEREGISTERED;
}

//-----------------------------------------------------------------------------------------------------------------------------
//  Use as it or implement by user if needed
//-----------------------------------------------------------------------------------------------------------------------------
void UpdateComponent::update()
{
	if (_callback)
	{
		_callback();
	}
}

//constexpr std::string = "UpdateComponent_DEBUG: ";
//
//void UpdateComponent::DebugPrint(const std::string& message)
//{
//	(void(message));
//#if UpdateComponent_DEBUG
//	if (message.size() == 0)
//	{
//		Trace::out("\n");
//	}
//	else
//	{
//		std::string finalMessage = UpdateComponent::DEBUG_TITLE_MESSAGE + message + std::string("\n");
//		Trace::out("%s", finalMessage.c_str());
//	}
//#endif // !UpdateComponent_DEBUG
//}
