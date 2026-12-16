#include "CollisionComponent.h"

#include "CollidableGroup.h"
#include "CollisionDeregisterCommand.h"
#include "CollisionManager.h"
#include "CollisionRegisterCommand.h"
#include "CollisionVolumeAABB.h"
#include "CollisionVolumeBSphere.h"
#include "CollisionVolumeOBB.h"
#include "CollisionVolumeOctree.h"
#include "SceneAttorney.h"
#include "SceneManager.h"

// Update to use ONLY CollisionComponent
CollisionComponent::CollisionComponent()
	: _pCollisionVolume(nullptr), _pBSphere(new CollisionVolumeBSphere()), _pColliderModel(nullptr),
	_myCollisionTypeID(CollisionManager::ID_UNDEFINED),
	//_pCollisionRegisterCommand(new CollisionRegisterCommand(this)),
	//_pCollisionDeregisterCommand(new CollisionDeregisterCommand(this)),
	_currentRegistrationState(RegistrationState::CURRENTLY_DEREGISTERED)
{
}

CollisionComponent::~CollisionComponent()
{
	delete _pCollisionVolume;
	delete _pBSphere;
	delete _pCollisionRegisterCommand;
	delete _pCollisionDeregisterCommand;
}

//-----------------------------------------------------------------------------------------------------------------------------
// Collsion Volumes
//-----------------------------------------------------------------------------------------------------------------------------
const CollisionVolume& CollisionComponent::getCollisionVolume() const
{
	return *_pCollisionVolume;
}

void CollisionComponent::setColliderModel(Model* pColliderModel, VolumeType volumeType)
{
	_pColliderModel = pColliderModel;
	delete _pCollisionVolume;
	switch (volumeType)
	{
	case CollisionComponent::VolumeType::BSPHERE:
		_pCollisionVolume = new CollisionVolumeBSphere();
		break;
	case CollisionComponent::VolumeType::AABB:
		_pCollisionVolume = new CollisionVolumeAABB();
		break;
	case CollisionComponent::VolumeType::OBB:
		_pCollisionVolume = new CollisionVolumeOBB();
		break;
	default:
		break;
	}
}

void CollisionComponent::setColliderModel(Model* pColliderModel, VolumeHierarchyType volumeHierarchyType, int maxDepth)
{
	_pColliderModel = pColliderModel;
	delete _pCollisionVolume;
	switch (volumeHierarchyType)
	{
	case CollisionComponent::VolumeHierarchyType::OCTREE:
		_pCollisionVolume = new CollisionVolumeOctree(pColliderModel, maxDepth);
		break;
	default:
		break;
	}
}

void CollisionComponent::updateCollisionData(const Matrix& world)
{
	_pCollisionVolume->computeData(_pColliderModel, world);
	_pBSphere->computeData(_pColliderModel, world);
}

//-----------------------------------------------------------------------------------------------------------------------------
// Registration/Deregistration
//-----------------------------------------------------------------------------------------------------------------------------
void CollisionComponent::submitCollisionRegistration()
{
	assert(_currentRegistrationState == RegistrationState::CURRENTLY_DEREGISTERED);
	// Update to use ONLY CollisionComponent
	//SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pCollisionRegisterCommand);
	_currentRegistrationState = RegistrationState::PENDING_REGISTRATION;
}

void CollisionComponent::registerToScene()
{
	assert(_currentRegistrationState == RegistrationState::PENDING_REGISTRATION);
	// Update to use ONLY CollisionComponent
	//CollisionManager& collisionManager = SceneAttorney::RegistrationAccess::GetCollisionManager();
	//collisionManager.getCollisionComponentGroup(_myCollisionTypeID)->registerEntity(this, _deleteReference);
	_currentRegistrationState = RegistrationState::CURRENTLY_REGISTERED;
}

void CollisionComponent::submitCollisionDeregistration()
{
	assert(_currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED);
	// Update to use ONLY CollisionComponent
	//SceneAttorney::RegistrationAccess::SubmitCommand(SceneManager::GetCurrentScene(), _pCollisionDeregisterCommand);
	_currentRegistrationState = RegistrationState::PENDING_DEREGISTRATION;
}

bool CollisionComponent::isRegisteredForCollisions() const
{
	return _currentRegistrationState == RegistrationState::CURRENTLY_REGISTERED;
}

const CollisionVolumeBSphere& CollisionComponent::getBSphere() const
{
	return *_pBSphere;
}

void CollisionComponent::terrainCollision()
{
}

void CollisionComponent::deregisterFromScene()
{
	assert(_currentRegistrationState == RegistrationState::PENDING_DEREGISTRATION);
	// Update to use ONLY CollisionComponent
	//CollisionManager& collisionManager = SceneAttorney::RegistrationAccess::GetCollisionManager();
	//collisionManager.getCollidableGroup(_myCollisionTypeID)->deregisterEntity(_deleteReference);
	_currentRegistrationState = RegistrationState::CURRENTLY_DEREGISTERED;
}
