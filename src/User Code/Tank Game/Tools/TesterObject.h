#ifndef _TesterObject
#define _TesterObject

#include <vector>
#include <string>

#include "GameObject.h"
#include "SpriteFont.h"
#include "SpriteString.h"

class TesterObject : public GameObject
{
public:
	TesterObject();
	TesterObject(const TesterObject&) = default;
	TesterObject& operator=(const TesterObject&) = default;
	TesterObject(TesterObject&&) = default;
	TesterObject& operator=(TesterObject&&) = default;
	~TesterObject();

private:
	void update();
	void draw();
	void draw2D();
	void keyPressed(AZUL_KEY key);

	void initializeTestModels();
	void initializeTestSprites();
	Sprite* createSprite(const std::string& imageKey);

	void drawModels();
	void drawSprites();

private:
	UpdateComponent* _pUpdateComponent;
	DrawComponent* _pDrawComponent;
	InputComponent* _pInputComponent;
	CollisionComponent* _pCollisionComponent;

	std::vector<GraphicsObject*> _graphicsObjects;
	std::vector<Sprite*> _sprites;

	Sprite* _pSpriteSquare;
};
#endif // !_TesterObject

//-----------------------------------------------------------------------------------------------------------------------------
// TesterObject Comment Template
//-----------------------------------------------------------------------------------------------------------------------------