#ifndef _AlarmableAttorney
#define _AlarmableAttorney

// TODO: Update to use ONLY AlarmComponent
#include "Alarmable.h"
#include "AlarmComponent.h"

class AlarmableAttorney
{
private:
	AlarmableAttorney() = delete;
	AlarmableAttorney(const AlarmableAttorney&) = delete;
	AlarmableAttorney& operator=(const AlarmableAttorney&) = delete;
	AlarmableAttorney(AlarmableAttorney&&) = delete;
	AlarmableAttorney& operator=(AlarmableAttorney&&) = delete;
	~AlarmableAttorney() = delete;

public:
	class AlarmAccess
	{
		friend class AlarmableManager;

		static void TriggerAlarm(Alarmable* pAlarmable, AlarmID alarmID) { pAlarmable->triggerAlarm(alarmID); }
		static void TriggerAlarm(AlarmComponent* pAlarmComponent) { pAlarmComponent->triggerAlarm(); }
	};

	class RegistrationAccess
	{
		friend class AlarmRegistrationCommand;
		friend class AlarmDeregistrationCommand;

		// TODO: Update to use ONLY AlarmComponent
		static void RegisterAlarm(Alarmable* pAlarmable, AlarmID alarmID, float timeDelay) { pAlarmable->registerAlarm(timeDelay, alarmID); }
		static void DeregisterAlarm(Alarmable* pAlarmable, AlarmID alarmID) { pAlarmable->deregisterAlarm(alarmID); }
		static void RegisterAlarm(AlarmComponent* pAlarmComponent, float timeDelay) { pAlarmComponent->registerAlarm(timeDelay); }
		static void DeregisterAlarm(AlarmComponent* pAlarmComponent) { pAlarmComponent->deregisterAlarm(); }
	};

	class FieldAccess
	{
		friend class AlarmableManager;

		// TODO: Update to use ONLY AlarmComponent
		static void SetDeleteReference(Alarmable* pAlarmable, const AlarmableManager::TimeLineReference& deleteReference, AlarmID alarmID)
		{
			pAlarmable->setDeleteReference(deleteReference, alarmID);
		}

		static AlarmableManager::TimeLineReference GetDeleteReference(Alarmable* pAlarmable, AlarmID alarmID)
		{
			return pAlarmable->getDeleteReference(alarmID);
		}

		static void SetDeleteReference(AlarmComponent* pAlarmComponent, const AlarmableManager::TimeLineReference& deleteReference)
		{
			pAlarmComponent->setDeleteReference(deleteReference);
		}

		static AlarmableManager::TimeLineReference GetDeleteReference(AlarmComponent* pAlarmComponent)
		{
			return pAlarmComponent->getDeleteReference();
		}
	};

};
#endif // !_AlarmableAttorney

//-----------------------------------------------------------------------------------------------------------------------------
// AlarmableAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------