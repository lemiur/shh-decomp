#ifndef CHUNK_H
#define CHUNK_H

#include "ChunkPhysics.h"

struct TEventParams_Bump;
struct TFXHandle;
struct TMatrix4;
struct TRndMeshRef;
struct TRndModel;
template <class T> struct TResource;

namespace ChunkSystem
{
struct IChunkSystemManager;
struct TChunkPool;
struct TChunk;

struct TChunkEffect
{
	TChunkEffect(const TChunkEffectProperties& props);
	~TChunkEffect();
	void Start(const TChunk* chunk);
	void Stop();
	void Kill();
	bool Tick(float elapsed, const TChunk* chunk);
	bool IsActive() const { return m_active; } // chunk.h:30

private:
	bool m_active;
	TFXHandle* m_fx;
	TChunkEffectProperties m_props;
};

struct TEventParams_ChunkBump;
struct TEventOutput_ChunkBump;

struct TChunk : public TPhysicsBody
{
	typedef TPhysicsBody TPhysicsSim;

	void Reset();
	void Tick(float elapsed);
	void Render_Debug();
	void Render_Bounds();
	void Event_Spawned();
	void Event_Delete();
	void Event_Bump(const TEventParams_Bump& params);
	void Event_ChunkBump(const TEventParams_ChunkBump& params, TEventOutput_ChunkBump& output);
	void AssignMesh(int meshHandle);
	void SetupMeshBounds(unsigned short meshIndex, TResource<TRndModel>& meshIF);
	void SetLifetime(float time);
	void MakeWorldMatrix(TMatrix4& world) const { TPhysicsSim::MakeWorldMatrix(world); } // chunk.h:61
	void MakeRenderMatrix(TMatrix4& world) const { TPhysicsSim::MakeRenderMatrix(world); } // chunk.h:62
	void SetForRender(float elapsed);
	void Kill();
	void Freeze(bool freeze);
	bool IsExpired() const { return (m_flags & 0x20000) != 0; }
	float GetAlpha() const;
	float GetLifetime() const;
	float GetTimeAlive() const;
	void EnableTimer(bool enable) { m_timerEnabled = enable; }
	unsigned int GetFlags() const;
	const TRGB& GetOverrideColor() const;
	int GetMeshHandle() const;

	bool m_overridePhysics;
	int m_chunkID;

protected:
	TChunk();
	void SetupExternalPhysics();

private:
	friend struct IChunkSystemManager;
	friend struct TChunkPool;
	friend struct TChunkSetupProperties;

	float m_alpha;
	float m_lifetime;
	float m_timeAlive;
	float m_fadeElapsed;
	float m_fadeTime;
	bool m_timerEnabled;
	TRGB m_overrideColor;
	unsigned int m_flags;
	int m_meshHandle;
	TRndMeshRef* m_pMeshRef;
	TChunkEffect* m_chunkEffect;
	TChunkEffect* m_collideChunkEffect;
};
}

inline void ChunkSystem::TChunk::Kill()
{
	enum { CHUNK_KILLED = 0x20000 };
	Reset();
	m_flags |= CHUNK_KILLED;
}

#endif
