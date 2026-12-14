#include "AlarmableManager.h"
#include "TimeManager.h"
#include "Alarmable.h"
#include "AlarmableAttorney.h"

AlarmableManager::~AlarmableManager()
{
	_alarmTimeLineMap.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------
// Register/Deregister Alarm functions
//-----------------------------------------------------------------------------------------------------------------------------
// TODO: Update to use ONLY AlarmComponent
void AlarmableManager::registerAlarmWithDelayTime(Alarmable* pAlarmable, const float timeDelay, AlarmID alarmID)
{
	assert(pAlarmable != nullptr);
	Time triggerTime = TimeManager::GetTimeInSeconds() + timeDelay;
	AlarmEvent alarmEvent = AlarmEvent(pAlarmable, alarmID);

	TimeLineReference deleteReference = _alarmTimeLineMap.insert(std::make_pair(triggerTime, alarmEvent));
	AlarmableAttorney::FieldAccess::SetDeleteReference(pAlarmable, deleteReference, alarmID);
}

void AlarmableManager::registerAlarmWithDelayTime(AlarmComponent* pAlarmComponent, const float timeDelay)
{
	assert(pAlarmComponent != nullptr);
	(void)timeDelay;
	//Time triggerTime = TimeManager::GetTimeInSeconds() + timeDelay;

	//TimeLineReference deleteReference = _alarmTimeLineMap.insert(std::make_pair(triggerTime, pAlarmComponent));
	//AlarmableAttorney::FieldAccess::SetDeleteReference(pAlarmComponent, deleteReference);
}

// TODO: Update to use ONLY AlarmComponent
void AlarmableManager::deregisterAlarm(Alarmable* pAlarmable, AlarmID alarmID)
{
	assert(pAlarmable != nullptr);
	_alarmTimeLineMap.erase(AlarmableAttorney::FieldAccess::GetDeleteReference(pAlarmable, alarmID));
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
	// TODO: Update to use ONLY AlarmComponent
	Alarmable* pAlarmable = currentAlarmIterator->second.first;
	AlarmID alarmID = currentAlarmIterator->second.second;
	AlarmableAttorney::AlarmAccess::TriggerAlarm(pAlarmable, alarmID);
	//AlarmComponent* pAlarmComponent = currentAlarmIterator->second;
	//AlarmableAttorney::AlarmAccess::TriggerAlarm(pAlarmComponent);
	_alarmTimeLineMap.erase(currentAlarmIterator);
}
