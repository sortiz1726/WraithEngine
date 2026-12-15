#ifndef _AlarmDeregistrationCommand
#define _AlarmDeregistrationCommand

#include "SceneRegistrationCommand.h"
#include "AlarmableManager.h"

class Alarmable;

class AlarmDeregistrationCommand : public SceneRegistrationCommand
{
public:
	// Big Six
	AlarmDeregistrationCommand() = delete;
	AlarmDeregistrationCommand(const AlarmDeregistrationCommand&) = default;
	AlarmDeregistrationCommand& operator=(const AlarmDeregistrationCommand&) = default;
	AlarmDeregistrationCommand(AlarmDeregistrationCommand&&) = default;
	AlarmDeregistrationCommand& operator=(AlarmDeregistrationCommand&&) = default;
	~AlarmDeregistrationCommand() = default;

	AlarmDeregistrationCommand(AlarmComponent* pAlarmComponent);

	// Inherited via SceneRegistrationCommand
	virtual void execute() override;

private:
	// TODO: Update to use ONLY AlarmComponent
	Alarmable* _pAlarmable;
	AlarmComponent* _pAlarmComponent;
};
#endif // !_AlarmDeregistrationCommand

//-----------------------------------------------------------------------------------------------------------------------------
// AlarmDeregistrationCommand Comment Template
//-----------------------------------------------------------------------------------------------------------------------------