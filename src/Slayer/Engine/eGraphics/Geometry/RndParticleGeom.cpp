// include: c:\slayer\pc\slayer\engine\egraphics
#include "RenderAPI.h"
#include "Geometry/RndImm.h"
#include "RndParticleGeom.h"
#include "../system/rndDeviceManager.h"
#include "StdDynArray.hpp"
#include "../material/RndMaterial_Particle.h"
#include "Scene/RndScene.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMathTrig.h"

struct TParticleDummyVert { TVector4 pos; float u; float v; TParticleDummyVert(float x, float y, float z, float w, float _u, float _v) : pos(x, y, z, w), u(_u), v(_v) {} };
static TParticleDummyVert gVertices[4] =
{
	TParticleDummyVert(-0.5f,  0.5f,  0.5f,  0.5f, 0.0f, 0.0f),
	TParticleDummyVert( 0.5f,  0.5f,  0.5f, -0.5f, 1.0f, 0.0f),
	TParticleDummyVert(-0.5f, -0.5f, -0.5f,  0.5f, 0.0f, 1.0f),
	TParticleDummyVert( 0.5f, -0.5f, -0.5f, -0.5f, 1.0f, 1.0f)
};
// Retail reserves these; only the dummy is used. Names: Xbox 360 debug build, except s_unknown_0x14, which it lacks.
static struct IDirect3DVertexBuffer9* s_pVertexBuffer = 0;
static struct IDirect3DIndexBuffer9* s_pIndexBuffer = 0;
static struct TRndHeap* s_pHeap = 0; static struct TRndPool* s_pPosPool = 0;
static bool s_bIndicesInitialized = false; static unsigned int s_unknown_0x14 = 0;
static TRndParticleGeom* s_pDummyParticleGeom = 0; static struct TMutex* s_pSyncMutex = 0; // GLOBAL: SHH 0x11dfe028
// Creates the dummy geometry whose quad of four vertices all particle geometry shares; ignores the budget.
void TRndParticleGeom::Init(unsigned int particleBudget) // FUNCTION: SHH 0x1105a210
{
	Mem_PushCategory("ParticleGeom", MEMORYGROUP_PROGRAMMING);
	s_pDummyParticleGeom = new TRndParticleGeom(false, true);
	Mem_PopCategory("ParticleGeom");

	if (s_pDummyParticleGeom)
	{
		s_pDummyParticleGeom->SetMaterial(TRndMaterial_Particle::GetMaterial(
			RND_MATERIAL_PARTICLE_BILLBOARD, RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_AVERAGE, RND_PARTICLE_SHADER_NORMAL));
		TRndImmStream& stream = s_pDummyParticleGeom->GetStream(IMMSTREAM_VERTEX);
		if (stream.Lock(0, -1))
		{
			stream.SetData(&gVertices[0]); stream.Next();
			stream.SetData(&gVertices[1]); stream.Next();
			stream.SetData(&gVertices[2]); stream.Next();
			stream.SetData(&gVertices[3]); stream.Next();
			stream.Unlock();
		}
	}
}
// Does nothing; particle geometry keeps no per-map data here.
void TRndParticleGeom::OnMapUnload() // FUNCTION: SHH 0x1105a380
{
}
// Queues the shared dummy geometry for deletion.
void TRndParticleGeom::ShutDown() // FUNCTION: SHH 0x1105a390
{
	s_pDummyParticleGeom->MarkForDeletion();

















}
// Sets up an untextured, unculled quad batch with a white diffuse tint. bAllocFromPool is ignored.
TRndParticleGeom::TRndParticleGeom(bool bIsLit, bool bAllocFromPool) // FUNCTION: SHH 0x1105a3b0
{
	unsigned int flags = 0;
	if (bIsLit)
		flags = 0x80;
	// Original cross-platform buffer flag local (unused on PC, preserved under /Od).
	unsigned int bufferFlags = 0;
	m_handlePoolIndex = 0;
	m_renderBufferIndex = 0;
	InitialiseBatch(flags | 5, 4, 3, 3, static_cast<eRndCoordSystem>(0));
	m_pTexture = TResource<TRndTexture>::Null;
	m_FrameCount = 1;
	m_brightness = 1.0f;
	m_refractionScale = 0.0f;
	m_pNormalMap = TResource<TRndTexture>::Null;
	m_pDensityMap = TResource<TRndTexture>::Null;
	m_diffuseMultiplier = TRndColorConvert(1.0f, 1.0f, 1.0f, 1.0f);
	m_specularMultiplier = TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f);
	m_normalMapScale = 1.0f;
	m_parallaxScale = 0.0f;
	m_specularPower = 1.0f;
	m_FrameCountAcross = 1;
	m_FrameCountDown = 1;
	m_fadeMult = 1.0f;
	m_bAffectedByLights = bIsLit;
	m_bLocalLightIsSunlight = false;
	m_sortBias = 0.0f;
	m_sortingGroup = 0x1a;
	ClearCalcRadianceAndLightingFlag();
	SetDisableRadianceGridFlag();
	DisableFrustumCulling();
	DisableSectorable();
	SetAsParticle();
}
// Creates particle geometry with the given material, borrowing its vertex stream from the shared dummy quad.
TRndParticleGeom* TRndParticleGeom::Create(TResource<TRndMaterial>& pMaterial, bool bIsLit, bool bAllocFromPool) // FUNCTION: SHH 0x1105a6e0
{
	Mem_PushCategory("ParticleGeom", MEMORYGROUP_PROGRAMMING);
	TRndParticleGeom* geom = new TRndParticleGeom(bIsLit, bAllocFromPool);
	Mem_PopCategory("ParticleGeom");

	if (geom)
	{
		geom->SetMaterial(pMaterial);
		TRndImmStream& vtx = geom->GetStream(IMMSTREAM_VERTEX);
		vtx.Share(s_pDummyParticleGeom->GetStream(IMMSTREAM_VERTEX));
	}
	return geom;
}
// Queues the geometry on the device manager's dead list, which deletes it later when that is safe.
void TRndParticleGeom::MarkForDeletion() // FUNCTION: SHH 0x1105a800
{
	TRndDeviceManager::AddDeadRenderable(this);
}
// Does nothing; particle geometry needs no copying between threads.
void TRndParticleGeom::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1105a820
{




























}
// Empties the particle list, but only while the group is on no render list.
void TRndParticleGroup::Clear() // FUNCTION: SHH 0x1105a830
{
	if (m_renderListFlags == 0)
	{
		m_particle[0].Clear();
	}
}
// Queues the group on the device manager's dead list, which deletes it later when that is safe.
void TRndParticleGroup::MarkForDeletion() // FUNCTION: SHH 0x1105a860
{
	TRndDeviceManager::AddDeadRenderable(this);
}
// Does nothing; a particle group needs no copying between threads.
void TRndParticleGroup::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1105a880
{



































}






















































































































































































// Adds the group to a scene list for this frame and recomputes its bounding sphere. The sphere is built from
// the cubes that fit inside each particle geometry's sphere, so it can come out smaller than the true bound.
// The group must hold at least one geometry.
void TRndParticleGroup::AddToRenderList(const int renderList) // FUNCTION: SHH 0x1105a890
{
	bool succeeded = TRndScene::GetSceneList(renderList)->AddRenderable(this, 1);















	ASSERTMSG(succeeded, "Why is this already on the list??");
	const unsigned int bufferIndex = 0;
	TArray<TRndParticleGeom*>& particles = m_particle[bufferIndex];
	TRndParticleGeom* pFirst = particles.At(0);
	const TBoundSphere* firstBound = pFirst->GetBoundSphere();
	TVector firstCenter(firstBound->m_center.x, firstBound->m_center.y, firstBound->m_center.z);
	float firstRadius = firstBound->m_radius;
	float firstHalf = MSqrt((firstRadius * firstRadius) / 3.0f);
	TVector minBound(firstCenter.x - firstHalf, firstCenter.y - firstHalf, firstCenter.z - firstHalf);
	TVector maxBound(firstCenter.x + firstHalf, firstCenter.y + firstHalf, firstCenter.z + firstHalf);

	int count = particles.Length();
	for (int i = 1; i < count; ++i)
	{
		TRndParticleGeom* pGeom = particles.At(i);
		const TBoundSphere* bound = pGeom->GetBoundSphere();
		TVector center(bound->m_center.x, bound->m_center.y, bound->m_center.z);
		float radius = bound->m_radius;
		float half = MSqrt((radius * radius) / 3.0f);
		TVector bMin(center.x - half, center.y - half, center.z - half);
		TVector bMax(center.x + half, center.y + half, center.z + half);

		if (bMin.x < minBound.x) minBound.x = bMin.x;
		if (bMin.y < minBound.y) minBound.y = bMin.y;
		if (bMin.z < minBound.z) minBound.z = bMin.z;
		if (bMin.x > maxBound.x) maxBound.x = bMin.x;
		if (bMin.y > maxBound.y) maxBound.y = bMin.y;
		if (bMin.z > maxBound.z) maxBound.z = bMin.z;

		if (bMax.x < minBound.x) minBound.x = bMax.x;
		if (bMax.y < minBound.y) minBound.y = bMax.y;
		if (bMax.z < minBound.z) minBound.z = bMax.z;
		if (bMax.x > maxBound.x) maxBound.x = bMax.x;
		if (bMax.y > maxBound.y) maxBound.y = bMax.y;
		if (bMax.z > maxBound.z) maxBound.z = bMax.z;
	}

	TVector sum(maxBound.x + minBound.x, maxBound.y + minBound.y, maxBound.z + minBound.z);
	TVector avg = sum * 0.5f;
	TVector diff = maxBound - avg;
	float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
	float rad = MSqrt(distSq);
	m_boundSphere[0] = TBoundSphere(avg, rad);
}

// Adds pGeom to the group and the list, unless the group is already on that list; keeps the latest render pass.
void TRndParticleGroup::AddToGroup(TRndParticleGeom* pGeom, unsigned short renderList) // FUNCTION: SHH 0x1105b1f0
{
	if (pGeom)
	{
		const unsigned int renderListMask = 1 << renderList;
		if (!(m_renderListFlags & renderListMask))
		{
			pGeom->SetGroupedRenderFlag();
			pGeom->AddToRenderList(renderList, -1);
			m_particle[0].Add(pGeom);
		}
		const unsigned short groupPass = m_sortFlags & 0x3c0;
		const unsigned short newPass = pGeom->m_sortFlags & 0x3c0;
		if (newPass > groupPass)
		{
			m_sortFlags -= 0x3c0;
			m_sortFlags += newPass;
		}
	}
}



















// Compiler-generated in this object:
// FUNCTION: SHH 0x1105b720 ??_ETRndParticleGeom@@UAEPAXI@Z
// FUNCTION: SHH 0x1105b770 ?Clear@?$TArray@PAUTRndParticleGeom@@@@QAEXXZ
// FUNCTION: SHH 0x1105b7f0 ?Add@?$TArray@PAUTRndParticleGeom@@@@QAEHABQAUTRndParticleGeom@@@Z
// FUNCTION: SHH 0x1105b950 ?At@?$TArray@PAUTRndParticleGeom@@@@QAEAAPAUTRndParticleGeom@@H@Z
// FUNCTION: SHH 0x1105ba40 ?Expand@?$TArray@PAUTRndParticleGeom@@@@AAEXH@Z
// FUNCTION: SHH 0x1105bae0 ?MoveToNewBuffer@?$TArray@PAUTRndParticleGeom@@@@AAEXXZ
