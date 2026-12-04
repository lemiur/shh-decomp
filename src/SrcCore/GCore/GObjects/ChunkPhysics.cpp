#include "ChunkPhysics.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "GPhysicsInterface.h"
#include "StdMathMatrix.h"























// ChunkSystem::TPhysicsBody::TPhysicsBody() // STUB: SHH 0x1050d0a0 // Needs the retail control flow and member operations.
// {

// }

// void ChunkSystem::TPhysicsBody::Reset() // STUB: SHH 0x1050d190 // Needs the retail control flow and member operations.
// {
















// }

// void ChunkSystem::TPhysicsBody::SetupSimulation(IObject* owner) // STUB: SHH 0x1050d430 // Needs the retail control flow and member operations.
// {



// }

void ChunkSystem::TPhysicsBody::DeleteSimulation() // FUNCTION: SHH 0x1050d4b0
{
	if (m_collisionRep)
	{
		physics::collision::DeletePhysicsEntity(m_collisionRep);
		m_collisionRep = 0;
	}
}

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

// void ChunkSystem::TPhysicsBody::SetupExternalPhysics(ChunkSystem::TCachedChunkMesh* chunkMesh) // STUB: SHH 0x1050d580 // Needs the retail control flow and member operations.
// {
















































// }
