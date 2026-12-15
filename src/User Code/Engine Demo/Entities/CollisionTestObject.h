#ifndef _CollisionTestObject
#define _CollisionTestObject

#include "GameObject.h"

class CollisionVolumeOBB;
class Triangle;

class CollisionTestObject : public GameObject
{
public:
	CollisionTestObject();
	CollisionTestObject(const CollisionTestObject&) = default;
	CollisionTestObject& operator=(const CollisionTestObject&) = default;
	CollisionTestObject(CollisionTestObject&&) = default;
	CollisionTestObject& operator=(CollisionTestObject&&) = default;
	~CollisionTestObject();

private:
	void update();
	void draw();
	void keyPressed(AZUL_KEY key);

	void checkKeyboardInput();

	void drawTriangle(const Triangle&);

private:
	DrawComponent* _pDrawComponent;
	InputComponent* _pInputComponent;

	CollisionVolumeOBB* _pOBB;
	GraphicsObject_TextureLight* _pLeaflessTreeGraphicsObject;
	
	Matrix _world;
	UpdateComponent* _pUpdateComponent;
};
#endif // !_CollisionTestObject

//-----------------------------------------------------------------------------------------------------------------------------
// CollisionTestObject Comment Template
//-----------------------------------------------------------------------------------------------------------------------------