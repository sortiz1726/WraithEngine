#ifndef _MainMenuController
#define _MainMenuController

#include <vector>
#include "GameObject.h"

class SpriteString;
class Sprite;
class Scene;
class SceneSwitcher;

class MainMenuController : public GameObject
{
public:
	MainMenuController();
	MainMenuController(const MainMenuController&) = default;
	MainMenuController& operator=(const MainMenuController&) = default;
	MainMenuController(MainMenuController&&) = default;
	MainMenuController& operator=(MainMenuController&&) = default;
	~MainMenuController();

	void setLevelToChangeTo(Scene* pScene);

private:
	void draw2D();
	void keyPressed(AZUL_KEY key);

	void goToLevel();

private:
	DrawComponent* _pDrawComponent;
	InputComponent* _pInputComponent;

	Sprite* _pMainMenuSprite;
	std::vector<SpriteString*> _messages;
	SceneSwitcher* _pSceneSwitcher;

};
#endif // !_MainMenuController

//-----------------------------------------------------------------------------------------------------------------------------
// MainMenuController Comment Template
//-----------------------------------------------------------------------------------------------------------------------------