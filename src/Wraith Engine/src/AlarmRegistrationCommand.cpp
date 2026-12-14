#include "AlarmRegistrationCommand.h"
#include "AlarmableAttorney.h"

// TODO: Update to use ONLY AlarmComponent
AlarmRegistrationCommand::AlarmRegistrationCommand(Alarmable* pAlarmable, AlarmID alarmID)
	: _pAlarmable(pAlarmable),
	_alarmID(alarmID),
	_timeDelay(0.0f)
{
	assert(pAlarmable != nullptr);
}

AlarmRegistrationCommand::AlarmRegistrationCommand(AlarmComponent* pAlarmComponent)
	: _pAlarmComponent(pAlarmComponent),
	_alarmID(AlarmID::ALARM_0),
	_timeDelay(0.0f)
{
	assert(_pAlarmComponent != nullptr);
}

void AlarmRegistrationCommand::setTimeDelay(const float timeDelay)
{
	assert(timeDelay >= 0.0f);
	_timeDelay = timeDelay;
}

void AlarmRegistrationCommand::execute()
{
	// TODO: Update to use ONLY AlarmComponent
	AlarmableAttorney::RegistrationAccess::RegisterAlarm(_pAlarmable, _alarmID, _timeDelay);
	//AlarmableAttorney::RegistrationAccess::RegisterAlarm(_pAlarmComponent, _timeDelay);
}
