#include "AlarmDeregistrationCommand.h"
#include "AlarmComponentAttorney.h"

AlarmDeregistrationCommand::AlarmDeregistrationCommand(AlarmComponent* pAlarmComponent)
	: _pAlarmComponent(pAlarmComponent)
{
	assert(_pAlarmComponent);
}

void AlarmDeregistrationCommand::execute()
{
	AlarmComponentAttorney::RegistrationAccess::DeregisterAlarm(_pAlarmComponent);
}
