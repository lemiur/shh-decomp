#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "ILensFlare.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
#include "../../../Slayer/Engine/eGraphics/particles/FXParticleTemplate.h"
#include "GO.h"
#include "StdList.h"
const unsigned int RENDEROPT_VIEW_ANGLE_FADE = 1;
const double DEGREES_TO_RADIANS = 0.017453292f;
// include: c:\slayer\PC
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
namespace
{
	enum { PARTICLE_RENDER_LENS_FLARE = 1 << 2 }; // The flag's name is inferred from both lens flare paths.
}
#include "../../../Slayer/Engine/eGraphics/material/RndMaterial_Particle.h"
#include "TInstRenderData.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndParticleGeom.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticle.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"

void TLens_GlowElement::Prop_Serialize(TPropertySystem* pPropertySystem) // FUNCTION: SHH 0x1072e230
{
	pPropertySystem->Prop_AddFlt("Alpha", m_fAlpha, 0, 0.0f, 1.0f)->SetHelpText("Rotation angle")->nSlayEdPropType = 3;
	pPropertySystem->Prop_AddFlt("Angle", m_fAngle, 0, 0.0f, 1000.0f)->SetHelpText("Rotation angle")->nSlayEdPropType = 3;
	pPropertySystem->Prop_AddFlt("Aspect", m_fAspect, 0, 0.0f, 1000.0f)->SetHelpText("Aspect ratio (Height = Aspect * Size)")->nSlayEdPropType = 3;
	pPropertySystem->Prop_AddClr("Color", m_rgbTint, 0)->SetHelpText("Coloration/Tint")->nSlayEdPropType = 3;
	pPropertySystem->Prop_AddInt("Frame", m_nFrame, 0, 0, 64)->SetHelpText("Texture Frame")->nSlayEdPropType = 3;
	pPropertySystem->Prop_AddFlt("Size", m_fSize, 0, 0.0f, 1000.0f)->SetHelpText("Size")->nSlayEdPropType = 3;
}

bool TLens_GlowElement::Serialize(TArchive& aArchive, TString& strError) // FUNCTION: SHH 0x1072e390
{
	aArchive << m_fSize;
	aArchive << m_fAspect;
	aArchive << m_fAngle;
	aArchive << m_nFrame;
	aArchive << m_fAlpha;
	aArchive << m_rgbTint;

	return true;
}



TArchive& operator<<(TArchive& aArchive, TLens_GlowElement& aElement) // FUNCTION: SHH 0x1072e420
{
	TString strError;
	aElement.Serialize(aArchive, strError);
	return aArchive;
}




void TLens_ReflectElement::Prop_Serialize(TPropertySystem* pPropertySystem) // FUNCTION: SHH 0x1072e480
{
	TLens_GlowElement::Prop_Serialize(pPropertySystem);
	pPropertySystem->Prop_AddFlt("Position", m_fPosition, 0, -10.0f, 10.0f)->SetHelpText("Position across screen")->nSlayEdPropType = 3;
}

bool TLens_ReflectElement::Serialize(TArchive& aArchive, TString& strError) // FUNCTION: SHH 0x1072e4e0
{
	TLens_GlowElement::Serialize(aArchive, strError);
	aArchive << m_fPosition;
	return true;
}



TArchive& operator<<(TArchive& aArchive, TLens_ReflectElement& aElement) // FUNCTION: SHH 0x1072e520
{
	TString strError;
	aElement.Serialize(aArchive, strError);
	return aArchive;
}





void TLensGlow::Prop_Serialize(TPropertySystem* pPropertySystem) // FUNCTION: SHH 0x1072e580
{
	TArray<const char*> aTextureList;
	TParticleSynthInterface::GetInterface()->GetLensFlareTextures(aTextureList);
	if (aTextureList.IsEmpty())
		aTextureList.Add("None");
	pPropertySystem->Prop_AddDrpStr("Glow Texture", m_strGlowTxr, 0, aTextureList)->SetHelpText("Texture to use for Lens Glows")->nSlayEdPropType = 3;
	pPropertySystem->Prop_AddFlt("Fade Distance", m_fFadeDistance, 0, 0.0f, 1e38f)->SetHelpText("Distance from the camera to begin fading the glow.");
	pPropertySystem->Prop_AddFlt("Pull Distance", m_fPullDistance, 0, 0.0f, 1e38f)->SetHelpText("Distance to pull glow towards camera.");
	pPropertySystem->Prop_AddGrpList_("Lens Glows", m_dGlowElements, 16, 0, __FILE__, __LINE__)->SetHelpText("List of Lens Glows")->nSlayEdPropType = 3;
}






void TLensReflect::Prop_Serialize(TPropertySystem* pPropertySystem) // FUNCTION: SHH 0x1072e720
{
	TArray<const char*> aTextureList;
	TParticleSynthInterface::GetInterface()->GetLensFlareTextures(aTextureList);
	if (aTextureList.IsEmpty())
		aTextureList.Add("None");
	pPropertySystem->Prop_AddDrpStr("Reflection Texture", m_strReflectionsTxr, 0, aTextureList)->SetHelpText("Texture to use for Lens Reflections")->nSlayEdPropType = 3;
	pPropertySystem->Prop_AddGrpList_("Lens Reflections", m_dReflectElements, 32, 0, __FILE__, __LINE__)->SetHelpText("List of Lens Reflections")->nSlayEdPropType = 3;
}





void TLensFlare_RenderOpts::Init() // FUNCTION: SHH 0x1072e850
{
	m_fFadeInTimeInv = 1.0 / m_fFadeInTime;
	m_fFadeOutTimeInv = 1.0 / m_fFadeOutTime;
	m_fWashoutAngleInv = 1.0 / (m_fWashoutAngle * DEGREES_TO_RADIANS);
	m_fDistanceFadeBeginSq = m_fDistanceFadeBegin * m_fDistanceFadeBegin;
	m_fDistanceFadeEndSq = m_fDistanceFadeEnd * m_fDistanceFadeEnd;

	if (m_fFadeInTimeInv == 0.0) m_fFadeInTimeInv = 1e-6f;
	if (m_fFadeOutTimeInv == 0.0) m_fFadeOutTimeInv = 1e-6f;
	if (m_fWashoutAngleInv == 0.0) m_fWashoutAngleInv = 1e-6f;
}



void TLensFlare_RenderOpts::Prop_Serialize(TPropertySystem* pPropertySystem) // FUNCTION: SHH 0x1072e980
{
	pPropertySystem->Prop_AddFlt("Visibility-test Time", m_fVisibilityTestTime, 0, 0.0f, 10.0f)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlt("Fade IN Time", m_fFadeInTime, 0, 0.0f, 10.0f);
	pPropertySystem->Prop_AddFlt("Fade OUT Time", m_fFadeOutTime, 0, 0.0f, 10.0f);
	pPropertySystem->Prop_AddFlt("Fade Angle Begin", m_fViewFadeAngleBegin, 0, 0.0f, 100.0f)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlt("Fade Angle End", m_fViewFadeAngleEnd, 0, 0.0f, 100.0f)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlt("Fade Distance Begin", m_fDistanceFadeBegin, 0, -1e38f, 1e38f)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlt("Fade Distance End", m_fDistanceFadeEnd, 0, -1e38f, 1e38f)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddClr("Washout Color", m_rgbWashoutColor, 0);
	pPropertySystem->Prop_AddFlt("Washout Angle", m_fWashoutAngle, 0, 0.0f, 90.0f);
	pPropertySystem->Prop_AddFlt("Washout Max Alpha", m_fMaxWashAlpha, 0, 0.0f, 1.0f);
	pPropertySystem->Prop_AddFlt("Distance to begin screen edge fade (%)", m_fEdgeFadeDistance, 0, 0.0f, 100.0f)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlt("Bounding Sphere", m_fBoundSphere, 0, 0.0f, 10000.0f)->nSlayEdPropType = 1;


	pPropertySystem->Prop_AddFlg_Begin_("Options", m_flgOptions, 0, __FILE__, __LINE__);
	pPropertySystem->Prop_AddFlgBit("Wash-out screen when centered", m_flgOptions, 0, 2)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlgBit("Fade based on angle", m_flgOptions, 0, 1)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlgBit("Shrink Glow on Fade", m_flgOptions, 0, 0x10)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlgBit("Occluded by Characters", m_flgOptions, 0, 4)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlgBit("Occluded by Scene", m_flgOptions, 0, 8)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlgBit("Glow on LENS", m_flgOptions, 0, 0x20)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlgBit("Occluded by Invisible Collision", m_flgOptions, 0, 0x40)->nSlayEdPropType = 1;
	pPropertySystem->Prop_AddFlg_End();
}














TLensFlare::TLensFlare() : m_usGlowCount(0), m_pGlowList(0), m_pGlowGeom(0),
	  m_usReflectCount(0), m_pReflectionList(0), m_pReflectionGeom(0) // FUNCTION: SHH 0x1072ed00
{
	m_bIsPositionDirty = true;
	m_fTimeToCheckVisibility = m_aRenderOptions.m_fVisibilityTestTime;
	m_aState = EOff;
	m_fFadeValue = 1.0f;
	m_aGlowRenderType = 0;
	m_fStateTime = 0.0f;
}
TLensFlare::~TLensFlare() // FUNCTION: SHH 0x1072ee80
{
	Cleanup();
}

TLensFlare& TLensFlare::operator=(const TLensFlare& aSrc) // FUNCTION: SHH 0x1072ef30
{
	m_strLensFlareName = aSrc.m_strLensFlareName;
	m_aGlow.m_strGlowTxr = aSrc.m_aGlow.m_strGlowTxr;
	m_aGlow.m_dGlowElements.Clear();
	for (int ii = 0; ii < aSrc.m_aGlow.m_dGlowElements.Length(); ++ii)
	{
		m_aGlow.m_dGlowElements.Add(aSrc.m_aGlow.m_dGlowElements[ii]);
	}
	m_aReflect.m_strReflectionsTxr = aSrc.m_aReflect.m_strReflectionsTxr;
	m_aReflect.m_dReflectElements.Clear();
	for (int ii = 0; ii < aSrc.m_aReflect.m_dReflectElements.Length(); ++ii)
	{
		m_aReflect.m_dReflectElements.Add(aSrc.m_aReflect.m_dReflectElements[ii]);
	}
	m_flgOptions = aSrc.m_flgOptions;
	m_aRenderOptions = aSrc.m_aRenderOptions;
	m_hndGlowTxr = 0;
	m_usGlowTxrCount = 1;
	m_usGlowCount = 0;
	m_pGlowList = 0;
	m_hndReflectionsTxr = 0;
	m_usReflectTxrCount = 1;
	m_usReflectCount = 0;
	m_pReflectionList = 0;
	m_pReflectionGeom = 0;
	m_pGlowGeom = 0;
	m_aState = EOff;
	m_tmMatrix = aSrc.m_tmMatrix;
	m_bIsPositionDirty = true;
	m_fFadeValue = 1.0f;
	m_aGlowRenderType = 0;
	return *this;
}



















TLensFlare::TLensFlare(const TLensFlare& aSrc) // FUNCTION: SHH 0x1072f110
{
	if (this != &aSrc)
		*this = aSrc;
}

void TLensFlare::Cleanup() // FUNCTION: SHH 0x1072f200
{
	if (m_pGlowList)
	{
		TGO::ParticlePool()->FreeChain(m_pGlowList);
		m_pGlowList = 0;
	}
	if (m_pReflectionList)
	{
		TGO::ParticlePool()->FreeChain(m_pReflectionList);
		m_pReflectionList = 0;
	}
	if (m_pReflectionGeom)
	{
		m_pReflectionGeom->MarkForDeletion();
		m_pReflectionGeom = 0;
	}
	if (m_pGlowGeom)
	{
		m_pGlowGeom->MarkForDeletion();
		m_pGlowGeom = 0;
	}
}
bool TLensFlare::Init() // FUNCTION: SHH 0x1072f2d0
{
	if (!m_aGlow.m_strGlowTxr.IsEmpty())
	{
		m_hndGlowTxr = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_aGlow.m_strGlowTxr, true);
		if (!m_hndGlowTxr.IsPtrValid())
		{
			Warning(WARNING_FXArt, TString("Failed to load lens glow texture: %s", *m_aGlow.m_strGlowTxr));
		}
	}

	if (!m_aReflect.m_strReflectionsTxr.IsEmpty())
	{
		m_hndReflectionsTxr = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_aReflect.m_strReflectionsTxr, true);
		if (!m_hndReflectionsTxr.IsPtrValid())
		{
			Warning(WARNING_FXArt, TString("Failed to load lens glow texture: %s", *m_aReflect.m_strReflectionsTxr));
		}
	}

	Init_LensFlare();
	m_uCollisionTestFlags = 0;
	if (m_aRenderOptions.m_flgOptions & 4)
	{
		m_uCollisionTestFlags |= 0x60;
	}
	if (m_aRenderOptions.m_flgOptions & 8)
	{
		m_uCollisionTestFlags |= 0x6001c;
	}
	if (m_aRenderOptions.m_flgOptions & 0x10)
	{
		m_aGlowRenderType = 1;
	}
	else
	{
		m_aGlowRenderType = 0;
	}

	m_fFadeAngleInv = 1.0 / (m_aRenderOptions.m_fViewFadeAngleEnd * DEGREES_TO_RADIANS - m_aRenderOptions.m_fViewFadeAngleBegin * DEGREES_TO_RADIANS);
	m_fTimeToCheckVisibility = TGO::Rand(m_aRenderOptions.m_fVisibilityTestTime);
	return true;
}































void TLensFlare::PreCache() // FUNCTION: SHH 0x1072f6c0
{
	if (!m_aGlow.m_strGlowTxr.IsEmpty())
	{
		StdGetInterface()->base.pIF->pRes->PreCache(*m_aGlow.m_strGlowTxr, RESOURCETYPE_TEXTURE, 0);
	}
	if (!m_aReflect.m_strReflectionsTxr.IsEmpty())
	{
		StdGetInterface()->base.pIF->pRes->PreCache(*m_aReflect.m_strReflectionsTxr, RESOURCETYPE_TEXTURE, 0);
	}
}

bool TLensFlare::Init_LensFlare() // FUNCTION: SHH 0x1072f830
{
	if (!ILensFlare::Init_Pool(m_pGlowList, m_aGlow.m_dGlowElements.Length()))
		Warning(WARNING_Programming, TString("Could not create requested Lens-Glows particle pool."));

	if (!ILensFlare::Init_Pool(m_pReflectionList, m_aReflect.m_dReflectElements.Length()))
		Warning(WARNING_Programming, TString("Could not create requested Lens-Reflections particle pool."));

	m_aRenderOptions.Init();
	TResource<TRndMaterial> pMaterial = TRndMaterial_Particle::GetMaterial(RND_MATERIAL_PARTICLE_BILLBOARD, RND_PARTICLE_DEPTH_ENABLED, RND_PARTICLE_BLEND_AVERAGE, RND_PARTICLE_SHADER_NORMAL);
	m_pGlowGeom = TRndParticleGeom::Create(pMaterial, false, true);
	m_pGlowGeom->SetParticleCount(m_aGlow.m_dGlowElements.Length());
	m_pReflectionGeom = TRndParticleGeom::Create(pMaterial, false, true);
	m_pReflectionGeom->SetParticleCount(m_aReflect.m_dReflectElements.Length());
	Init_PoolProperties();
	CalculateTextureFrameCounts();
	return true;
}















bool TLensFlare::Init_PoolProperties() // FUNCTION: SHH 0x1072fad0
{
	const float finvSpinConv = 65535.0f / 360.0f;
	TFXParticleBasic* pGlow = m_pGlowList;
	int nCountGlow = m_aGlow.m_dGlowElements.Length();
	TFXParticleBasic* pReflection = m_pReflectionList;
	int nCountRefl = m_aReflect.m_dReflectElements.Length();
	CountElements();
	if (nCountGlow != m_usGlowCount)
		Log("TLensFlare glow count != requested glows! - DAM");
	if (nCountRefl != m_usReflectCount)
		Log("TLensFlare reflections count != requested particles! - DAM");

	for (int ii = 0; pGlow != 0; ++ii)
	{
		pGlow->wsRotation = (unsigned short)(m_aGlow.m_dGlowElements[ii].m_fAngle * finvSpinConv);
		pGlow->wsAspect = m_aGlow.m_dGlowElements[ii].m_fAspect;
		pGlow->wsColor.Set(m_aGlow.m_dGlowElements[ii].m_rgbTint);
		pGlow->wsColor.a = (unsigned char)(m_aGlow.m_dGlowElements[ii].m_fAlpha * 255.0);
		pGlow->wsFrame = (unsigned char)m_aGlow.m_dGlowElements[ii].m_nFrame;
		pGlow->wsSize = m_aGlow.m_dGlowElements[ii].m_fSize;
		pGlow->wsPt.Set(0.0f, 0.0f, 0.0f);
		pGlow->wsLifetime = m_fTimeToCheckVisibility;
		pGlow->wsAge = 0.0f;
		pGlow->wsColorStart = 0;
		pGlow = pGlow->Next();
	}
	for (int ii = 0; pReflection != 0; ++ii)
	{
		pReflection->wsRotation = (unsigned short)(m_aReflect.m_dReflectElements[ii].m_fAngle * finvSpinConv);
		pReflection->wsAspect = m_aReflect.m_dReflectElements[ii].m_fAspect;
		pReflection->wsColor.Set(m_aReflect.m_dReflectElements[ii].m_rgbTint);
		pReflection->wsColor.a = (unsigned char)(m_aReflect.m_dReflectElements[ii].m_fAlpha * 255.0);
		pReflection->wsFrame = (unsigned char)m_aReflect.m_dReflectElements[ii].m_nFrame;
		pReflection->wsSize = m_aReflect.m_dReflectElements[ii].m_fSize;
		pReflection->wsPt.Set(0.0f, 0.0f, 0.0f);
		pReflection = pReflection->Next();
	}
	return true;
}


























void TLensFlare::CalculateTextureFrameCounts() // FUNCTION: SHH 0x1072fe60
{
	if (!m_aGlow.m_strGlowTxr.IsEmpty())
	{
		int nIndex = m_aGlow.m_strGlowTxr.InStr("_fc");
		if (nIndex > 0)
		{
			nIndex += 3;
			TString strNum("%s", *m_aGlow.m_strGlowTxr + nIndex);
			m_usGlowTxrCount = strNum.ToInt();
		}
		else
			m_usGlowTxrCount = 1;
	}
	else
		m_usGlowTxrCount = 1;

	if (!m_aReflect.m_strReflectionsTxr.IsEmpty())
	{
		int nIndex = m_aReflect.m_strReflectionsTxr.InStr("_fc");
		if (nIndex > 0)
		{
			nIndex += 3;
			const char* pszPos = *m_aReflect.m_strReflectionsTxr + nIndex;
			TString strPos("%s", pszPos);
			m_usReflectTxrCount = strPos.ToInt();
		}
		else
			m_usReflectTxrCount = 1;
	}
	else
		m_usReflectTxrCount = 1;
}








void TLensFlare::CalculateOffsets() // FUNCTION: SHH 0x10730070
{
}
















bool TLensFlare::Apply_ScreenEdgeFade() // FUNCTION: SHH 0x10730080
{
	m_fFadeValue = 1.0f;

	if (m_aRenderOptions.m_fEdgeFadeDistance >= 0.0f)
	{
		TVector2 vScreenCoord;
		if (!TGO::WorldToScreen(vScreenCoord, m_tmMatrix.rl, false))
		{
			return false;
		}
		else
		{
			float fWidth = 0.0f;
			float fHeight = 0.0f;
			TRndDeviceManager::GetDisplayResolution(fWidth, fHeight, 0);
			float fWidthSpace = fWidth * (m_aRenderOptions.m_fEdgeFadeDistance * 0.01f);
			float fHeightSpace = fHeight * (m_aRenderOptions.m_fEdgeFadeDistance * 0.01f);

			ASSERTMSG((fWidthSpace != 0.0f), TString("WidthSpace is ZERO!!  Divide by 0.0f.  -DAM"));
			ASSERTMSG((fHeightSpace != 0.0f), TString("HeightSpace is ZERO!!  Divide by 0.0f.  -DAM"));

			if (vScreenCoord.x < fWidthSpace)
			{
				m_fFadeValue = vScreenCoord.x / fWidthSpace;
			}
			else if (vScreenCoord.x > (fWidth - fWidthSpace))
			{
				m_fFadeValue = (fWidthSpace - (vScreenCoord.x - (fWidth - fWidthSpace))) / fWidthSpace;
			}

			if (vScreenCoord.y < fHeightSpace)
			{
				m_fFadeValue = vScreenCoord.y / fHeightSpace;
			}
			else if (vScreenCoord.y > (fHeight - fHeightSpace))
			{
				m_fFadeValue = (fHeightSpace - (vScreenCoord.y - (fHeight - fHeightSpace))) / fHeightSpace;
			}

			return true;
		}
	}

	return TGO::InViewFrustum(m_tmMatrix.rl, m_aRenderOptions.m_fBoundSphere);
}


































































void TLensFlare::UpdateLens(float fTimeElapsed, const TMatrix4& tmCamera) // STUB: SHH 0x10730400 // Instruction-equal except the endPoint Normal(): retail expands it (its nested Set calls declined), this unit declines it.
{



	float fDistanceFade = 1.0f;
	TVector vToCamera = tmCamera.rl - m_tmMatrix.rl;
	if (m_aRenderOptions.m_fDistanceFadeBegin != m_aRenderOptions.m_fDistanceFadeEnd)
	{
		float fDistanceSq = vToCamera.LengthSquared();
		fDistanceFade *= 1.0f - (fDistanceSq - m_aRenderOptions.m_fDistanceFadeBeginSq) / (m_aRenderOptions.m_fDistanceFadeEndSq - m_aRenderOptions.m_fDistanceFadeBeginSq);
		if (fDistanceFade <= 0.0f)
		{
			m_fFadeValue = 0.0f;
			m_aState = EOff;
			return;
		}
		else if (fDistanceFade >= 1.0f)
			fDistanceFade = 1.0f;
	}

	float fAngleFade = 1.0f;
	if (m_aRenderOptions.m_flgOptions & RENDEROPT_VIEW_ANGLE_FADE)
	{
		float fAngle = MACos(vToCamera.Normal() ^ m_tmMatrix.rz);
		float fAngleOver = fAngle - m_aRenderOptions.m_fViewFadeAngleBegin * 0.017453292f;
		fAngleFade = 1.0f - fAngleOver * m_fFadeAngleInv;
		if (fAngleFade <= 0.0f)
		{
			m_aState = EOff;
			m_fFadeValue = 0.0f;
			return;
		}
		else if (fAngleFade > 1.0f)
			fAngleFade = 1.0f;
	}








	m_fTimeToCheckVisibility -= fTimeElapsed;
	switch (m_aState)
	{
	case EFadeIn:
	case EFadeOut:
		m_fStateTime -= fTimeElapsed;
		break;
	}









	if (m_uCollisionTestFlags)
	{
		if (m_fTimeToCheckVisibility <= 0.0f)
		{
			TCollision aCollision;
			TVector endPoint = m_tmMatrix.rl;
			if ((endPoint - tmCamera.rl).LengthSquared() > 16000000.0)
				endPoint = tmCamera.rl + (m_tmMatrix.rl - tmCamera.rl).Normal() * 4000.0f;
			IObject* pHitObject = 0;
			TGO::TestCollision_LineTrace(aCollision, tmCamera.rl, endPoint, 0.0f, m_uCollisionTestFlags, &pHitObject, 0);
			if (aCollision.detected)
			{
				if (m_aState == EOn)
				{
					m_aState = EFadeOut;
					m_fStateTime = m_aRenderOptions.m_fFadeOutTime;
				}
			}
			else if (m_aState == EOff)
			{
				m_aState = EFadeIn;
				m_fStateTime = m_aRenderOptions.m_fFadeInTime;
			}
			m_fTimeToCheckVisibility = m_aRenderOptions.m_fVisibilityTestTime - TGO::Rand(m_aRenderOptions.m_fVisibilityTestTime * 0.3f);
		}
	}
	else
		m_aState = EOn;


























	if (m_fStateTime <= 0.0f)
	{
		switch (m_aState)
		{
		case EFadeOut:
			m_aState = EOff;
			break;
		case EFadeIn:
			m_aState = EOn;
			break;
		}
	}
	float fFadeValue;
	switch (m_aState)
	{
	case EFadeOut:
		fFadeValue = m_fStateTime * m_aRenderOptions.m_fFadeOutTimeInv;
		break;
	case EFadeIn:
		fFadeValue = 1.0f - m_fStateTime * m_aRenderOptions.m_fFadeInTimeInv;
		break;
	case EOn:
		fFadeValue = 1.0f;
		break;
	case EOff:
		m_fFadeValue = 0.0f;
		return;
	}
	m_fFadeValue *= fFadeValue * fDistanceFade * fAngleFade;
	TVector vPosLight = m_tmMatrix.rl;
	if (m_pReflectionList)
	{
		TVector vPosCamera = tmCamera.rl;
		TVector vCameraDir = tmCamera.rz;
		TVector vCenter = vPosCamera + vCameraDir * 5.001f;
		TVector vToLight = vPosLight - vPosCamera;
		vToLight.Normalize();
		float fDot = vToLight ^ vCameraDir;
		m_fAngle = MACos(fDot);
		vToLight *= 5.001f / fDot;
		vPosLight = vPosCamera + vToLight;
		TVector vReflection = vPosLight - vCenter;
		if (!(m_aRenderOptions.m_flgOptions & 0x20))
			vPosLight = m_tmMatrix.rl;
		m_usReflectCount = 0;
		TFXParticleBasic* pParticle = m_pReflectionList;
		while (pParticle)
		{
			TVector vReflPos;
			vReflPos = vReflection * m_aReflect.m_dReflectElements[m_usReflectCount].m_fPosition;
			vReflPos += vCenter;
			pParticle->wsPt = vReflPos;
			pParticle = pParticle->Next();
			m_usReflectCount++;
		}
	}



















	TVector vGlowPos = vPosLight;
	TVector vDir = vPosLight - tmCamera.rl;
	float fDist = vDir.Normalize();
	float fDot = vDir ^ tmCamera.rz;
	if (m_aGlow.m_fPullDistance != 0.0f)
	{
		vDir *= m_aGlow.m_fPullDistance;
		vGlowPos -= vDir;
	}
	m_usGlowCount = 0;
	TFXParticleBasic* pParticle = m_pGlowList;
	switch (m_aGlowRenderType)
	{
	case 0:
		while (pParticle)
		{
			pParticle->wsPt = vGlowPos;
			if (m_aGlow.m_fFadeDistance != 0.0f && fDot > 0.0f)
			{
				float fAlpha = m_aGlow.m_dGlowElements[m_usGlowCount].m_fAlpha;
				fAlpha *= fDot;
				if (fDist <= m_aGlow.m_fFadeDistance)
					fAlpha *= fDist / m_aGlow.m_fFadeDistance;
				pParticle->wsColor.a = (unsigned char)(fAlpha * 255.0);
			}
			pParticle = pParticle->Next();
			m_usGlowCount++;
		}
		break;
	case 1:
		{
			int nCount = m_aGlow.m_dGlowElements.Length();
			int nOverflow;
			while (pParticle)
			{
				if (m_usGlowCount >= nCount)
					nOverflow = 1;
				pParticle->wsPt = vGlowPos;
				if (m_aGlow.m_fFadeDistance != 0.0f && fDot > 0.0f)
				{
					float fAlpha = m_aGlow.m_dGlowElements[m_usGlowCount].m_fAlpha;
					fAlpha *= fDot;
					if (fDist <= m_aGlow.m_fFadeDistance)
						fAlpha *= fDist / m_aGlow.m_fFadeDistance;
					pParticle->wsColor.a = (unsigned char)(fAlpha * 255.0);
				}
				pParticle->wsSize = m_aGlow.m_dGlowElements[m_usGlowCount].m_fSize * m_fFadeValue;
				pParticle = pParticle->Next();
				m_usGlowCount++;
			}
		}
		break;
	}
	m_bIsPositionDirty = false;
}


void TLensFlare::UpdatePosition(const TMatrix4& tmMatrix) // FUNCTION: SHH 0x10731310
{
	if (m_tmMatrix != tmMatrix)
	{
		m_tmMatrix = tmMatrix;
		m_bIsPositionDirty = true;
	}
}


void TLensFlare::UpdatePosition(const TVector& vPosition) // FUNCTION: SHH 0x10731360
{
	if (m_tmMatrix.GetTranslation() != vPosition)
	{
		m_tmMatrix.GetTranslation() = vPosition;
		m_bIsPositionDirty = true;
	}
}


void TLensFlare::CountElements() // FUNCTION: SHH 0x10731410
{
	TFXParticleBasic* pGlow = m_pGlowList;
	m_usGlowCount = 0;
	while (pGlow)
	{
		++m_usGlowCount;
		pGlow = pGlow->Next();
	}

	TFXParticleBasic* pRef = m_pReflectionList;
	m_usReflectCount = 0;
	while (pRef)
	{
		++m_usReflectCount;
		pRef = pRef->Next();
	}
}

void TLensFlare::GetRenderAttributes_Glow(TParticleRenderAttributes& aRenderAttribs) // FUNCTION: SHH 0x107314b0
{
	aRenderAttribs.m_AlignMode = 0;
	aRenderAttribs.m_BlendMode = 0;
	aRenderAttribs.m_nTexFrameCount = m_usGlowTxrCount;
	aRenderAttribs.m_nTexFrameCountAcross = static_cast<unsigned char>(m_usGlowTxrCount);
	aRenderAttribs.m_nTexFrameCountDown = 1;
	aRenderAttribs.m_ParticleCount = m_usGlowCount;
	aRenderAttribs.m_TextureHandle = m_hndGlowTxr;
	aRenderAttribs.m_SpinCenter.Zero();
	aRenderAttribs.m_renderFlags = PARTICLE_RENDER_LENS_FLARE;
	aRenderAttribs.m_pParticleGeom = m_pGlowGeom;
	aRenderAttribs.m_fFadeMult = m_fFadeValue;
}



void TLensFlare::GetRenderAttributes_Reflections(TParticleRenderAttributes& aRenderAttribs) // FUNCTION: SHH 0x10731580
{
	aRenderAttribs.m_AlignMode = 0;
	aRenderAttribs.m_BlendMode = 0;
	aRenderAttribs.m_nTexFrameCount = m_usReflectTxrCount;
	aRenderAttribs.m_nTexFrameCountAcross = static_cast<unsigned char>(m_usReflectTxrCount);
	aRenderAttribs.m_nTexFrameCountDown = 1;
	aRenderAttribs.m_ParticleCount = m_usReflectCount;
	aRenderAttribs.m_TextureHandle = m_hndReflectionsTxr;
	aRenderAttribs.m_SpinCenter.Zero();
	aRenderAttribs.m_renderFlags = PARTICLE_RENDER_LENS_FLARE;
	aRenderAttribs.m_pParticleGeom = m_pReflectionGeom;
	aRenderAttribs.m_fFadeMult = m_fFadeValue;
}



void TLensFlare::Render(const TMatrix4& tmCamera) // FUNCTION: SHH 0x10731650
{
	if (m_aState != EOff)
	{
		TParticleRenderAttributes aRenderAttribs;
		if (m_fFadeValue > 0.0f)
		{
			if (m_pGlowList)
			{
				GetRenderAttributes_Glow(aRenderAttribs);
				TParticleSynthInterface::GetInterface()->Render(m_pGlowList, aRenderAttribs, 0, tmCamera, m_tmMatrix, TRndScene::GetDefaultWorldListID(), false, false);
			}
			if (m_pReflectionList)
			{
				GetRenderAttributes_Reflections(aRenderAttribs);
				TParticleSynthInterface::GetInterface()->Render(m_pReflectionList, aRenderAttribs, 0, tmCamera, m_tmMatrix, TRndScene::GetDefaultWorldListID(), false, false);
			}
		}
	}
}

void TLensFlare::Render(const TMatrix4& tmCamera, const TRGBA& washOutColor) // FUNCTION: SHH 0x107317a0
{
	if (m_aState != EOff)
	{
		TParticleRenderAttributes aRenderAttribs;
		if (m_fFadeValue > 0.0f)
		{
			TVector cameraToLight = m_tmMatrix.rl - tmCamera.rl;
			cameraToLight.Normalize();
			float fDotCameraLight = tmCamera.rz ^ cameraToLight;
			if (fDotCameraLight >= 0.0f)
			{
				if (m_pGlowList)
				{
					GetRenderAttributes_Glow(aRenderAttribs);
					TParticleSynthInterface::GetInterface()->Render(m_pGlowList, aRenderAttribs, 0, tmCamera, m_tmMatrix, TRndScene::GetDefaultWorldListID(), false, false);
				}
				if (m_pReflectionList)
				{
					GetRenderAttributes_Reflections(aRenderAttribs);
					TParticleSynthInterface::GetInterface()->Render(m_pReflectionList, aRenderAttribs, 0, tmCamera, m_tmMatrix, TRndScene::GetDefaultWorldListID(), false, false);
				}

				if (m_aRenderOptions.m_flgOptions & 2)
				{
					float angleToLight = MACos(fDotCameraLight) * 57.29578f;
					TRGBA rgbaWashout(m_aRenderOptions.m_rgbWashoutColor);
					float fDot = (-m_tmMatrix.rz) ^ tmCamera.rz;
					if (fDot >= 0.0f)
					{
						float angle = MACos(fDot) * 57.29578f + angleToLight;
						if (angle < m_aRenderOptions.m_fWashoutAngle)
						{
							rgbaWashout.a = (m_aRenderOptions.m_fWashoutAngle - angle) / m_aRenderOptions.m_fWashoutAngle;
							rgbaWashout.a = rgbaWashout.a * rgbaWashout.a;
							if (rgbaWashout.a > m_aRenderOptions.m_fMaxWashAlpha)
								rgbaWashout.a = m_aRenderOptions.m_fMaxWashAlpha;
							TRnd2DPrim::FullScreenRectangle(TColor(rgbaWashout), true, 0.0f, false, TRndScene::GetDefaultUI2DListID());
						}
					}
				}
			}
		}
	}
}

















































bool TLensFlare::GetFadeAngleData(float& fFadeBegin, float& fFadeEnd) // FUNCTION: SHH 0x10731b50
{
	if (m_aRenderOptions.m_flgOptions & RENDEROPT_VIEW_ANGLE_FADE)
	{
		fFadeBegin = m_aRenderOptions.m_fViewFadeAngleBegin;
		fFadeEnd = m_aRenderOptions.m_fViewFadeAngleEnd;
		return true;
	}

	return false;
}

void TLensFlare::Prop_Serialize(TPropertySystem* pPropertySystem) // FUNCTION: SHH 0x10731b90
{
	pPropertySystem->Prop_AddStr("Lensflare Name", m_strLensFlareName, 0)->SetHelpText("Name of the Lensflare");
	pPropertySystem->Prop_AddIGrp_("Glow Properties", m_aGlow, 0, __FILE__, __LINE__);
	pPropertySystem->Prop_AddIGrp_("Reflection Properties", m_aReflect, 0, __FILE__, __LINE__);
	pPropertySystem->Prop_AddIGrp_("Render Options", m_aRenderOptions, 0, __FILE__, __LINE__);
	pPropertySystem->Prop_AddTfm("CopiedWorldPosition", m_tmMatrix, 6);
}




void* TLensFlare::ResourceSerialize(TArchive& aArchive) // FUNCTION: SHH 0x10731c60
{
	Mem_PushCategory("Lensflare", MEMORYGROUP_PROGRAMMING);
	TLensFlare* pDst = new TLensFlare();
	TString strError;

	ASSERT(pDst);
	Mem_PopCategory("Lensflare");
	return pDst;
}










void TLensFlare::ResourceFree(void* pData) // FUNCTION: SHH 0x10731d50
{
	delete static_cast<TLensFlare*>(pData);
}

void TLensFlare::Setup() // FUNCTION: SHH 0x10731d90
{
}



INSTANCE_IMPLEMENT(ILensFlare, IEntity) // FUNCTION: SHH 0x10731da0 // FUNCTION: SHH 0x10731db0 // FUNCTION: SHH 0x10731dc0 // FUNCTION: SHH 0x10731dd0 // FUNCTION: SHH 0x10731de0


ILensFlare::ILensFlare() // FUNCTION: SHH 0x10731e20
	: m_fLength(0.0f), m_nQuantity(1), m_bLockToWorld(true), m_washOutColor(1.0f, 1.0f, 1.0f, 1.0f), m_bSerializeOut(true)
{
	m_pLensFlare = &m_aLensFlare;
	managerFlags |= MANAGERFLAG_UNK8;
	managerSortOrder = 6;
	m_renderClassify = 12;
	m_LastTimeStamp = 0.0f;
}








ILensFlare::~ILensFlare() // FUNCTION: SHH 0x10731fa0
{
	Cleanup();
}

void ILensFlare::Cleanup() // FUNCTION: SHH 0x10732020
{
	if (m_pLensFlare)
		m_pLensFlare->Cleanup();
}





void ILensFlare::SetLensFlare(TLensFlare* pLensFlare) // FUNCTION: SHH 0x10732050
{
	m_pLensFlare = pLensFlare; // NOTE: original overwrites this assignment.
	m_pLensFlare = &m_aLensFlare;
	if (m_pLensFlare)
		m_pLensFlare->Init();
	else
		Cleanup();
}



bool ILensFlare::Init_Pool(TFXParticleBasic*& pPool, int nCount) // FUNCTION: SHH 0x107320a0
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


void ILensFlare::SlayEd_Init() // FUNCTION: SHH 0x10732170
{
}








void ILensFlare::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10732180
{
	dList.Add(new TInstRenderDataSprite("Lensflare", 32.0f));
	if (m_pLensFlare)
	{
		dList.Add(new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_pLensFlare->GetRenderOptions().m_fBoundSphere));
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
}





int ILensFlare::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x107323d0
{
	return 2;
}













void ILensFlare::SlayEd_Trigger() // FUNCTION: SHH 0x107323f0
{
}


TMatrix4 ILensFlare::GetInterpolatedMatrix(int ii) // FUNCTION: SHH 0x10732400
{
	TMatrix4 tm(Mtx_GetWorld());
	if (m_fLength > 0.0f && m_nQuantity > 1 && ii < m_nQuantity)
	{
		TVector vEnd = tm * TVector(0.0f, 0.0f, m_fLength);
		TVector vDelta = vEnd - tm.rl;
		vDelta *= (float)(1.0 / (float)(m_nQuantity - 1));
		tm.rl = Mtx_GetWorld().rl + vDelta * (float)ii;
	}

	return tm;
}




bool ILensFlare::Init() // FUNCTION: SHH 0x107325b0
{
	if (!IEntity::Init())
		return false;

	if (m_pLensFlare)
		return m_pLensFlare->Init();

	return true;
}



















void ILensFlare::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x107325f0
{

	if (m_pLensFlare)
	{
		TMatrix4 tmCamera = TGO::GetCamera()->Mtx_GetWorld();
		m_pLensFlare->UpdatePosition(Mtx_GetWorld());
		if (m_pLensFlare->Apply_ScreenEdgeFade())
		{
			m_pLensFlare->UpdateLens(params.elapsed, tmCamera);
			m_pLensFlare->Render(tmCamera, m_washOutColor);
		}
	}










}


bool ILensFlare::Render_Init() // FUNCTION: SHH 0x107326a0
{
	m_boundSphere.m_center = Mtx_GetPosition();
	m_boundSphere.m_radius = m_pLensFlare->m_aRenderOptions.m_fBoundSphere;











	return true;
}















void ILensFlare::Prop_Serialize() // FUNCTION: SHH 0x10732720
{
	IObject::Prop_Serialize(); GetScriptDef()->Prop_AddIGrp_("LensFlare", m_aLensFlare, 0, __FILE__, __LINE__);
	GetScriptDef()->Prop_AddFlt("Length", m_fLength, 0, 0.0f, 1e38f)->nSlayEdPropType = 1;
	GetScriptDef()->Prop_AddInt("Copies", m_nQuantity, 0, 0, 100)->nSlayEdPropType = 1;
	GetScriptDef()->Prop_AddBool("Lock to World", m_bLockToWorld, 0)->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddClr("Wash Out Color", *(TRGB*)&m_washOutColor.r, 0);
	m_washOutColor.a = 1.0f;
}

// FUNCTION: SHH 0x10733c10
// FUNCTION: SHH 0x10733c50
// FUNCTION: SHH 0x10733cc0
// FUNCTION: SHH 0x107341e0
// FUNCTION: SHH 0x10734f30

// FUNCTION: SHH 0x10734470 ??0?$TArray@UTLens_GlowElement@@@@QAE@XZ
template TArray<TLens_GlowElement>::TArray();
// FUNCTION: SHH 0x107344f0 ??1?$TArray@UTLens_GlowElement@@@@UAE@XZ
template TArray<TLens_GlowElement>::~TArray();
// FUNCTION: SHH 0x10734600 ?Clear@?$TArray@UTLens_GlowElement@@@@QAEXXZ
template void TArray<TLens_GlowElement>::Clear();
// FUNCTION: SHH 0x107346a0 ?OnHeapSwitch@?$TArray@UTLens_GlowElement@@@@UAEXXZ
template void TArray<TLens_GlowElement>::OnHeapSwitch();
// FUNCTION: SHH 0x107346e0 ?OnHeapReset@?$TArray@UTLens_GlowElement@@@@UAEXXZ
template void TArray<TLens_GlowElement>::OnHeapReset();
// FUNCTION: SHH 0x107347c0 ?Add@?$TArray@UTLens_GlowElement@@@@QAEHABUTLens_GlowElement@@@Z
template int TArray<TLens_GlowElement>::Add(TLens_GlowElement const&);
// FUNCTION: SHH 0x10734970 ??0?$TArray@UTLens_ReflectElement@@@@QAE@XZ
template TArray<TLens_ReflectElement>::TArray();
// FUNCTION: SHH 0x107349f0 ??1?$TArray@UTLens_ReflectElement@@@@UAE@XZ
template TArray<TLens_ReflectElement>::~TArray();
// FUNCTION: SHH 0x10734b00 ?Clear@?$TArray@UTLens_ReflectElement@@@@QAEXXZ
template void TArray<TLens_ReflectElement>::Clear();
// FUNCTION: SHH 0x10734ba0 ?OnHeapSwitch@?$TArray@UTLens_ReflectElement@@@@UAEXXZ
template void TArray<TLens_ReflectElement>::OnHeapSwitch();
// FUNCTION: SHH 0x10734be0 ?OnHeapReset@?$TArray@UTLens_ReflectElement@@@@UAEXXZ
template void TArray<TLens_ReflectElement>::OnHeapReset();
// FUNCTION: SHH 0x10734cc0 ?Add@?$TArray@UTLens_ReflectElement@@@@QAEHABUTLens_ReflectElement@@@Z
template int TArray<TLens_ReflectElement>::Add(TLens_ReflectElement const&);
// FUNCTION: SHH 0x10734ef0 ??_E?$TArray@UTLens_GlowElement@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10735000 ??_G?$TArray@UTLens_ReflectElement@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10735040 ?At@?$TArray@UTLens_GlowElement@@@@QAEAAUTLens_GlowElement@@H@Z
template TLens_GlowElement& TArray<TLens_GlowElement>::At(int);
// FUNCTION: SHH 0x10735130 ?At@?$TArray@UTLens_GlowElement@@@@QBEABUTLens_GlowElement@@H@Z
template TLens_GlowElement const& TArray<TLens_GlowElement>::At(int)const ;
// FUNCTION: SHH 0x10735220 ?Expand@?$TArray@UTLens_GlowElement@@@@AAEXH@Z
template void TArray<TLens_GlowElement>::Expand(int);
// FUNCTION: SHH 0x107352c0 ?MoveToNewBuffer@?$TArray@UTLens_GlowElement@@@@AAEXXZ
template void TArray<TLens_GlowElement>::MoveToNewBuffer();
// FUNCTION: SHH 0x10735340 ?At@?$TArray@UTLens_ReflectElement@@@@QAEAAUTLens_ReflectElement@@H@Z
template TLens_ReflectElement& TArray<TLens_ReflectElement>::At(int);
// FUNCTION: SHH 0x10735430 ?At@?$TArray@UTLens_ReflectElement@@@@QBEABUTLens_ReflectElement@@H@Z
template TLens_ReflectElement const& TArray<TLens_ReflectElement>::At(int)const ;
// FUNCTION: SHH 0x10735520 ?Expand@?$TArray@UTLens_ReflectElement@@@@AAEXH@Z
template void TArray<TLens_ReflectElement>::Expand(int);
// FUNCTION: SHH 0x107355c0 ?MoveToNewBuffer@?$TArray@UTLens_ReflectElement@@@@AAEXXZ
template void TArray<TLens_ReflectElement>::MoveToNewBuffer();
// FUNCTION: SHH 0x10735da0 ??1?$TProperty_GroupList@UTLens_GlowElement@@@@UAE@XZ
template TProperty_GroupList<TLens_GlowElement>::~TProperty_GroupList();
// FUNCTION: SHH 0x10735dc0 ??1?$TProperty_GroupList@UTLens_ReflectElement@@@@UAE@XZ
template TProperty_GroupList<TLens_ReflectElement>::~TProperty_GroupList();
// FUNCTION: SHH 0x10735de0 ?GetTypeInfo@?$TProperty_GroupList@UTLens_GlowElement@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLens_GlowElement>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10735e10 ?IsTypeOf@?$TProperty_GroupList@UTLens_GlowElement@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLens_GlowElement>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10735e90 ?GetParentTypeInfo@?$TProperty_GroupList@UTLens_GlowElement@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLens_GlowElement>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10735ec0 ?GetTypeName@?$TProperty_GroupList@UTLens_GlowElement@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLens_GlowElement>::GetTypeName();
// FUNCTION: SHH 0x10735ee0 ?NewProperty@?$TProperty_GroupList@UTLens_GlowElement@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLens_GlowElement>::NewProperty()const ;
// FUNCTION: SHH 0x10735fc0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLens_GlowElement@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLens_GlowElement>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10735ff0 ?GetValue@?$TProperty_GroupList@UTLens_GlowElement@@@@UBEPAUTLens_GlowElement@@QAXF@Z
template TLens_GlowElement* TProperty_GroupList<TLens_GlowElement>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10736090 ?SetValue@?$TProperty_GroupList@UTLens_GlowElement@@@@UAEXPAXABQAUTLens_GlowElement@@F@Z
template void TProperty_GroupList<TLens_GlowElement>::SetValue(void*, TLens_GlowElement* const&, short);
// FUNCTION: SHH 0x10736100 ?SerializeList@?$TProperty_GroupList@UTLens_GlowElement@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLens_GlowElement>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x107361e0 ?SerializeItem@?$TProperty_GroupList@UTLens_GlowElement@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLens_GlowElement>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10736240 ?ConstrainItem@?$TProperty_GroupList@UTLens_GlowElement@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLens_GlowElement>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10736280 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::NewProperty()const ;
// FUNCTION: SHH 0x10736330 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x107363a0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x107363e0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10736420 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10736480 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10736500 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::Constrain(void*, short);
// FUNCTION: SHH 0x107365b0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLens_GlowElement@@@@QAX@Z
template TArray<TLens_GlowElement>& TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10736610 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLens_GlowElement@@QAXF@Z
template TLens_GlowElement& TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x107366d0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLens_GlowElement>, TLens_GlowElement, TProperty_GroupInterface, TLens_GlowElement*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10736750 ?GetTypeInfo@?$TProperty_GroupList@UTLens_ReflectElement@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLens_ReflectElement>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10736780 ?IsTypeOf@?$TProperty_GroupList@UTLens_ReflectElement@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLens_ReflectElement>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10736800 ?GetParentTypeInfo@?$TProperty_GroupList@UTLens_ReflectElement@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLens_ReflectElement>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10736830 ?GetTypeName@?$TProperty_GroupList@UTLens_ReflectElement@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLens_ReflectElement>::GetTypeName();
// FUNCTION: SHH 0x10736850 ?NewProperty@?$TProperty_GroupList@UTLens_ReflectElement@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLens_ReflectElement>::NewProperty()const ;
// FUNCTION: SHH 0x10736930 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLens_ReflectElement@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLens_ReflectElement>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10736960 ?GetValue@?$TProperty_GroupList@UTLens_ReflectElement@@@@UBEPAUTLens_ReflectElement@@QAXF@Z
template TLens_ReflectElement* TProperty_GroupList<TLens_ReflectElement>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10736a00 ?SetValue@?$TProperty_GroupList@UTLens_ReflectElement@@@@UAEXPAXABQAUTLens_ReflectElement@@F@Z
template void TProperty_GroupList<TLens_ReflectElement>::SetValue(void*, TLens_ReflectElement* const&, short);
// FUNCTION: SHH 0x10736aa0 ?SerializeList@?$TProperty_GroupList@UTLens_ReflectElement@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLens_ReflectElement>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10736ba0 ?SerializeItem@?$TProperty_GroupList@UTLens_ReflectElement@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLens_ReflectElement>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10736c00 ?ConstrainItem@?$TProperty_GroupList@UTLens_ReflectElement@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLens_ReflectElement>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10736c40 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::NewProperty()const ;
// FUNCTION: SHH 0x10736cf0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10736d80 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10736dc0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10736e00 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10736e60 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10736ee0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::Constrain(void*, short);
// FUNCTION: SHH 0x10736f90 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLens_ReflectElement@@@@QAX@Z
template TArray<TLens_ReflectElement>& TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10736ff0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLens_ReflectElement@@QAXF@Z
template TLens_ReflectElement& TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x107370b0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLens_ReflectElement>, TLens_ReflectElement, TProperty_GroupInterface, TLens_ReflectElement*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10737130 ??_E?$TProperty_GroupList@UTLens_GlowElement@@@@UAEPAXI@Z// FUNCTION: SHH 0x107372c0 ?SetLength@?$TArray@UTLens_GlowElement@@@@QAEXHABUTLens_GlowElement@@@Z
template void TArray<TLens_GlowElement>::SetLength(int, TLens_GlowElement const&);
// FUNCTION: SHH 0x10737400 ?Remove@?$TArray@UTLens_GlowElement@@@@QAE_NH@Z
template bool TArray<TLens_GlowElement>::Remove(int);
// FUNCTION: SHH 0x10737470 ?SetAllocLength@?$TArray@UTLens_GlowElement@@@@QAEXH@Z
template void TArray<TLens_GlowElement>::SetAllocLength(int);
// FUNCTION: SHH 0x107375d0 ?Allocate@?$TArray@UTLens_GlowElement@@@@CAPAUTLens_GlowElement@@H@Z
template TLens_GlowElement* TArray<TLens_GlowElement>::Allocate(int);
// FUNCTION: SHH 0x107376e0 ?SetLength@?$TArray@UTLens_ReflectElement@@@@QAEXHABUTLens_ReflectElement@@@Z
template void TArray<TLens_ReflectElement>::SetLength(int, TLens_ReflectElement const&);
// FUNCTION: SHH 0x10737840 ?Remove@?$TArray@UTLens_ReflectElement@@@@QAE_NH@Z
template bool TArray<TLens_ReflectElement>::Remove(int);
// FUNCTION: SHH 0x107378b0 ?SetAllocLength@?$TArray@UTLens_ReflectElement@@@@QAEXH@Z
template void TArray<TLens_ReflectElement>::SetAllocLength(int);
// FUNCTION: SHH 0x10737a10 ?Allocate@?$TArray@UTLens_ReflectElement@@@@CAPAUTLens_ReflectElement@@H@Z
template TLens_ReflectElement* TArray<TLens_ReflectElement>::Allocate(int);
// FUNCTION: SHH 0x10737b40 ??$rtti_cast@U?$TProperty_GroupList@UTLens_GlowElement@@@@@@YAPAU?$TProperty_GroupList@UTLens_GlowElement@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLens_GlowElement>* rtti_cast<TProperty_GroupList<TLens_GlowElement> >(TRTTI*);
// FUNCTION: SHH 0x10737bb0 ??$rtti_cast@U?$TProperty_GroupList@UTLens_ReflectElement@@@@@@YAPAU?$TProperty_GroupList@UTLens_ReflectElement@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLens_ReflectElement>* rtti_cast<TProperty_GroupList<TLens_ReflectElement> >(TRTTI*);
// FUNCTION: SHH 0x10737c20 ?Erase@?$TArray@UTLens_GlowElement@@@@QAEXPAUTLens_GlowElement@@0@Z
template void TArray<TLens_GlowElement>::Erase(TLens_GlowElement*, TLens_GlowElement*);
// FUNCTION: SHH 0x10737de0 ?Erase@?$TArray@UTLens_ReflectElement@@@@QAEXPAUTLens_ReflectElement@@0@Z
template void TArray<TLens_ReflectElement>::Erase(TLens_ReflectElement*, TLens_ReflectElement*);
// FUNCTION: SHH 0x10737fd0 ?CreateInstance@?$TScriptDefTemplate@UILensFlare@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILensFlare>::CreateInstance();
// FUNCTION: SHH 0x10738150 ?GetTypeInfo@?$TScriptDefTemplate@UILensFlare@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ILensFlare>::GetTypeInfo();
// FUNCTION: SHH 0x10738180 ?CreateDefaultInstance@?$TScriptDefTemplate@UILensFlare@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILensFlare>::CreateDefaultInstance();

// Remaining functions owned by this object.






// FUNCTION: SHH 0x10733d30 ??4TLensFlare_RenderOpts@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10733e70 ?SetElementCount@TRndImmStream@@QAEXG@Z
// FUNCTION: SHH 0x10733f50 ??0TParticleRenderAttributes@@QAE@XZ
// FUNCTION: SHH 0x10734220 ?GetIndex@?$TParticlePool@UTFXParticleBasic@@@@QAEHPAUTFXParticleBasic@@@Z
// FUNCTION: SHH 0x107342b0 ?Allocate@?$TParticlePool@UTFXParticleBasic@@@@QAEPAUTFXParticleBasic@@XZ
// FUNCTION: SHH 0x10734390 ?FreeChain@?$TParticlePool@UTFXParticleBasic@@@@QAEXPAUTFXParticleBasic@@@Z
// FUNCTION: SHH 0x10735640 ??$Prop_AddGrpList__@UTLens_GlowElement@@UTPropertySystem@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLens_GlowElement@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TLens_GlowElement, TPropertySystem>(const char*, TArray<TLens_GlowElement>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x10735a60 ??$Prop_AddGrpList__@UTLens_ReflectElement@@UTPropertySystem@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLens_ReflectElement@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TLens_ReflectElement, TPropertySystem>(const char*, TArray<TLens_ReflectElement>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x10737170 ??4TLens_GlowElement@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10737200 ??_G?$TProperty_GroupList@UTLens_ReflectElement@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10737240 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_GlowElement@@@@UTLens_GlowElement@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10737280 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLens_ReflectElement@@@@UTLens_ReflectElement@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10737620 ??$UninitializedCopy@PAUTLens_GlowElement@@PAU1@@opt@@YAXPAUTLens_GlowElement@@00@Z
// FUNCTION: SHH 0x10737a60 ??$UninitializedCopy@PAUTLens_ReflectElement@@PAU1@@opt@@YAXPAUTLens_ReflectElement@@00@Z
// FUNCTION: SHH 0x10737d20 ??$Move@PAUTLens_GlowElement@@PAU1@@opt@@YAXPAUTLens_GlowElement@@00@Z
// FUNCTION: SHH 0x10737ef0 ??$Move@PAUTLens_ReflectElement@@PAU1@@opt@@YAXPAUTLens_ReflectElement@@00@Z
// FUNCTION: SHH 0x10738320 ??_G?$TScriptDefTemplate@UILensFlare@@@@UAEPAXI@Z
