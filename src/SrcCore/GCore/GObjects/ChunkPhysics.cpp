#include "RenderAPI.h"
#include "ChunkPhysics.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "GPhysicsInterface.h"
#include "StdMathMatrix.h"
#include "ChunkSystem.h"
#include "../../GMesh/GMMesh.h"
#include "RndModel.hpp"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokShapes.h"
namespace ChunkSystem { static TSharedPhysicsProperties m_globalProps; }




















// Starts at the origin, without a physics body, using the default shared properties.
ChunkSystem::TPhysicsBody::TPhysicsBody() // FUNCTION: SHH 0x1050d0a0
{
	Reset();
}
// Clears the position, motion and size. Only forgets the physics body; DeleteSimulation frees it.
void ChunkSystem::TPhysicsBody::Reset() // FUNCTION: SHH 0x1050d190
{
	m_state = STATE_Moving;
	m_radius = 0.0f;
	m_position.x = 0.0f; m_position.y = 0.0f; m_position.z = 0.0f;
	m_pivot.Zero();
	m_forces.Zero();
	m_velocity.Zero();
	m_angularVelocity.Zero();
	m_orientation.Identity();
	m_localBound.m_vMin.Set(-m_radius, -m_radius, -m_radius);
	m_localBound.m_vMax.Set(m_radius, m_radius, m_radius);
	m_restPhysics.Reset();
	m_props.Reset();
	m_commonProps = &m_globalProps;
	m_owner = 0;
	m_collisionRep = 0;
}
// Stores the owner and, if no radius is set yet, takes it from the size of the bounding box.
void ChunkSystem::TPhysicsBody::SetupSimulation(IObject* owner) // FUNCTION: SHH 0x1050d430
{
	m_owner = owner;
	if (m_radius == 0.0)
		m_radius = ((m_localBound.m_vMax - m_localBound.m_vMin) * 0.5f).Length();
}
// Removes the physics body from the simulation, if there is one.
void ChunkSystem::TPhysicsBody::DeleteSimulation() // FUNCTION: SHH 0x1050d4b0
{
	if (m_collisionRep)
	{
		physics::collision::DeletePhysicsEntity(m_collisionRep);
		m_collisionRep = 0;
	}
}
// Copies the position and rotation from the physics body, and notes when it has come to rest.
void ChunkSystem::TPhysicsBody::UpdateSimulation(float elapsed) // FUNCTION: SHH 0x1050d4f0
{
	if (!m_collisionRep)
		return;

	TMatrix4 world = m_collisionRep->GetWorldTransform();
	m_position = world.rl;
	m_orientation.Set(world);

	if (!m_collisionRep->IsActive())
		m_state = STATE_AtRest;
}
// Creates the physics body from the mesh's collision data, or else as a box of the chunk's size.
void ChunkSystem::TPhysicsBody::SetupExternalPhysics(ChunkSystem::TCachedChunkMesh* chunkMesh) // FUNCTION: SHH 0x1050d580 // MATCH-PENDING: R17, the code-free `if (0) {}` stands where X360 _d lines 103-109 have no code; without it the registers after CreateRigidBodyFromData rotate one step off
{
	if (m_collisionRep)
		return;

	physics::TRigidBodyProps props(PHYSICS_CLASS_DEBRIS);

	props.m_data.m_angularDamping = 0.2f;
	props.m_data.m_linearDamping = (1.0 - m_commonProps->m_gravityScale) * 9.8f;

	TMatrix4 world = MMatrixFromQuat(m_orientation);
	world.rl = m_position;

	TVector offset(0.0f, 0.0f, 0.0f); // NOTE: Original dead store on PDB line 98 (R36).

	IChunkSystemManager* pMgr = IChunkSystemManager::Instance();
	if (chunkMesh && chunkMesh->GetMesh() && chunkMesh->GetMesh()->m_pCollisionFileData.IsPtrValid())
	{
		TRndMeshStatic* pMesh = chunkMesh->GetMesh()->m_pModel->GetMesh(chunkMesh->GetMeshIndex());
		if (pMesh)
		{
			m_collisionRep = pMgr->GetPhysics()->CreateRigidBodyFromData(pMesh->GetName(), props, chunkMesh->GetMesh()->m_pCollisionFileData.GetPtr());
		}
	}
	if (0) {}
	if (!m_collisionRep)
	{
		props.m_data.m_mass = m_props.m_mass;
		props.m_data.m_restitution = m_commonProps->m_frictionFactor;
		props.m_data.m_options |= physics::TRigidBodyData::CalculateMass;

		TVector extents = (m_localBound.m_vMax - m_localBound.m_vMin) * 0.5f;
		if (extents.x <= 0.1f) extents.x = 0.1f;
		if (extents.y <= 0.1f) extents.y = 0.1f;
		if (extents.z <= 0.1f) extents.z = 0.1f;

		physics::TBoxProps box(extents);
		m_collisionRep = physics::collision::CreateRigidBody(static_cast<IObject*>(IChunkSystemManager::GetSingleton()), props, physics::CreateShape(box, m_localBound.GetCenter(), physics::TShapeProps()));
	}

	m_collisionRep->Disable();
	m_collisionRep->SetWorldTransform(world);
	m_collisionRep->Enable();

	m_collisionRep->SetLinearVelocity(m_velocity);
	m_collisionRep->SetAngularVelocity(m_angularVelocity);
}
