#include "AlarmRegistrationCommand.h"
#include "AlarmComponentAttorney.h"

AlarmRegistrationCommand::AlarmRegistrationCommand(AlarmComponent* pAlarmComponent)
	: _pAlarmComponent(pAlarmComponent),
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
	AlarmComponentAttorney::RegistrationAccess::RegisterAlarm(_pAlarmComponent, _timeDelay);
}
