#include "AlarmableManager.h"
#include "TimeManager.h"
#include "AlarmableAttorney.h"

AlarmableManager::~AlarmableManager()
{
	_alarmTimeLineMap.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------
// Register/Deregister Alarm functions
//-----------------------------------------------------------------------------------------------------------------------------
void AlarmableManager::registerAlarmWithDelayTime(AlarmComponent* pAlarmComponent, const float timeDelay)
{
	assert(pAlarmComponent != nullptr);
	Time triggerTime = TimeManager::GetTimeInSeconds() + timeDelay;

	TimeLineReference deleteReference = _alarmTimeLineMap.insert(std::make_pair(triggerTime, pAlarmComponent));
	AlarmableAttorney::FieldAccess::SetDeleteReference(pAlarmComponent, deleteReference);
}

void AlarmableManager::deregisterAlarm(AlarmComponent* pAlarmComponent)
{
	assert(pAlarmComponent != nullptr);
	_alarmTimeLineMap.erase(AlarmableAttorney::FieldAccess::GetDeleteReference(pAlarmComponent));
}

//-----------------------------------------------------------------------------------------------------------------------------
// Process Alarms functions
//-----------------------------------------------------------------------------------------------------------------------------
void AlarmableManager::processAlarms()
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
void AlarmableManager::debugPrintTriggerAlarmsBanner()
{
	if (!_alarmTimeLineMap.empty() && getTriggerTime(_alarmTimeLineMap.begin()) <= TimeManager::GetTimeInSeconds())
	{
		Trace::out("\n--------------------------------------------\n");
		Trace::out("Alarmable_DEBUG: %d possible alarm(s) to trigger\n", _alarmTimeLineMap.size());
	}
}

AlarmableManager::Time AlarmableManager::getTriggerTime(const TimeLineReference& currentAlarmIterator) const
{
	return currentAlarmIterator->first;
}

void AlarmableManager::triggerAndRemoveAlarm(const TimeLineReference& currentAlarmIterator)
{
	AlarmComponent* pAlarmComponent = currentAlarmIterator->second;
	AlarmableAttorney::AlarmAccess::TriggerAlarm(pAlarmComponent);
	_alarmTimeLineMap.erase(currentAlarmIterator);
}
