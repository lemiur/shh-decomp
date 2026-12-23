#include "RenderAPI.h"
#include "ILensGlow.h"
#include "InstanceManager.h"
#include "GO.h"
#include "StdList.h"
#include "StdTimer.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndParticleGeom.h"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/Engine/eGraphics/particles/FXParticleTemplate.h"
void TGlow::PreCache() // FUNCTION: SHH 0x10738370
{
	if (!m_strTexture.IsEmpty())
	{

		IStandard->base.pIF->Res()->PreCache(static_cast<const TFileName&>(m_strTexture), RESOURCETYPE_TEXTURE, 0);
	}
}
bool TGlow::Init() // FUNCTION: SHH 0x10738420
{
	m_fFadeDistanceSq = m_fFadeDistance * m_fFadeDistance;
	if (!m_strTexture.IsEmpty()) {
		m_hndTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_strTexture, true);
		if (!m_hndTexture.IsPtrValid())
		{
			Warning(WARNING_FXArt, TString("Failed to load glow texture: %s", *m_strTexture));
			return false;
		}
	}
	return true;
}
void TGlow::InitParticle(TFXParticleBasic* pGlow) // FUNCTION: SHH 0x107385d0
{
	ASSERT(pGlow);

	const float rotationScale = 65535.0f / 360.0f;
	pGlow->wsRotation = static_cast<unsigned short>(m_fAngle * rotationScale);
	pGlow->wsAspect = m_fAspect;
	pGlow->wsAge = 0.0f;
	pGlow->wsLifetime = 0.0f;
	pGlow->wsColor.Set(m_rgbTint);
	pGlow->wsColor.a = static_cast<unsigned char>(m_fAlpha * 255.0);
	pGlow->wsFrame = 0;
	pGlow->wsSize = m_fSize;
	pGlow->wsVel.Set(0.0f, 0.0f, 0.0f);
	pGlow->wsPt.Set(m_vPosition.x, m_vPosition.y, m_vPosition.z);
	pGlow->flags = 0;
}
#include "TInstRenderData.h"
#include "Scene/RndScene.h"
void TGlow::UpdateGlow(TFXParticleBasic* pGlow, const TMatrix4& tmCamera) // FUNCTION: SHH 0x10738740
{	ASSERT(pGlow);
	if (!pGlow)
		return;

	if (m_fPullDistance != 0.0f)
	{
		TVector vDir = m_vPosition - tmCamera.rl;
		vDir.Normalize();
		vDir *= m_fPullDistance;
		vDir = m_vPosition - vDir;
		pGlow->wsPt.Set(vDir.x, vDir.y, vDir.z);
	}
	else
	{
		pGlow->wsPt.Set(m_vPosition.x, m_vPosition.y, m_vPosition.z);
	}

	if (m_fFadeDistance != 0.0f)
	{
		TVector vDir = m_vPosition - tmCamera.rl;
		float fDist = vDir.Normalize();
		float fAlpha = m_fAlpha;
		float fDot = vDir ^ tmCamera.rz;
		if (fDot > 0.0f)
		{
			fAlpha *= fDot;
			if (fDist <= m_fFadeDistance)
				fAlpha *= fDist / m_fFadeDistance;
		}
		pGlow->wsColor.a = static_cast<unsigned char>(fAlpha * 255.0);
	}
	else
	{
		pGlow->wsColor.a = static_cast<unsigned char>(m_fAlpha * 255.0);
	}
}



// Sets the glow's world position. Its particle only moves at the next UpdateGlow().
void TGlow::SetPosition(const TVector& vPosition) // FUNCTION: SHH 0x107389d0
{
	m_vPosition = vPosition;
}
void TGlow::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10738a00
{
	TArray<const char*> dLensTextures;
	TParticleSynthInterface::GetInterface()->GetLensFlareTextures(dLensTextures);
	if (dLensTextures.IsEmpty())
		dLensTextures.Add("None");

	pScriptDef->Prop_AddDrpStr("Texture", m_strTexture, 0, dLensTextures)->SetHelpText("Texture to use for Glows")->nSlayEdPropType = 3;

	TLens_GlowElement::Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddFlt("Fade Distance", m_fFadeDistance, 0, 0.0f, 1.0e38f)
		->SetHelpText("Distance from the camera to begin fading in the glow. The closer you get past the distance point the brighter the glow gets.");
	pScriptDef->Prop_AddFlt("Pull Distance", m_fPullDistance, 0, 0.0f, 1.0e38f)
		->SetHelpText("Distance to pull glow towards camera in inches from the position of the light.");

	pScriptDef->Prop_AddFlt("CopiedWorldPositionX", m_vPosition.x, 6, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("CopiedWorldPositionY", m_vPosition.y, 6, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("CopiedWorldPositionZ", m_vPosition.z, 6, -1.0e38f, 1.0e38f);
}
INSTANCE_IMPLEMENT(ILensGlow, IEntity) // FUNCTION: SHH 0x10738be0 // FUNCTION: SHH 0x10738bf0 // FUNCTION: SHH 0x10738c00 // FUNCTION: SHH 0x10738c10 // FUNCTION: SHH 0x10738c20
template <class T>
inline T InterpValues(const T tMin, const T tMax, const float fRatio)
{
	return static_cast<T>(tMin * (1.0f - fRatio) + tMax * fRatio);
}
ILensGlow::ILensGlow() // FUNCTION: SHH 0x10738c60
	: m_pParticleList(0), m_pGeom(0), m_nNumberOfGlows(1), m_fDistance(0.0f),
	  m_bEndValues(false), m_fEndSize(0.0f), m_fEndAlpha(1.0f), m_bShowDistanceMarker(false), m_bHideIcon(false)
{
	managerFlags |= MANAGERFLAG_UNK8;
	managerSortOrder = 6;
	m_renderClassify = 12;
	m_timerGroup = TIMERCAT_SYSTEM;
}
ILensGlow::~ILensGlow() // FUNCTION: SHH 0x10738d70
{
	if (m_pGeom)
	{
		m_pGeom->MarkForDeletion();
		m_pGeom = 0;
	}
	ReleaseParticles();
}
void ILensGlow::PreCache() // FUNCTION: SHH 0x10738e10
{
	m_aGlowData.PreCache();
}
void ILensGlow::ReleaseParticles() // FUNCTION: SHH 0x10738e30
{
	if (m_pParticleList)
	{
		TGO::ParticlePool()->FreeChain(m_pParticleList);
		m_pParticleList = 0;
	}
}
#include "../../../Slayer/Engine/eGraphics/material/RndMaterial_Particle.h"


// Returns the glow particles to the shared pool on any map event.
void ILensGlow::Singleton_OnMapEvent(const char*, EMapEvent, unsigned int) // FUNCTION: SHH 0x10738e70
{
	ReleaseParticles();
}
bool ILensGlow::Init() // FUNCTION: SHH 0x10738e90
{
	if (!IEntity::Init())
		return false;

	if (!Init_Pool(m_pParticleList, m_nNumberOfGlows))
		return false;

	m_aGlowData.Init();
	m_aGlowData.m_vPosition = Mtx_GetPosition();
	TFXParticleBasic* pParticle = m_pParticleList;
	while (pParticle)
	{
		m_aGlowData.InitParticle(pParticle);
		pParticle = pParticle->Next();
	}

	TResource<TRndMaterial> pMaterial = TRndMaterial_Particle::GetMaterial(RND_MATERIAL_PARTICLE_BILLBOARD, RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_AVERAGE, RND_PARTICLE_SHADER_NORMAL);
	m_pGeom = TRndParticleGeom::Create(pMaterial, false, true);
	m_pGeom->SetParticleCount(m_nNumberOfGlows);

	return true;
}
void ILensGlow::SlayEd_Init() // FUNCTION: SHH 0x10738fd0 // The retail editor hook is empty. Compile verification pending.
{
}
bool ILensGlow::Init_Pool(TFXParticleBasic*& pPool, int nCount) // FUNCTION: SHH 0x10738fe0
{
	bool bSuccess = false;
	int nCreated = 0;
	if (pPool)
	{
		TGO::ParticlePool()->FreeChain(pPool);
		pPool = 0;
	}



	TFXParticleBasic* pNewParticle = 0;
	for (int ii = 0; ii < nCount; ++ii)
	{

		pNewParticle = TGO::ParticlePool()->Allocate();
		if (pNewParticle)
		{
			pNewParticle->SetNextIndex(TGO::ParticlePool()->GetIndex(pPool));
			pPool = pNewParticle;
			++nCreated;
		}
		else
			break;
	}


	if (nCreated == nCount)

		bSuccess = true;

	else
	{
		TGO::ParticlePool()->FreeChain(pPool);
		pPool = 0;
	}

	return bSuccess;
}
void ILensGlow::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x107390b0
{
	if (!m_bHideIcon)
		dList.Add(new TInstRenderDataSprite("Lensflare", 32.0f));
	else
		dList.Add(new TInstRenderDataSprite("", 32.0f));

	if (m_bShowDistanceMarker)
	{
		TVector vLine(0.0f, 0.0f, m_fDistance);
		dList.Add(new TInstRenderDataLine(TVector(0.0f, 0.0f, 0.0f), vLine));
	}

	if (m_bEndValues)
		dList.Add(new TInstRenderDataLensFlare(&m_aGlowData, m_nNumberOfGlows, m_fDistance, m_fEndAlpha, m_fEndSize, m_bShowDistanceMarker));
	else
		dList.Add(new TInstRenderDataLensFlare(&m_aGlowData, m_nNumberOfGlows, m_fDistance, m_bShowDistanceMarker));
}
void ILensGlow::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10739750
{
	IObject::Tick(params);
	m_tmCamera = TGO::GetCamera()->Mtx_GetWorld();
	TMatrix4 mat = Mtx_GetWorld();
	m_aGlowData.SetPosition(mat.rl);
	m_aGlowData.UpdateGlow(m_pParticleList, m_tmCamera);

	TFXParticleBasic* pParticle = m_pParticleList->Next();
	int index = 1;
	while (pParticle)
	{
		pParticle->wsPt = GetInterpolatedPosition(index, m_nNumberOfGlows, m_fDistance, mat);
		if (m_bEndValues)
		{
			float value = (static_cast<float>(m_nNumberOfGlows) - static_cast<float>(index)) / static_cast<float>(m_nNumberOfGlows);
			if (m_pParticleList->wsSize > m_fEndSize)
				pParticle->wsSize = InterpValues(MathMin(m_pParticleList->wsSize, m_fEndSize), MathMax(m_pParticleList->wsSize, m_fEndSize), value);
			else
				pParticle->wsSize = InterpValues(MathMin(m_pParticleList->wsSize, m_fEndSize), MathMax(m_pParticleList->wsSize, m_fEndSize), 1.0f - value);

			if (static_cast<unsigned char>(m_fEndAlpha * 255.0))
				pParticle->wsColor.a = InterpValues(MMin(m_pParticleList->wsColor.a, static_cast<unsigned char>(m_fEndAlpha * 255.0)), MMax(m_pParticleList->wsColor.a, static_cast<unsigned char>(m_fEndAlpha * 255.0)), value);
			else
				pParticle->wsColor.a = InterpValues(MMin(m_pParticleList->wsColor.a, static_cast<unsigned char>(m_fEndAlpha * 255.0)), MMax(m_pParticleList->wsColor.a, static_cast<unsigned char>(m_fEndAlpha * 255.0)), 1.0f - value);
		}

		pParticle = pParticle->Next();
		++index;
	}
}




















// Returns the world position of glow nIdx when nCount glows are spread evenly over fDistance along the object's
// forward axis. A single glow sits at the object itself.
TVector ILensGlow::GetInterpolatedPosition(int nIdx, int nCount, float fDistance, const TMatrix4& tmObject) // FUNCTION: SHH 0x10739df0
{
	ASSERT(nCount > 0);

	TVector vPosition;
	if (nCount == 1)
		vPosition = tmObject.GetTranslation();
	else
		vPosition = tmObject * TVector(0.0f, 0.0f, fDistance * (static_cast<float>(nIdx) / static_cast<float>(nCount - 1)));
	return vPosition;
}

// Draws this object's glows into the world, using the camera transform saved by the last Tick().
void ILensGlow::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10739f30
{
	TParticleRenderAttributes aRenderAttribs;
	aRenderAttribs.m_AlignMode = 0;
	aRenderAttribs.m_BlendMode = 0;
	aRenderAttribs.m_nTexFrameCount = 1;
	aRenderAttribs.m_nTexFrameCountAcross = 1;
	aRenderAttribs.m_nTexFrameCountDown = 1;
	aRenderAttribs.m_ParticleCount = m_nNumberOfGlows;
	aRenderAttribs.m_TextureHandle = m_aGlowData.GetTexture();
	aRenderAttribs.m_SpinCenter.Set(0.0f, 0.0f, 0.0f);
	aRenderAttribs.m_fFadeMult = 1.0f;
	aRenderAttribs.m_pParticleGeom = m_pGeom;

	TParticleSynthInterface::GetInterface()->Render(m_pParticleList, aRenderAttribs, 0, m_tmCamera, Mtx_GetWorld(), TRndScene::GetDefaultWorldListID(), false, false);
}





// Exposes the look of the glows, how many there are and over what distance, the optional size and alpha of the
// last ones, and the editor display options.
void ILensGlow::Prop_Serialize() // FUNCTION: SHH 0x1073a050
{
	IObject::Prop_Serialize();
	GetScriptDef()->Prop_AddGrp_("Glow Properties", m_aGlowData, 0, __FILE__, __LINE__)->nSlayEdPropType = 1;
	GetScriptDef()->Prop_AddInt("Number of Glows", m_nNumberOfGlows, 0, 1, 300)->nSlayEdPropType = 3;
	GetScriptDef()->Prop_AddFlt("Distance", m_fDistance, 0, 0.0f, 10000.0f)->nSlayEdPropType = 3;
	GetScriptDef()->Prop_AddBool("Use Ending Values", m_bEndValues, 0)->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddFlt("End Alpha (if Glows > 0)", m_fEndAlpha, 0, 0.0f, 1.0f)->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddFlt("End Size (if Glows > 0)", m_fEndSize, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddBool("Show Distance Marker", m_bShowDistanceMarker, 0)->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddBool("Hide Icon", m_bHideIcon, 0)->nSlayEdPropType = 2;
}















// FUNCTION: SHH 0x1073ac50 ??_GILensGlow@@UAEPAXI@Z // Generated by the glow lifetime path and pending compile verification.
// FUNCTION: SHH 0x1073ac90 ??1TGlow@@QAE@XZ // The original caller that emits this destructor is still open.


// FUNCTION: SHH 0x1073aea0 ?CreateInstance@?$TScriptDefTemplate@UILensGlow@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1073b020 ?GetTypeInfo@?$TScriptDefTemplate@UILensGlow@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1073b050 ?CreateDefaultInstance@?$TScriptDefTemplate@UILensGlow@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1073b1f0 ??_E?$TScriptDefTemplate@UILensGlow@@@@UAEPAXI@Z // Generated by the script definition lifetime path and pending compile verification.

// FUNCTION: SHH 0x1073adb0 ??_GTInstRenderDataLensFlare@@UAEPAXI@Z
// FUNCTION: SHH 0x1073ae00 ??$Prop_AddGrp__@UTGlow@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTGlow@@G0H@Z
