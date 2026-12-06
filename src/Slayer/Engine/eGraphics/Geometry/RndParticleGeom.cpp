#include "RndParticleGeom.h"
#include "../system/rndDeviceManager.h"
#include "../../../Standard/StdDynArray.hpp"

static TRndParticleGeom* s_pDummyParticleGeom; // GLOBAL: SHH 0x11dfe028











































































































void TRndParticleGeom::Init(unsigned int particleBudget) // STUB: SHH 0x1105a210 // The PC particle vertex-buffer and pool initialization are incomplete.
{





































































}


void TRndParticleGeom::ShutDown() // FUNCTION: SHH 0x1105a390
{
	s_pDummyParticleGeom->MarkForDeletion();

















}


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































TRndParticleGeom* TRndParticleGeom::Create(TResource<TRndMaterial>& pMaterial, bool bIsLit, bool bAllocFromPool) // STUB: SHH 0x1105a6e0 // The PC pool allocation and material attachment are incomplete.
{
	return 0;
}




















void TRndParticleGeom::MarkForDeletion() // FUNCTION: SHH 0x1105a800
{
	TRndDeviceManager::AddDeadRenderable(this);
}



void TRndParticleGeom::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1105a820
{




























}




void TRndParticleGroup::Clear() // FUNCTION: SHH 0x1105a830
{
	if (m_renderListFlags == 0)
	{
		m_particle[0].Clear();
	}
}



void TRndParticleGroup::MarkForDeletion() // FUNCTION: SHH 0x1105a860
{
	TRndDeviceManager::AddDeadRenderable(this);
}



void TRndParticleGroup::SynchronizeForMultiThreading() // FUNCTION: SHH 0x1105a880
{



































}


void TRndParticleGroup::AddToRenderList(const int renderList) // STUB: SHH 0x1105a890 // The particle-array traversal and render-list dispatch still differ.
{




















































}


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
















void TRndParticleGeom::OnMapUnload() // FUNCTION: SHH 0x1105a380
{
}
// Compiler-generated in this object:
// FUNCTION: SHH 0x1105b720 ??_ETRndParticleGeom@@UAEPAXI@Z
// FUNCTION: SHH 0x1105b770 ?Clear@?$TArray@PAUTRndParticleGeom@@@@QAEXXZ
// FUNCTION: SHH 0x1105b7f0 ?Add@?$TArray@PAUTRndParticleGeom@@@@QAEHABQAUTRndParticleGeom@@@Z
// STUB: SHH 0x1105b950 ?At@?$TArray@PAUTRndParticleGeom@@@@QAEAAPAUTRndParticleGeom@@H@Z // The array bounds assertion requires the original particle-array instantiation.
// FUNCTION: SHH 0x1105ba40 ?Expand@?$TArray@PAUTRndParticleGeom@@@@AAEXH@Z
// FUNCTION: SHH 0x1105bae0 ?MoveToNewBuffer@?$TArray@PAUTRndParticleGeom@@@@AAEXXZ
