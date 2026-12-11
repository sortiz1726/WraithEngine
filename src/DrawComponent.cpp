#include "DrawComponent.h"

#include "SceneManager.h"
#include "Scene.h"
#include "SceneAttorney.h"
#include "DrawRegistrationCommand.h"
#include "DrawDeregistrationCommand.h"
#include "Draw2DRegistrationCommand.h"
#include "Draw2DDeregistrationCommand.h"

DrawComponent::DrawComponent()
	: _pDrawRegistrationCommand(new DrawRegistrationCommand(this)),
	_pDrawDeregistrationCommand(new DrawDeregistrationCommand(this)),
	_currentRegistrationState(RegistrationState::CURRENTLY_DEREGISTERED),
	_pDraw2DRegistrationCommand(new Draw2DRegistrationCommand(this)),
	_pDraw2DDeregistrationCommand(new Draw2DDeregistrationCommand(this)),
	_currentRegistrationState2D(RegistrationState::CURRENTLY_DEREGISTERED)
{
}

DrawComponent::~DrawComponent()
{
	DrawComponent::DebugPrint("Destructor Called");
	delete _pDrawRegistrationCommand;
	delete _pDrawDeregistrationCommand;
	delete _pDraw2DRegistrationCommand;
	delete _pDraw2DDeregistrationCommand;
}

//-----------------------------------------------------------------------------------------------------------------------------
//  Registration/Deregistration
//-----------------------------------------------------------------------------------------------------------------------------
void DrawComponent::submitDrawRegistration()
{
	assert(_currentRegistrationState == RegistrationState::CURRENTLY_DEREGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pDrawRegistrationCommand);
	_currentRegistrationState = RegistrationState::PENDING_REGISTRATION;
}

void DrawComponent::registerToScene()
{
	assert(_currentRegistrationState == RegistrationState::PENDING_REGISTRATION);
	SceneAttorney::RegistrationAccess::RegisterEntity(SceneManager::GetCurrentScene(), this);
	_currentRegistrationState = RegistrationState::CURRENTLY_REGISTERED;
}

void DrawComponent::submitDrawDeregistration()
{
	assert(_currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pDrawDeregistrationCommand);
	_currentRegistrationState = RegistrationState::PENDING_DEREGISTRATION;
}

void DrawComponent::deregisterFromScene()
{
	assert(_currentRegistrationState == RegistrationState::PENDING_DEREGISTRATION);
	SceneAttorney::RegistrationAccess::DeregisterEntity(SceneManager::GetCurrentScene(), this);
	_currentRegistrationState = RegistrationState::CURRENTLY_DEREGISTERED;
}

// ---> For 2D registration
void DrawComponent::submitDraw2DRegistration()
{
	assert(_currentRegistrationState2D == RegistrationState::CURRENTLY_DEREGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pDraw2DRegistrationCommand);
	_currentRegistrationState2D = RegistrationState::PENDING_REGISTRATION;
}

void DrawComponent::register2DToScene()
{
	assert(_currentRegistrationState2D == RegistrationState::PENDING_REGISTRATION);
	SceneAttorney::RegistrationAccess::Register2DEntity(SceneManager::GetCurrentScene(), this);
	_currentRegistrationState2D = RegistrationState::CURRENTLY_REGISTERED;
}

void DrawComponent::deregister2DFromScene()
{
	assert(_currentRegistrationState2D == RegistrationState::PENDING_DEREGISTRATION);
	SceneAttorney::RegistrationAccess::Deregister2DEntity(SceneManager::GetCurrentScene(), this);
	_currentRegistrationState2D = RegistrationState::CURRENTLY_DEREGISTERED;
}

void DrawComponent::submitDraw2DDeregistration()
{
	assert(_currentRegistrationState2D == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pDraw2DDeregistrationCommand);
	_currentRegistrationState2D = RegistrationState::PENDING_DEREGISTRATION;
}

bool DrawComponent::isRegisteredForDraw() const
{
	return _currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED;
}


bool DrawComponent::isRegisteredForDraw2D() const
{
	return _currentRegistrationState2D == RegistrationState::CURRENTLY_REGISTERED;
}

//-----------------------------------------------------------------------------------------------------------------------------
// Setter/Getter Terminate Reference
//-----------------------------------------------------------------------------------------------------------------------------
void DrawComponent::setDeleteReference(const DrawableManager::StorageListReference& deleteReference)
{
	_deleteReference = deleteReference;
}

DrawableManager::StorageListReference DrawComponent::getDeleteReference() const
{
	return _deleteReference;
}

void DrawComponent::setDeleteReference2D(const Drawable2DManager::StorageListReference& deleteReference2D)
{
	_deleteReference2D = deleteReference2D;
}

Drawable2DManager::StorageListReference DrawComponent::getDeleteReference2D() const
{
	return _deleteReference2D;
}

void DrawComponent::draw()
{
	_callback();
}

void DrawComponent::draw2D()
{
	_callback2D();
}


//-----------------------------------------------------------------------------------------------------------------------------
// For personal debugging
//-----------------------------------------------------------------------------------------------------------------------------

const std::string DrawComponent::DEBUG_TITLE_MESSAGE = "DrawComponent_DEBUG: ";

void DrawComponent::DebugPrint(const std::string& message)
{
	(void(message));
#if DrawComponent_DEBUG
	if (message.size() == 0)
	{
		Trace::out("\n");
	}
	else
	{
		std::string finalMessage = DrawComponent::DEBUG_TITLE_MESSAGE + message + std::string("\n");
		Trace::out("%s", finalMessage.c_str());
	}
#endif // !DrawComponent_DEBUG
}
