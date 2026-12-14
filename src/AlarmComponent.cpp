#include "AlarmComponent.h"

#include "AlarmRegistrationCommand.h"
#include "AlarmDeregistrationCommand.h"
#include "SceneManager.h"
#include "SceneAttorney.h"
#include "TimeManager.h"

//-----------------------------------------------------------------------------------------------------------------------------
// Initialize/Deinitialize functions
//-----------------------------------------------------------------------------------------------------------------------------
AlarmComponent::AlarmComponent()
{
	initializeRegistrationData();
}

void AlarmComponent::initializeRegistrationData()
{
	_pAlarmRegistrationCommand = new AlarmRegistrationCommand(this);
	_pAlarmDeregistrationCommand = new AlarmDeregistrationCommand(this);
	_currentRegistrationState = RegistrationState::CURRENTLY_DEREGISTERED;
}

AlarmComponent::~AlarmComponent()
{
	AlarmComponent::DebugPrint("Destructor Called");
	deinitializeRegistrationData();
}

void AlarmComponent::deinitializeRegistrationData()
{
	delete _pAlarmRegistrationCommand;
	delete _pAlarmDeregistrationCommand;
}

//-----------------------------------------------------------------------------------------------------------------------------
// Registration/Deregistration functions
//-----------------------------------------------------------------------------------------------------------------------------
void AlarmComponent::submitAlarmRegistration(float timeDelay)
{
	assert(_currentRegistrationState == RegistrationState::CURRENTLY_DEREGISTERED);
	_pAlarmRegistrationCommand->setTimeDelay(timeDelay);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pAlarmRegistrationCommand);
	_currentRegistrationState = RegistrationState::PENDING_REGISTRATION;
}

void AlarmComponent::registerAlarm(float timeDelay)
{
	assert(_currentRegistrationState == RegistrationState::PENDING_REGISTRATION);
	SceneAttorney::RegistrationAccess::RegisterEntity(SceneManager::GetCurrentScene(), this, timeDelay);
	_currentRegistrationState = RegistrationState::CURRENTLY_REGISTERED;
}

void AlarmComponent::submitAlarmDeregistration()
{
	assert(_currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pAlarmDeregistrationCommand);
	_currentRegistrationState = RegistrationState::PENDING_DEREGISTRATION;
}

void AlarmComponent::deregisterAlarm()
{
	assert(_currentRegistrationState == RegistrationState::PENDING_DEREGISTRATION);
	SceneAttorney::RegistrationAccess::DeregisterEntity(SceneManager::GetCurrentScene(), this);
	_currentRegistrationState = RegistrationState::CURRENTLY_DEREGISTERED;
}

bool AlarmComponent::isRegisteredForAlarm() const
{
	return _currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED;
}

float AlarmComponent::getTimeLeftForAlarm() const
{
	float timeLeft = 0.0f;

	if (_currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED)
	{
		float triggerTime = _deleteReference->first;
		float currentTime = TimeManager::GetTimeInSeconds();

		timeLeft = triggerTime - currentTime;
	}

	return timeLeft;
}

//-----------------------------------------------------------------------------------------------------------------------------
// Setter/Getter Terminate Reference
//-----------------------------------------------------------------------------------------------------------------------------
void AlarmComponent::setDeleteReference(const AlarmableManager::TimeLineReference& deleteReference)
{
	_deleteReference = deleteReference;
}

AlarmableManager::TimeLineReference AlarmComponent::getDeleteReference() const
{
	return _deleteReference;
}

//-----------------------------------------------------------------------------------------------------------------------------
// Alarm Trigger function
//-----------------------------------------------------------------------------------------------------------------------------
void AlarmComponent::triggerAlarm()
{
	_currentRegistrationState = RegistrationState::CURRENTLY_DEREGISTERED;
	if (_callback)
	{
		_callback();
	}
}

//-----------------------------------------------------------------------------------------------------------------------------
// For personal debugging
//-----------------------------------------------------------------------------------------------------------------------------
const std::string AlarmComponent::DEBUG_TITLE_MESSAGE = "AlarmComponent_DEBUG: ";

void AlarmComponent::DebugPrint(const std::string& message)
{
	(void(message));
#if AlarmComponent_DEBUG
	if (message.size() == 0)
	{
		Trace::out("\n");
	}
	else
	{
		std::string finalMessage = AlarmComponent::DEBUG_TITLE_MESSAGE + message + std::string("\n");
		Trace::out("%s", finalMessage.c_str());
	}
#endif // !AlarmComponent_DEBUG
}
