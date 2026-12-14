#include "AlarmDeregistrationCommand.h"
#include "AlarmableAttorney.h"

// TODO: Update to use ONLY AlarmComponent
AlarmDeregistrationCommand::AlarmDeregistrationCommand(Alarmable* pAlarmable, AlarmID alarmID)
	: _pAlarmable(pAlarmable),
	_alarmID(alarmID)
{
	assert(_pAlarmable != nullptr);
}

AlarmDeregistrationCommand::AlarmDeregistrationCommand(AlarmComponent* pAlarmComponent)
	: _pAlarmComponent(pAlarmComponent)
{
	assert(_pAlarmComponent);
}

void AlarmDeregistrationCommand::execute()
{
	// TODO: Update to use ONLY AlarmComponent
	AlarmableAttorney::RegistrationAccess::DeregisterAlarm(_pAlarmable, _alarmID);
	//AlarmableAttorney::RegistrationAccess::DeregisterAlarm(_pAlarmComponent);
}
