#ifndef _AlarmComponent
#define _AlarmComponent

#include "GameComponent.h"

#include <functional>

#include "AlarmableManager.h"
#include "RegistrationStates.h"

class AlarmRegistrationCommand;
class AlarmDeregistrationCommand;

class AlarmComponent : public GameComponent
{
	friend class AlarmableAttorney;

	using AlarmCallback = std::function<void()>;

public:
	// Big Six
	AlarmComponent();
	AlarmComponent(const AlarmComponent&) = default;
	AlarmComponent& operator=(const AlarmComponent&) = default;
	AlarmComponent(AlarmComponent&&) = default;
	AlarmComponent& operator=(AlarmComponent&&) = default;
	virtual ~AlarmComponent();

public:
	/**********************************************************************************************//**
	 * <summary> Submit alarm registration to the current scene.</summary>
	 * \ingroup ALARMS
	 * <remarks> </remarks>
	 *
	 * <param name="timeDelay"> The time delay.</param>
	 **************************************************************************************************/
	void submitAlarmRegistration(float timeDelay);

	/**********************************************************************************************//**
	 * <summary> Submit alarm deregistration to the current scene.</summary>
	 * \ingroup ALARMS
	 * <remarks> </remarks>
	 **************************************************************************************************/
	void submitAlarmDeregistration();

	/**********************************************************************************************//**
	 * <summary> Query if 'alarmID' is registered.</summary>
	 * \ingroup ALARMS
	 * <remarks> </remarks>
	 *
	 * <returns> True if registered for alarm, false if not.</returns>
	 **************************************************************************************************/
	bool isRegisteredForAlarm() const;

	/**********************************************************************************************//**
	 * <summary> Gets time left for a given alarm.</summary>
	 *	\ingroup ALARMS
	 * <remarks> Used only if alarm is registered.
	 * 			 Check using AlarmComponent::isRegisteredForAlarm() before calling this function </remarks>
	 *
	 * <returns> The time left for a given alarm.</returns>
	 **************************************************************************************************/
	float getTimeLeftForAlarm() const;

	/**********************************************************************************************//**
	 * <summary> Set callback to what the user wants to execute.</summary>
	 * \ingroup ALARMS
	 * <remarks> </remarks>
	 **************************************************************************************************/
	void setCallback(AlarmCallback&& callback) { _callback = std::move(callback); };

private:
	/**********************************************************************************************//**
	 * <summary> Registers a alarm to the current scene.</summary>
	 *
	 * <remarks> DELAYED called with a command. NOT called by the user. </remarks>
	 *
	 * <param name="timeDelay"> The time delay.</param>
	 **************************************************************************************************/
	void registerAlarm(float timeDelay);

	/**********************************************************************************************//**
	 * <summary> Deregisters a alarm from the current scene.</summary>
	 *
	 * <remarks> DELAYED called with a command. NOT called by the user. </remarks>
	 **************************************************************************************************/
	void deregisterAlarm();

	/**********************************************************************************************//**
	 * <summary> Trigger a alarm. Used only by the AlarmableManager</summary>
	 *
	 * <remarks> </remarks>
	 **************************************************************************************************/
	void triggerAlarm();

	// Setters/Getters
	void setDeleteReference(const AlarmableManager::TimeLineReference&);
	AlarmableManager::TimeLineReference getDeleteReference() const;

	// ---> Initialize/Deinitialize helpers
	void initializeRegistrationData();
	void deinitializeRegistrationData();

	void incrementAlarmID(AlarmID& currentID);

private:
	AlarmCallback _callback;

	AlarmableManager::TimeLineReference _deleteReference;

	AlarmRegistrationCommand* _pAlarmRegistrationCommand;
	AlarmDeregistrationCommand* _pAlarmDeregistrationCommand;

	RegistrationState _currentRegistrationState;

private:
	// For personal debugging
	static void DebugPrint(const std::string& message);
	static const std::string DEBUG_TITLE_MESSAGE;
};

// For personal debugging
#ifndef AlarmComponent_DEBUG
#define AlarmComponent_DEBUG false
#endif // !AlarmComponent_DEBUG

#endif // !_AlarmComponent
