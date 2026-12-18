#ifndef WRAITH_ALARM_MANAGER_H
#define WRAITH_ALARM_MANAGER_H

#include <map>

class AlarmComponent;

class AlarmManager
{
	typedef float Time;
	typedef std::multimap<Time, AlarmComponent*> TimeLine;

public:
	typedef TimeLine::iterator TimeLineReference;

public:
	AlarmManager() = default;
	AlarmManager(const AlarmManager& alarmManager) = delete;
	AlarmManager& operator=(const AlarmManager& alarmManager) = delete;
	AlarmManager(AlarmManager&& alarmManager) = delete;
	AlarmManager& operator=(AlarmManager&& alarmManager) = delete;
	~AlarmManager();

	/**********************************************************************************************//**
	 * <summary> Registers an AlarmCoomponent for an alarm with delay time</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pAlarmComponent"> a AlarmComponent.</param>
	 * <param name="timeDelay">  The time delay.</param>
	 **************************************************************************************************/
	void registerAlarmWithDelayTime(AlarmComponent* pAlarmComponent, const float timeDelay);

	/**********************************************************************************************//**
	 * <summary> Deregisters an AlarmComponent for an alarm</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pAlarmComponent"> the AlarmComponent entity.</param>
	 **************************************************************************************************/
	void deregisterAlarm(AlarmComponent* pAlarmComponent);

	/**********************************************************************************************//**
	 * <summary> Process the registered alarms.</summary>
	 *
	 * <remarks> Called only by the current Scene in Scene::Update(). </remarks>
	 **************************************************************************************************/
	void processAlarms();

	// ---> Process Alarms helpers 
	Time getTriggerTime(const TimeLineReference& currentAlarmIterator) const;
	void triggerAndRemoveAlarm(const TimeLineReference& currentAlarmIterator);

private:
	void debugPrintTriggerAlarmsBanner();

private:
	TimeLine _alarmTimeLineMap;
};
#endif // !WRAITH_ALARM_MANAGER_H

//-----------------------------------------------------------------------------------------------------------------------------
// AlarmManager Comment Template
//-----------------------------------------------------------------------------------------------------------------------------