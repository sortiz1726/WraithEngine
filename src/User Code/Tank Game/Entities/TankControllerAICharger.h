#ifndef _TankControllerAICharger
#define _TankControllerAICharger

#include "GameObject.h"
#include "TankController.h"
#include "TankControlTypes.h"

class TankControllerAICharger : public TankController, public GameObject
{
public:
	TankControllerAICharger();
	TankControllerAICharger(const TankControllerAICharger&) = default;
	TankControllerAICharger& operator=(const TankControllerAICharger&) = default;
	TankControllerAICharger(TankControllerAICharger&&) = default;
	TankControllerAICharger& operator=(TankControllerAICharger&&) = default;
	~TankControllerAICharger() = default;

	// Inherited via TankController
	virtual void initialize() override;
	virtual void deinitialize() override;
	virtual void setTankToControl(Tank*) override;

	void setFireDelay(float fireDelay);

private:
	void update();
	void alarm0();
	virtual void sceneEntry() override;
	virtual void sceneExit() override;

	// ---> Fire Bullet Alarm 0 helper
	void resetFireBulletAlarm();
	void cancelFireBulletAlarm();

	Vect computeAimPosition(const Vect& targetPosition, const Vect& targetVelocity, 
		const Vect& projectilePosition, const Vect& projectileVelocity) const;

private:
	static const TankControlType CONTROL_TYPE;

	UpdateComponent* _pUpdateComponent;
	AlarmComponent* _pAlarmComponent;

	Tank* _pTank;
	float _fireDelay;

};
#endif // !_TankControllerAICharger

//-----------------------------------------------------------------------------------------------------------------------------
// TankControllerAICharger Comment Template
//-----------------------------------------------------------------------------------------------------------------------------