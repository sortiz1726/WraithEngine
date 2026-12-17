#include "DebugRegistrationCube.h"
// include Resource Managers header files
#include "ModelManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"

// include Tools header files
#include "TimeManager.h"

// include Scene header files
#include "SceneManager.h"
#include "Scene.h"

// include Component header files
#include "UpdateComponent.h"
#include "DrawComponent.h"
#include "AlarmComponent.h"
#include "InputComponent.h"
#include "CollisionComponent.h"

DebugRegistrationCube::DebugRegistrationCube()
	: _pGraphicsObject_Cube(nullptr),
	_name("defaultName"),
	_startPosition(Vect(0, 0, 0))
{
	//-----------------------------------------------------------------------------------------------------------------------------
	// Cube
	//-----------------------------------------------------------------------------------------------------------------------------
	initializeGraphicObjectCube("Grey");
	_cubeScale.set(SCALE, _scale, _scale, _scale);
	_cubeRotation.set(IDENTITY);
	setPosition(_startPosition);
	updateWorldMatrix();

	//-----------------------------------------------------------------------------------------------------------------------------
	// Register to Current Scene
	//-----------------------------------------------------------------------------------------------------------------------------
	_pDrawComponent = AddNewComponent<DrawComponent>();
	_pDrawComponent->setCallback([this]() { draw(); });

	_pAlarmComponent0 = AddNewComponent<AlarmComponent>();
	_pAlarmComponent0->setCallback([this]() { alarm0(); });
	_pAlarmComponent0->submitRegistration(3.0f);

	_pAlarmComponent1 = AddNewComponent<AlarmComponent>();
	_pAlarmComponent1->setCallback([this]() { alarm1(); });

	_pAlarmComponent2 = AddNewComponent<AlarmComponent>();
	_pAlarmComponent2->setCallback([this]() { alarm2(); });

	setCanDraw(true);

	Trace::out("DebugRegistrationCube: "); 
	_pCollisionComponent = AddNewComponent<CollisionComponent>();
	_pCollisionComponent->setCollidableGroup<DebugRegistrationCube>();

	_pInputComponent = AddNewComponent<InputComponent>();
	_pInputComponent->setkeyPressedCallback([this](AZUL_KEY key) { keyPressed(key); });
	_pInputComponent->setkeyReleasedCallback([this](AZUL_KEY key) { keyReleased(key); });
}

DebugRegistrationCube::DebugRegistrationCube(const Vect& startPosition)
	: DebugRegistrationCube()
{
	setPosition(startPosition);
	updateWorldMatrix();
}

DebugRegistrationCube::DebugRegistrationCube(const std::string& name, const std::string& colorTextureName, const Vect& startPosition, const Vect& moveDirection)
	: _name(name),
	_startPosition(startPosition),
	_moveDirection(moveDirection)
{
	//-----------------------------------------------------------------------------------------------------------------------------
	// Cube
	//-----------------------------------------------------------------------------------------------------------------------------
	initializeGraphicObjectCube(colorTextureName);
	_cubeScale.set(SCALE, _scale, _scale, _scale);
	_cubeRotation.set(IDENTITY);
	updateWorldMatrix();

	//-----------------------------------------------------------------------------------------------------------------------------
	// Register to Current Scene
	//-----------------------------------------------------------------------------------------------------------------------------
	_pCollisionComponent = AddNewComponent<CollisionComponent>();
	_pCollisionComponent->setCollidableGroup<DebugRegistrationCube>();
	setCanUpdate(true);
	setCanDraw(true);
	setCanCollide(true);

	_pInputComponent = AddNewComponent<InputComponent>();
	_pInputComponent->setkeyPressedCallback([this](AZUL_KEY key) { keyPressed(key); });
	_pInputComponent->setkeyReleasedCallback([this](AZUL_KEY key) { keyReleased(key); });
	_pInputComponent->submitKeyRegistration(AZUL_KEY::KEY_A, InputEvent::KEY_PRESS);
	_pInputComponent->submitKeyRegistration(AZUL_KEY::KEY_D, InputEvent::KEY_RELEASE);
	_pInputComponent->submitKeyRegistration(AZUL_KEY::KEY_RIGHT_SHIFT, InputEvent::KEY_PRESS);

	_pCollisionComponent->setColliderModel(_pGraphicsObject_Cube->getModel(), CollisionComponent::VolumeType::BSPHERE);

	_pUpdateComponent = AddNewComponent<UpdateComponent>();
	_pUpdateComponent->setCallback([this](){ update(); });

	_pDrawComponent = AddNewComponent<DrawComponent>();
	_pDrawComponent->setCallback([this]() { draw(); });

	_pAlarmComponent0 = AddNewComponent<AlarmComponent>();
	_pAlarmComponent0->setCallback([this]() { alarm0(); });
	_pAlarmComponent0->submitRegistration(_updateToggleAlarmTime);

	_pAlarmComponent1 = AddNewComponent<AlarmComponent>();
	_pAlarmComponent1->setCallback([this]() { alarm1(); });
	_pAlarmComponent1->submitRegistration(_drawToggleAlarmTime);

	_pAlarmComponent2 = AddNewComponent<AlarmComponent>();
	_pAlarmComponent2->setCallback([this]() { alarm2(); });
	_pAlarmComponent1->submitRegistration(_resetPositionAlarmTime);
}

DebugRegistrationCube::~DebugRegistrationCube()
{
	//Trace::out("\n-----------------------------------------\n");
	//Trace::out("DebugRegistrationCube: Destructor Called\n");
	delete _pGraphicsObject_Cube;
}

void DebugRegistrationCube::initializeGraphicObjectCube(const std::string& colorTextureName)
{
	// Load Assets
	Model* pCubeModel = ModelManager::GetModel("UnitCube");
	ShaderObject* pLightedTextureShader = ShaderManager::GetDefaultShader(ShaderManager::DefaultShader::LIGHTED_TEXTURE);
	Texture* pCubeTexture = TextureManager::GetTexture(colorTextureName);

	// Set Up Lights
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);

	// Create Graphics Object
	_pGraphicsObject_Cube = new GraphicsObject_TextureLight(pCubeModel, pLightedTextureShader, pCubeTexture, LightColor, LightPos);
}

void DebugRegistrationCube::setPosition(const Vect& position)
{
	_cubePosition.set(position);
}


//-----------------------------------------------------------------------------------------------------------------------------
// Update
//-----------------------------------------------------------------------------------------------------------------------------
void DebugRegistrationCube::update()
{
	updateDebugRegistrationCube();
	_pCollisionComponent->updateCollisionData(_pGraphicsObject_Cube->getWorld());
}

void DebugRegistrationCube::updateDebugRegistrationCube()
{
	moveCube(_moveDirection);
	rotateCube(_cubeRotationSpeed);
	updateWorldMatrix();
}

void DebugRegistrationCube::moveCube(const Vect& moveDirection)
{
	_cubePosition += moveDirection * _cubeTransSpeed * TimeManager::GetElaspedFrameTimeInSeconds();
}

void DebugRegistrationCube::rotateCube(float rotationOffset)
{
	_cubeRotation *= Matrix(ROT_Y, rotationOffset);
}

void DebugRegistrationCube::updateWorldMatrix()
{
	Matrix world = _cubeScale * _cubeRotation * Matrix(TRANS, _cubePosition);
	_pGraphicsObject_Cube->SetWorld(world);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Draw
//-----------------------------------------------------------------------------------------------------------------------------
void DebugRegistrationCube::draw()
{
	Camera* pCamera = SceneManager::GetCurrentScene()->getCurrentCamera();
	_pGraphicsObject_Cube->Render(pCamera);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Alarm
//-----------------------------------------------------------------------------------------------------------------------------
void DebugRegistrationCube::alarm0()
{
	float timeDelay = _updateToggleAlarmTime;
	//Trace::out("DebugRegistrationCube: (%s) Alarm0 triggered, will trigger again in %f\n", _name.c_str(), timeDelay);
	toggleUpdate();
	_pAlarmComponent0->submitRegistration(timeDelay);
}

void DebugRegistrationCube::toggleUpdate()
{
	setCanUpdate(!_canUpdate);
}

void DebugRegistrationCube::setCanUpdate(bool canUpdate)
{
	_canUpdate = canUpdate;
	if (_canUpdate)
	{
		//Trace::out("DebugRegistrationCube: (%s) Register Update\n", _name.c_str());

		_pUpdateComponent->submitRegistration();
	}
	else
	{
		//Trace::out("DebugRegistrationCube: (%s) Deregister Update\n", _name.c_str());
		_pUpdateComponent->submitDeregistration();
	}
}

void DebugRegistrationCube::alarm1()
{
	float timeDelay = _drawToggleAlarmTime;
	//Trace::out("DebugRegistrationCube: (%s) Alarm1 triggered, will trigger again in %f\n", _name.c_str(), timeDelay);
	toggleDraw();
	_pAlarmComponent1->submitRegistration(timeDelay);
}

void DebugRegistrationCube::toggleDraw()
{
	setCanDraw(!_canDraw);
}

void DebugRegistrationCube::setCanDraw(bool canDraw)
{
	_canDraw = canDraw;
	if (_canDraw)
	{
		//Trace::out("DebugRegistrationCube: (%s) deregister Update\n", _name.c_str());
		_pDrawComponent->submitDrawRegistration();
	}
	else
	{
		//Trace::out("DebugRegistrationCube: (%s) register Update\n", _name.c_str());
		_pDrawComponent->submitDrawDeregistration();
	}
}

void DebugRegistrationCube::alarm2()
{
	float timeDelay = _resetPositionAlarmTime;
	//Trace::out("DebugRegistrationCube: (%s) Alarm2 triggered, will trigger again in %f\n", _name.c_str(), timeDelay);
	setPosition(_startPosition);
	_pAlarmComponent2->submitRegistration(timeDelay);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Keyboard Input
//-----------------------------------------------------------------------------------------------------------------------------
void DebugRegistrationCube::keyPressed(AZUL_KEY key)
{
	switch (key)
	{
	case AZUL_KEY::KEY_RIGHT_SHIFT:
		toggleCollision();
		break;
	case AZUL_KEY::KEY_A:
		//Trace::out("DebugRegistrationCube: A pressed\n");
		break;
	case AZUL_KEY::KEY_D:
		//Trace::out("DebugRegistrationCube: D pressed SHOULD NOT HAPPEN!\n");
		assert(false);
		break;
	default:
		//Trace::out("DebugRegistrationCube: Some other key was released SHOULD NOT HAPPEN!\n");
		assert(false);
		break;
	}
}

void DebugRegistrationCube::toggleCollision()
{
	setCanCollide(!_canCollide);
}

void DebugRegistrationCube::setCanCollide(bool canCollide)
{
	_canCollide = canCollide;

	if (_canCollide)
	{
		Trace::out("DebugRegistrationCube: (%s) register collision\n", _name.c_str());
		_pCollisionComponent->submitCollisionRegistration();
	}
	else
	{
		Trace::out("DebugRegistrationCube: (%s) deregister collision\n", _name.c_str());
		_pCollisionComponent->submitCollisionDeregistration();
	}
}

const std::string& DebugRegistrationCube::getName() const
{
	return _name;
}

void DebugRegistrationCube::keyReleased(AZUL_KEY key)
{
	switch (key)
	{
	case AZUL_KEY::KEY_D:
		//Trace::out("DebugRegistrationCube: D release\n");
		break;
	case AZUL_KEY::KEY_A:
		//Trace::out("DebugRegistrationCube: A release SHOULD NOT HAPPEN!\n");
		assert(false);
		break;
	default:
		//Trace::out("DebugRegistrationCube: Some other key was released SHOULD NOT HAPPEN!\n");
		assert(false);
		break;
	}
}

void DebugRegistrationCube::collision(DebugRegistrationCube* pCube)
{
	assert(pCube != this);
	Trace::out("DebugRegistrationCube_collision(DebugCube): (%s) collided with (%s)\n", getName().c_str(), pCube->getName().c_str());
}

void DebugRegistrationCube::printCurrentTime() const
{
	Trace::out("DebugRegistrationCube: (%s) current time %f\n", _name.c_str(), TimeManager::GetTimeInSeconds());
}