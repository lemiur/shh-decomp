#include "ChunkSystem.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "GPhysicsData.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"












ChunkSystem::TChunkEffect::TChunkEffect(const ChunkSystem::TChunkEffectProperties& props) // FUNCTION: SHH 0x10500c50
	: m_active(false), m_fx(0), m_props(props)
{}

ChunkSystem::TChunkEffect::~TChunkEffect() // FUNCTION: SHH 0x10500c90
{
	if (m_fx)
	{
		IFXHandleManager::ReleaseHandle(m_fx, false);
		m_fx = 0;
	}
}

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

void ChunkSystem::TChunkEffect::Stop() // FUNCTION: SHH 0x10500db0
{
	if (m_fx)
		m_fx->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	m_active = false;
}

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

void ChunkSystem::TChunk::Event_Spawned() // FUNCTION: SHH 0x105011c0
{
	SetupSimulation(0);

	if (!(m_flags & 0x20))
	{
		if (m_chunkEffect)
			m_chunkEffect->Start(this);
	}
}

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

void ChunkSystem::TChunk::Event_Bump(const TEventParams_Bump& params) // FUNCTION: SHH 0x10501300
{
	if (m_collideChunkEffect && !m_collideChunkEffect->IsActive())
		m_collideChunkEffect->Start(this);
}



// void ChunkSystem::TChunk::Tick(float elapsed) // STUB: SHH 0x10501350 // Not written yet.
// {





























































// }

void ChunkSystem::TChunk::SetForRender(float elapsed) // FUNCTION: SHH 0x105017f0
{


	if (m_pMeshRef)
		m_pMeshRef->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
}



// void ChunkSystem::TChunk::AssignMesh(int meshHandle) // STUB: SHH 0x10501830 // Not written yet.
// {
















// }

// void ChunkSystem::TChunk::SetupMeshBounds(unsigned short meshIndex, TResource<TRndModel>& meshIF) // STUB: SHH 0x10501b80 // Not written yet.
// {









// }

void ChunkSystem::TChunk::SetLifetime(float time) // FUNCTION: SHH 0x10501ea0
{
	m_lifetime = time;
}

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


// void ChunkSystem::TChunk::Render_Debug() // STUB: SHH 0x10501f60 // Not written yet.
// {


















// }

// void ChunkSystem::TChunk::Render_Bounds() // STUB: SHH 0x10502130 // Not written yet.
// {












// }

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

template ChunkSystem::TCachedChunkMesh* const& TArray<ChunkSystem::TCachedChunkMesh*>::At(int)const ;
