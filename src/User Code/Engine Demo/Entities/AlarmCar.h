#ifndef _AlarmCar
#define _AlarmCar

#include "GameObject.h"

class AlarmCar : public GameObject
{
public:
	AlarmCar();
	AlarmCar(const AlarmCar&) = default;
	AlarmCar& operator=(const AlarmCar&) = default;
	AlarmCar(AlarmCar&&) = default;
	AlarmCar& operator=(AlarmCar&&) = default;
	~AlarmCar();

private:
	void draw();

	void alarm0();
	void alarm1();
	void alarm2();

private:
	DrawComponent* _pDrawComponent;
	AlarmComponent* _pAlarmComponent0;
	AlarmComponent* _pAlarmComponent1;
	AlarmComponent* _pAlarmComponent2;

	GraphicsObject_TextureFlat* _pCarGraphicsObject;
};
#endif // !_AlarmCar

//-----------------------------------------------------------------------------------------------------------------------------
// AlarmCar Comment Template
//-----------------------------------------------------------------------------------------------------------------------------