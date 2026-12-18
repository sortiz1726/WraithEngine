#ifndef _Reticle
#define _Reticle

#include "GameObject.h"

class Sprite;

class Reticle : public GameObject
{
public:
	Reticle();
	Reticle(const Reticle&) = default;
	Reticle& operator=(const Reticle&) = default;
	Reticle(Reticle&&) = default;
	Reticle& operator=(Reticle&&) = default;
	~Reticle();

private:
	void draw2D();

private:
	DrawComponent* _pDrawComponent;
	Sprite* _pReticleSprite;

};
#endif // !_Reticle

//-----------------------------------------------------------------------------------------------------------------------------
// Reticle Comment Template
//-----------------------------------------------------------------------------------------------------------------------------