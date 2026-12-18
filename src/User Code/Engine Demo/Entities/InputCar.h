#ifndef _InputCar
#define _InputCar

#include "GameObject.h"

class InputCar : public GameObject
{
public:
	InputCar();
	InputCar(const InputCar&) = default;
	InputCar& operator=(const InputCar&) = default;
	InputCar(InputCar&&) = default;
	InputCar& operator=(InputCar&&) = default;
	~InputCar();

private:
	void draw();

	void keyPressed(AZUL_KEY key);
	void keyReleased(AZUL_KEY key);

private:
	DrawComponent* _pDrawComponent;
	InputComponent* _pInputComponent;

	GraphicsObject_TextureFlat* _pCarGraphicsObject;
};
#endif // !_InputCar

//-----------------------------------------------------------------------------------------------------------------------------
// InputCar Comment Template
//-----------------------------------------------------------------------------------------------------------------------------