#include "TankControllerAI.h"
#include "Tank.h"
#include "TankControllerAIFactory.h"
#include "Visualizer.h"
#include "MathTools.h"
#include "ScreenLog.h"
#include <algorithm>
#include <cmath>

#include "UpdateComponent.h"
#include "AlarmComponent.h"

const TankControlType TankControllerAI::CONTROL_TYPE = TankControlType::AI_CONTROL;

TankControllerAI::TankControllerAI()
{
	_pUpdateComponent = AddNewComponent<UpdateComponent>();
	_pUpdateComponent->setCallback([this](){ update(); });

	_pAlarmComponent = AddNewComponent<AlarmComponent>();
	_pAlarmComponent->setCallback([this]() { alarm0(); });
}

void TankControllerAI::initialize()
{
	_pTank->setBulletSpeed(60.0f);
	setFireDelay(2.0f);
	submitSceneEntry();
}

void TankControllerAI::deinitialize()
{
	submitSceneExit();
}

void TankControllerAI::setTankToControl(Tank* pTank)
{
	_pTank = pTank;
	_pTank->setControlType(TankControllerAI::CONTROL_TYPE);
}

void TankControllerAI::setFireDelay(float fireDelay)
{
	_fireDelay = fireDelay;
}

#pragma region Update

void TankControllerAI::update()
{
	float distance = (_pTank->getTankPosition() - _pTank->getTarget()->getTankPosition()).mag();
	if (distance > 35.0f)
	{
		_pTank->move(1.0f);
	}
	else
	{
		_pTank->move(-1.0f);
	}
	_pTank->turnToTarget();

	//Tank* pTarget = _pTank->getTarget();
	//
	//Vect aimPosition = computeAimPosition(pTarget->getTankPosition(), pTarget->getVelocity(),
	//	_pTank->getTankPosition(), Vect(0.0f, 0.0f, _pTank->getBulletSpeed()));
	//
	////ScreenLog::Add("PlayerTank (Position): (%3.1f, %3.1f, %3.1f)", aimPosition[x], aimPosition[y], aimPosition[z]);
	//Visualizer::ShowPointAt(aimPosition);
	//
	//_pTank->turnTo(aimPosition);
}

#pragma endregion

#pragma region Fire Bullet Alarm

void TankControllerAI::alarm0()
{
	_pTank->fireBullet();
	resetFireBulletAlarm();
}

void TankControllerAI::resetFireBulletAlarm()
{
	_pAlarmComponent->submitAlarmRegistration(_fireDelay);
}

void TankControllerAI::cancelFireBulletAlarm()
{
	if (_pAlarmComponent->isRegisteredForAlarm())
	{
		_pAlarmComponent->submitAlarmDeregistration();
	}
}

Vect TankControllerAI::computeAimPosition(const Vect& targetPosition, const Vect& targetVelocity, 
	const Vect& projectilePosition, const Vect& projectileVelocity) const
{
	float a = targetVelocity.magSqr() - projectileVelocity.magSqr();
	float b = 2 * (targetVelocity[x] * (targetPosition[x] - projectilePosition[x]) + targetVelocity[z] * (targetPosition[z] - projectilePosition[z]));
	float c = ((targetPosition[x] - projectilePosition[x]) * (targetPosition[x] - projectilePosition[x]) + (targetPosition[z] - projectilePosition[z]) * (targetPosition[z] - projectilePosition[z]));

	float disc = b * b - (4.0f * a * c);

	if (disc >= 0)
	{
		float t1 = (-b + std::sqrt(disc)) / (2.0f * a);
		float t2 = (-b - std::sqrt(disc)) / (2.0f * a);
		float t = std::max(t1, t2);
		return targetPosition + t * targetVelocity;
	}
	else
	{
		return targetPosition;
	}
}

#pragma endregion

#pragma region Scene Entry and Exit

void TankControllerAI::sceneEntry()
{
	_pUpdateComponent->submitRegistration();
	resetFireBulletAlarm();
}

void TankControllerAI::sceneExit()
{
	_pUpdateComponent->submitDeregistration();
	cancelFireBulletAlarm();

	_pTank = nullptr;

	TankControllerAIFactory::RecycleController(this);
}

#pragma endregion