#ifndef _AlarmableAttorney
#define _AlarmableAttorney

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
		friend class AlarmableManager;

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