#ifndef CHUNKPHYSICS_H
#define CHUNKPHYSICS_H

#include "ChunkProperties.h"
#include "ChunkRestPhysics.h"
#include "StdMathBound.h"
#include "StdMathMatrix.h"

struct IObject;
struct TMatrix4;
namespace physics { struct TRigidBody; }

namespace ChunkSystem
{
struct TCachedChunkMesh;

enum TPhysicsState
{
	STATE_Moving,
	STATE_ComingToRest,
	STATE_AtRest
};

struct TPhysicsBody
{
	TPhysicsBody();
	void Reset();
	void SetupSimulation(IObject* owner);
	void UpdateSimulation(float elapsed);
	void DeleteSimulation();
	TPhysicsState GetPhysicsState() const;
	void MakeWorldMatrix(TMatrix4& world) const { m_orientation.MakeMatrix(world); world.rl = m_position; } // chunkphysics.h:51
	void MakeRenderMatrix(TMatrix4& world) const { MakeWorldMatrix(world); world.rl = world * m_pivot; } // FUNCTION: SHH 0x105028c0 // chunkphysics.h:52
	void SetPhysics(physics::TRigidBody* pPhysics);
	physics::TRigidBody* GetPhysicsRep() const { return m_collisionRep; }

protected:
	void SetupExternalPhysics(TCachedChunkMesh* chunkMesh);

public:
	TVector m_position;
	TVector m_pivot;
	TVector m_velocity;
	TVector m_angularVelocity;
	TQuat m_orientation;

protected:
	TVector m_forces;
	TRestPhysics m_restPhysics;
	physics::TRigidBody* m_collisionRep;

public:
	float m_radius;
	TBoundBox m_localBound;
	TPhysicsState m_state;
	TPhysicsProperties m_props;
	const TSharedPhysicsProperties* m_commonProps;
	IObject* m_owner;
};
}

#endif
