#ifndef _AlarmController
#define _AlarmController

#include "GameObject.h"
#include <string>

class SpriteString;
class GameController;

class AlarmController : public GameObject
{
public:
	AlarmController();
	AlarmController(const AlarmController&) = default;
	AlarmController& operator=(const AlarmController&) = default;
	AlarmController(AlarmController&&) = default;
	AlarmController& operator=(AlarmController&&) = default;
	~AlarmController();

	void setTriggerTime(float timer);
	void startTimer();

	void setGameControllerToNotify(GameController*);

private:
	void update();
	void draw2D();
	void alarm0();

	void updateTimer();
	std::string secondsToTime(float seconds);

private:
	UpdateComponent* _pUpdateComponent;
	DrawComponent* _pDrawComponent;
	AlarmComponent* _pAlarmComponent;

	SpriteString* _pTimerSprite;
	SpriteString* _pMessage;
	float _triggerTime;
	float _time;
	GameController* _pGameController;

};
#endif // !_AlarmController

//-----------------------------------------------------------------------------------------------------------------------------
// AlarmController Comment Template
//-----------------------------------------------------------------------------------------------------------------------------