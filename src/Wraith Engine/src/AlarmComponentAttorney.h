#ifndef WRAITH_ALARM_COMPONENT_ATTORNEY_H
#define WRAITH_ALARM_COMPONENT_ATTORNEY_H

#include "AlarmComponent.h"

class AlarmComponentAttorney
{
private:
	AlarmComponentAttorney() = delete;
	AlarmComponentAttorney(const AlarmComponentAttorney& alarmComponentAttorney) = delete;
	AlarmComponentAttorney& operator=(const AlarmComponentAttorney& alarmComponentAttorney) = delete;
	AlarmComponentAttorney(AlarmComponentAttorney&& alarmComponentAttorney) = delete;
	AlarmComponentAttorney& operator=(AlarmComponentAttorney&& alarmComponentAttorney) = delete;
	~AlarmComponentAttorney() = delete;

public:
	class AlarmAccess
	{
		friend class AlarmManager;

		static void TriggerAlarm(AlarmComponent* pAlarmComponent) { pAlarmComponent->triggerAlarm(); }
	};

	class RegistrationAccess
	{
		friend class AlarmRegistrationCommand;
		friend class AlarmDeregistrationCommand;

		static void RegisterAlarm(AlarmComponent* pAlarmComponent, float timeDelay) { pAlarmComponent->registerAlarm(timeDelay); }
		static void DeregisterAlarm(AlarmComponent* pAlarmComponent) { pAlarmComponent->deregisterAlarm(); }
	};

	class FieldAccess
	{
		friend class AlarmManager;

		static void SetDeleteReference(AlarmComponent* pAlarmComponent, const AlarmManager::TimeLineReference& deleteReference)
		{
			pAlarmComponent->setDeleteReference(deleteReference);
		}

		static AlarmManager::TimeLineReference GetDeleteReference(AlarmComponent* pAlarmComponent)
		{
			return pAlarmComponent->getDeleteReference();
		}
	};

};
#endif // !WRAITH_ALARM_COMPONENT_ATTORNEY_H

//-----------------------------------------------------------------------------------------------------------------------------
// AlarmComponentAttorney Comment Template
//-----------------------------------------------------------------------------------------------------------------------------