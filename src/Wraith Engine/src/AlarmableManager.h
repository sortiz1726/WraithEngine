#ifndef _AlarmableManager
#define _AlarmableManager

#include <map>
#include "AlarmIDs.h"

class AlarmComponent;
// TODO: Update to use ONLY AlarmComponent
class Alarmable;

class AlarmableManager
{
	typedef float Time;
	// TODO: Update to use ONLY AlarmComponent
	typedef std::pair<Alarmable*, AlarmID> AlarmEvent;
	typedef std::multimap<Time, AlarmEvent> TimeLine;
	//typedef std::multimap<Time, AlarmComponent*> TimeLine;

public:
	typedef TimeLine::iterator TimeLineReference;

public:
	AlarmableManager() = default;
	AlarmableManager(const AlarmableManager&) = delete;
	AlarmableManager& operator=(const AlarmableManager&) = delete;
	AlarmableManager(AlarmableManager&&) = delete;
	AlarmableManager& operator=(AlarmableManager&&) = delete;
	~AlarmableManager();

	// TODO: Update to use ONLY AlarmComponent
	void registerAlarmWithDelayTime(Alarmable* pAlarmable, const float timeDelay, AlarmID alarmID);

	/**********************************************************************************************//**
	 * <summary> Registers an AlarmCoomponent for an alarm with delay time</summary>
	 *
	 * <remarks> </remarks>
	 *
	 * <param name="pAlarmComponent"> a AlarmComponent.</param>
	 * <param name="timeDelay">  The time delay.</param>
	 **************************************************************************************************/
	void registerAlarmWithDelayTime(AlarmComponent* pAlarmComponent, const float timeDelay);

	// TODO: Update to use ONLY AlarmComponent
	void deregisterAlarm(Alarmable* pAlarmable, AlarmID alarmID);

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

public:
	static const int MAX_NUMBER_OF_ALARMS = 3;

private:
	TimeLine _alarmTimeLineMap;
};
#endif // !_AlarmableManager

//-----------------------------------------------------------------------------------------------------------------------------
// AlarmableManager Comment Template
//-----------------------------------------------------------------------------------------------------------------------------