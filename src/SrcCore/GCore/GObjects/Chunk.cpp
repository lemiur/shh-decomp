#include "RenderAPI.h"
#include "ChunkSystem.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "Scene/RndScene.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "GPhysicsData.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"
#include "../../GMesh/GMMesh.h"
#include "Geometry/rndModel.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "RndModel.hpp"
// flags: /D RND_EXTERNAL
#include "XMLHeader.h"
#include "VariableOperationNames.h"


// Stores the effect settings; the effect itself is only spawned by Start.
ChunkSystem::TChunkEffect::TChunkEffect(const ChunkSystem::TChunkEffectProperties& props) // FUNCTION: SHH 0x10500c50
	: m_active(false), m_fx(0), m_props(props)
{}
// Releases the effect, if one was spawned.
ChunkSystem::TChunkEffect::~TChunkEffect() // FUNCTION: SHH 0x10500c90
{
	if (m_fx)
	{
		IFXHandleManager::ReleaseHandle(m_fx, false);
		m_fx = 0;
	}
}
// Triggers the effect at the chunk's position, spawning it on first use.
void ChunkSystem::TChunkEffect::Start(const ChunkSystem::TChunk* chunk) // FUNCTION: SHH 0x10500d00
{
	if (!m_fx)
		m_fx = IFXHandleManager::SpawnHandle(m_props.m_fxId, 0);

	if (m_fx)
	{
		TMatrix4 chunkWorld;
		chunk->MakeWorldMatrix(chunkWorld);
		m_fx->SetPosition(chunkWorld);
		m_fx->ProcEvent(TFXEvent(PEM_TRIGGER));
	}
	m_active = true;
}
// Lets the effect end but keeps it, so that Start can trigger it again.
void ChunkSystem::TChunkEffect::Stop() // FUNCTION: SHH 0x10500db0
{
	if (m_fx)
		m_fx->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	m_active = false;
}
// Ends the effect and releases it.
void ChunkSystem::TChunkEffect::Kill() // FUNCTION: SHH 0x10500df0
{
	if (m_fx)
	{
		m_fx->ProcEvent(TFXEvent(PEM_UNTRIGGER));
		IFXHandleManager::ReleaseHandle(m_fx, false);
		m_fx = 0;
	}

	m_active = false;
}
// Moves the effect along with the chunk. Returns false when there is no effect or its time is up.
bool ChunkSystem::TChunkEffect::Tick(float elapsed, const ChunkSystem::TChunk* chunk) // FUNCTION: SHH 0x10500e50
{
	if (!m_fx)
		return false;

	if (m_active)
	{
		TMatrix4 chunkWorld;
		chunk->MakeWorldMatrix(chunkWorld);
		m_fx->SetPosition(chunkWorld);

		if (m_props.m_lifetime > 0.0)
		{
			m_props.m_lifetime -= elapsed;
			if (m_props.m_lifetime <= 0.0)
			{
				m_fx->ProcEvent(TFXEvent(PEM_UNTRIGGER));
				IFXHandleManager::ReleaseHandle(m_fx, false);
				m_fx = 0;
				return false;
			}
		}
	}

	return true;
}
// Starts in the reset state, without a mesh or effects, as an unused entry of the chunk pool.
ChunkSystem::TChunk::TChunk() // FUNCTION: SHH 0x10500f50
	: m_pMeshRef(0), m_chunkEffect(0), m_collideChunkEffect(0)
{
	Reset();
	m_chunkID = -1;
}
void ChunkSystem::TChunk::Reset() // FUNCTION: SHH 0x10500fe0
{
	DeleteSimulation();








	m_alpha = 1.0f;
	m_lifetime = 2.0f;
	m_timeAlive = 0.0f;
	m_fadeElapsed = 0.0f;
	m_fadeTime = 1.0f;
	m_flags = 3;
	m_meshHandle = -1;
	m_timerEnabled = true;
	if (m_pMeshRef)
	{
		m_pMeshRef->MarkForDeletion();
		m_pMeshRef = 0;
	}
	delete m_chunkEffect;
	m_chunkEffect = 0;
	delete m_collideChunkEffect;
	m_collideChunkEffect = 0;
	m_overridePhysics = false;
	m_overrideColor.Set(1.0f, 1.0f, 1.0f);
	TPhysicsSim::Reset();
	if (m_collideChunkEffect)
		m_collideChunkEffect->Kill();
}
// Clears the owner, sets the radius if needed, and starts the effect unless the chunk is frozen.
void ChunkSystem::TChunk::Event_Spawned() // FUNCTION: SHH 0x105011c0
{
	SetupSimulation(0);

	if (!(m_flags & 0x20))
	{
		if (m_chunkEffect)
			m_chunkEffect->Start(this);
	}
}
// Releases the physics body, the mesh and the effects.
void ChunkSystem::TChunk::Event_Delete() // FUNCTION: SHH 0x10501210
{
	DeleteSimulation();
	if (m_pMeshRef)
	{
		m_pMeshRef->MarkForDeletion();
		m_pMeshRef = 0;
	}

	delete m_chunkEffect;
	m_chunkEffect = 0;

	delete m_collideChunkEffect;
	m_collideChunkEffect = 0;
}
// Starts the collision effect when the chunk hits something, unless the effect is still running.
void ChunkSystem::TChunk::Event_Bump(const TEventParams_Bump& params) // FUNCTION: SHH 0x10501300
{
	if (m_collideChunkEffect && !m_collideChunkEffect->IsActive())
		m_collideChunkEffect->Start(this);
}

// Ages the chunk, fades it out after its lifetime, and marks it as expired once it is invisible. Also updates
// its movement, effects and mesh. A frozen chunk does nothing.
void ChunkSystem::TChunk::Tick(float elapsed) // FUNCTION: SHH 0x10501350
{


	if (!(m_flags & 0x20))
	{
	if (m_timerEnabled)
		m_timeAlive += elapsed;

	if (m_flags & 0x10000)
	{
		m_fadeElapsed += elapsed;
		m_alpha = MClamp(1.0f - (m_fadeElapsed / m_fadeTime), 0.0f, 1.0f);
		if (m_fadeElapsed >= m_fadeTime)
			m_flags |= 0x20000;
	}
	else
	{
		const bool landBeforeFade = (m_flags & 1);

		if (m_timerEnabled && m_lifetime != 0.0f)
		{
			if (m_timeAlive >= m_lifetime)
			{
				m_flags |= 0x10000;
				m_fadeElapsed = m_timeAlive - m_lifetime;
			}
		}
	}

	if (!m_overridePhysics)
		UpdateSimulation(elapsed);

	if (m_chunkEffect)
	{
		if (!m_chunkEffect->Tick(elapsed, this))
		{
			delete m_chunkEffect;
			m_chunkEffect = 0;
		}
	}

	if (m_collideChunkEffect && m_collideChunkEffect->IsActive())
	{
		if (!m_collideChunkEffect->Tick(elapsed, this))
		{
			m_collideChunkEffect->Kill();
		}
	}


	if (m_pMeshRef)
	{
		TMatrix4 chunkWorld(true);
		MakeRenderMatrix(chunkWorld);

		if (chunkWorld.ValidNumbers())
		{
			m_pMeshRef->SetWorldTransform(chunkWorld, TVector::ZERO);
			m_pMeshRef->VisualHint_Tint(m_alpha, TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
		}
	}
	}
}
// Adds the chunk's mesh to the render list; elapsed is not used.
void ChunkSystem::TChunk::SetForRender(float elapsed) // FUNCTION: SHH 0x105017f0
{


	if (m_pMeshRef)
		m_pMeshRef->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
}

// Gives the chunk a mesh from the chunk mesh cache, replacing the old one, and places it at the chunk's current
// position.
void ChunkSystem::TChunk::AssignMesh(int meshHandle) // FUNCTION: SHH 0x10501830
{
	m_meshHandle = meshHandle;
	TCachedChunkMesh* pMesh = IChunkSystemManager::Instance()->GetChunkMesh(m_meshHandle);

	TResource<TRndModel> pIF = pMesh->GetMesh()->m_pModel;
	SetupMeshBounds(pMesh->GetMeshIndex(), pIF);
	if (m_pMeshRef)
	{
		m_pMeshRef->MarkForDeletion();
		m_pMeshRef = 0;
	}
	m_pMeshRef = new TRndMeshRef(pIF->GetName(), pIF->GetMesh(pMesh->GetMeshIndex())->GetName());
	TMatrix4 chunkWorld(true);
	MakeRenderMatrix(chunkWorld);
	if (chunkWorld.ValidNumbers())
	{
		m_pMeshRef->SetWorldTransform(chunkWorld, TVector::ZERO);
		m_pMeshRef->VisualHint_Tint(m_alpha, TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
	}
}
// Moves the chunk's pivot to the centre of its mesh, so that it turns around its middle.
void ChunkSystem::TChunk::SetupMeshBounds(unsigned short meshIndex, TResource<TRndModel>& meshIF) // FUNCTION: SHH 0x10501b80
{
	meshIF->GetLocalBoundBox(meshIndex, m_localBound);

	m_pivot = -m_localBound.GetCenter();

	TMatrix4 world;
	MakeWorldMatrix(world);
	m_position = world * m_localBound.GetCenter();

	m_localBound.m_vMin += m_pivot;
	m_localBound.m_vMax += m_pivot;
}
// Sets the number of seconds until the chunk starts to fade; 0 means never.
void ChunkSystem::TChunk::SetLifetime(float time) // FUNCTION: SHH 0x10501ea0
{
	m_lifetime = time;
}
// Freezes or releases the chunk; a frozen chunk stops moving, ageing and showing its effect.
void ChunkSystem::TChunk::Freeze(bool freeze) // FUNCTION: SHH 0x10501ec0
{
	if (((m_flags & 0x20) > 0) == freeze)
		return;
	if (freeze)
	{
		m_flags |= 0x20;
		if (m_chunkEffect)
			m_chunkEffect->Stop();
	}
	else
	{
		m_flags &= ~0x20;
		if (m_chunkEffect)
			m_chunkEffect->Start(this);
	}
}

// Draws the chunk's axes and bounding box, and a red sphere when it has no mesh.
void ChunkSystem::TChunk::Render_Debug() // FUNCTION: SHH 0x10501f60
{


	TMatrix4 world;
	MakeWorldMatrix(world);
	if (m_meshHandle == -1)
	{
		TRnd3DPrim::Sphere(world, m_radius, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 8, 8, true, false, -1);
	}



	TRnd3DPrim::Matrix(world, 10.0f, 1.0f);



	{
		TVector delta = m_localBound.m_vMax - m_localBound.m_vMin;
		TRnd3DPrim::Box(world, delta.x, delta.y, delta.z, TRGBA(1.0f, 0.0f, 1.0f, 1.0f), true, false, -1);
	}


}
// Draws a sphere around the chunk: red while it moves, green at rest (yellow is for an unused state).
void ChunkSystem::TChunk::Render_Bounds() // FUNCTION: SHH 0x10502130
{


	TMatrix4 world;
	MakeWorldMatrix(world);
	TRGBA m_color(0.2f, 1.0f, 0.0f, 0.0f);
	if (m_state == STATE_ComingToRest)
		m_color.Set(0.2f, 1.0f, 1.0f, 0.0f);
	else if (m_state == STATE_AtRest)
		m_color.Set(0.2f, 0.0f, 1.0f, 0.0f);

	TRnd3DPrim::Sphere(world, m_radius, m_color, 8, 8, true, false, -1);

}
// Creates the physics body for the chunk's mesh; a frozen chunk gets a fixed one.
void ChunkSystem::TChunk::SetupExternalPhysics() // FUNCTION: SHH 0x10502260
{
	if (m_meshHandle == -1)
		return;




	IChunkSystemManager* pManager = IChunkSystemManager::Instance();
	TCachedChunkMesh* pMesh = pManager->GetChunkMesh(m_meshHandle);

	TPhysicsSim::SetupExternalPhysics(pMesh);

	if (m_flags & 0x20)
	{
		m_collisionRep->SetMotionType(physics::TRigidBodyProps::Fixed);
		m_collisionRep->SetWorldTransform(m_collisionRep->GetWorldTransform());
	}
}





namespace ChunkSystem { struct TCachedChunkMesh; }

// FUNCTION: SHH 0x10502990 ?At@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QBEABQAUTCachedChunkMesh@ChunkSystem@@H@Z


