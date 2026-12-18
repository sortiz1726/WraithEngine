#include "AlarmManager.h"
#include "TimeManager.h"
#include "AlarmComponentAttorney.h"

AlarmManager::~AlarmManager()
{
	_alarmTimeLineMap.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------
// Register/Deregister Alarm functions
//-----------------------------------------------------------------------------------------------------------------------------
void AlarmManager::registerAlarmWithDelayTime(AlarmComponent* pAlarmComponent, const float timeDelay)
{
	assert(pAlarmComponent != nullptr);
	Time triggerTime = TimeManager::GetTimeInSeconds() + timeDelay;

	TimeLineReference deleteReference = _alarmTimeLineMap.insert(std::make_pair(triggerTime, pAlarmComponent));
	AlarmComponentAttorney::FieldAccess::SetDeleteReference(pAlarmComponent, deleteReference);
}

void AlarmManager::deregisterAlarm(AlarmComponent* pAlarmComponent)
{
	assert(pAlarmComponent != nullptr);
	_alarmTimeLineMap.erase(AlarmComponentAttorney::FieldAccess::GetDeleteReference(pAlarmComponent));
}

//-----------------------------------------------------------------------------------------------------------------------------
// Process Alarms functions
//-----------------------------------------------------------------------------------------------------------------------------
void AlarmManager::processAlarms()
{
	//debugPrintTriggerAlarmsBanner();

	Time currentTime = TimeManager::GetTimeInSeconds();

	TimeLineReference currentAlarmIterator = _alarmTimeLineMap.begin();
	while (currentAlarmIterator != _alarmTimeLineMap.end() && getTriggerTime(currentAlarmIterator) <= currentTime)
	{
		triggerAndRemoveAlarm(currentAlarmIterator++);
	}

}

// Process Alarms helper functions
void AlarmManager::debugPrintTriggerAlarmsBanner()
{
	if (!_alarmTimeLineMap.empty() && getTriggerTime(_alarmTimeLineMap.begin()) <= TimeManager::GetTimeInSeconds())
	{
		Trace::out("\n--------------------------------------------\n");
		Trace::out("Alarmable_DEBUG: %d possible alarm(s) to trigger\n", _alarmTimeLineMap.size());
	}
}

AlarmManager::Time AlarmManager::getTriggerTime(const TimeLineReference& currentAlarmIterator) const
{
	return currentAlarmIterator->first;
}

void AlarmManager::triggerAndRemoveAlarm(const TimeLineReference& currentAlarmIterator)
{
	AlarmComponent* pAlarmComponent = currentAlarmIterator->second;
	AlarmComponentAttorney::AlarmAccess::TriggerAlarm(pAlarmComponent);
	_alarmTimeLineMap.erase(currentAlarmIterator);
}
