#include "AlarmDeregistrationCommand.h"
#include "AlarmableAttorney.h"

AlarmDeregistrationCommand::AlarmDeregistrationCommand(AlarmComponent* pAlarmComponent)
	: _pAlarmComponent(pAlarmComponent)
{
	assert(_pAlarmComponent);
}

void AlarmDeregistrationCommand::execute()
{
	AlarmableAttorney::RegistrationAccess::DeregisterAlarm(_pAlarmComponent);
}
