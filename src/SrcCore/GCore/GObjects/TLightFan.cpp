#include "TLightFan.h"
#include "InstanceManager.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "GO.h"
#include "IObject.h"
#include "StdMathPlane.h"
#include "StdMem_Track.h"

static const char* s_attenuationTypes[RND_LIGHT_ATTENUATION_NUMTYPES] = { "None", "Linear", "Exponential" };



TLightFanProjector::TLightFanProjector() : m_rgbColor(1.0f, 1.0f, 1.0f), m_fFOV(45.0f), m_fNearClip(1.0f), m_fFarClip(400.0f), m_intensity(1.0f), m_bCastShadows(true), m_attenuationType(RND_LIGHT_ATTENUATION_NONE), m_pProjectorLight(0) // FUNCTION: SHH 0x107c9b70
{
}

TLightFanProjector::~TLightFanProjector() // FUNCTION: SHH 0x107c9c30
{
	Clear();
}

void TLightFanProjector::Init() // FUNCTION: SHH 0x107c9c80
{
	if (!m_strSpotLightTexture.IsEmpty() && TGO::RunningEngine())
	{
		m_hndTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_strSpotLightTexture, true);
		if (!m_hndTexture.IsPtrValid())
		{
			Warning(WARNING_FXArt, TString("Failed to load projector light texture: %s", m_strSpotLightTexture));
		}


		if ((m_pProjectorLight = new TRndProjectorLight(RND_LIGHT_SPOT, m_attenuationType, m_bCastShadows, false, true)))
		{
			m_pProjectorLight->SetFOV(m_fFOV * 0.017453292f);
			m_pProjectorLight->SetColor(m_rgbColor);
			m_pProjectorLight->SetNearClip(m_fNearClip);
			m_pProjectorLight->SetFarClip(m_fFarClip);
		}
	}



}

void TLightFanProjector::PreCache() // FUNCTION: SHH 0x107c9f90
{
	if (!m_strSpotLightTexture.IsEmpty() && TGO::RunningEngine())
	{
		StdGetInterface()->base.pIF->pRes->PreCache(*m_strSpotLightTexture, RESOURCETYPE_TEXTURE, 0);
	}
}

void TLightFanProjector::Clear() // FUNCTION: SHH 0x107ca040
{
	if (m_pProjectorLight)
	{

		m_pProjectorLight->MarkForDeletion();
		m_pProjectorLight = 0;
	}
}














void TLightFanProjector::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107ca080
{
	pDef->Prop_AddRes("Spotlight Texture", "textures\\lensflares", "textures\\lensflares", ".syt", m_strSpotLightTexture, 0)->SetHelpText("Texture resource used to render projector.");
	pDef->Prop_AddFlt("Intensity", m_intensity, 0, 0.0f, 1e38f);
	pDef->Prop_AddClr("Color", m_rgbColor, 0)->SetHelpText("Color of the projected lighting.");
	pDef->Prop_AddFlt("FOV", m_fFOV, 0, 0.0f, 270.0f)->SetHelpText("Size of the projector, measured as a spread angle from the light source.");
	pDef->Prop_AddFlt("Near Clip Distance", m_fNearClip, 0, 0.0f, 1.0f)->SetHelpText("Closest distance from the light source where the projector will be rendered.");
	pDef->Prop_AddFlt("Far Clip Distance", m_fFarClip, 0, 0.0f, 1e38f)->SetHelpText("Farthest distance from the light source where the projector will be rendered.");
	pDef->Prop_AddDrp("Attenuation Type", *(unsigned int*)&m_attenuationType, 0, s_attenuationTypes, RND_LIGHT_ATTENUATION_NUMTYPES);
}










TLightFan::TLightFan() : m_rgbColor(1.0f, 1.0f, 1.0f), m_fAlpha(0.8f), m_fStartWidth(0.0f), m_fEndWidth(30.0f), m_fLength(60.0f), m_nWidthSegments(9), m_nLengthSegments(15), m_bEnableProjector(false), m_bDisableLightFan(false) // FUNCTION: SHH 0x107ca1e0
{
	m_rgbColor.Set(1.0f, 1.0f, 1.0f);
	m_strTexture.Set("textures\\lensflares\\spotlightStrip");
	m_nVerts = (m_nLengthSegments * 2 + 2) * m_nWidthSegments;
}

TLightFan::~TLightFan() // FUNCTION: SHH 0x107ca340
{
	Clear();
}

void TLightFan::Clear() // FUNCTION: SHH 0x107ca3a0
{
	m_aProjector.Clear();
}

void TLightFan::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107ca3c0
{
	pDef->Prop_AddRes("Texture", "textures\\lensflares\\", "textures\\lensflares\\", ".syt", m_strTexture, 0)->SetHelpText("Texture resource used to render spotlight.");
	pDef->Prop_AddClr("Color", m_rgbColor, 0)->SetHelpText("Color of the Light Fan.");
	pDef->Prop_AddFlt("Alpha", m_fAlpha, 0, 0.0f, 1.0f)->SetHelpText("Base alpha of the Light Fan.");
	pDef->Prop_AddFlt("Length", m_fLength, 0, -1e38f, 1e38f)->SetHelpText("Length of the light.");
	pDef->Prop_AddFlt("Start Width", m_fStartWidth, 0, -1e38f, 1e38f)->SetHelpText("Starting width of the Light Fan.");
	pDef->Prop_AddFlt("End Width", m_fEndWidth, 0, -1e38f, 1e38f)->SetHelpText("Ending width of the Light Fan.");
	pDef->Prop_AddInt("Width Segments", m_nWidthSegments, 0, 1, 30)->SetHelpText("Number of segments along the light's width.");
	pDef->Prop_AddInt("Length Segments", m_nLengthSegments, 0, 1, 30)->SetHelpText("Number of segments along the light's length.");
	pDef->Prop_AddBool("Use Projector Lighting", m_bEnableProjector, 0)->SetHelpText("Enables ");
	pDef->Prop_AddBool("Disable Light Fan", m_bDisableLightFan, 0)->SetHelpText("Will disable the light fan but leave the projector light enable");
	pDef->Prop_AddGrp_("Projector", m_aProjector, 0, __FILE__, __LINE__);
}

void TLightFan::Init() // FUNCTION: SHH 0x107ca630
{
	Clear();

	if (!m_strTexture.IsEmpty())
	{
		m_hndTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_strTexture, true);
	}

	if (m_bEnableProjector)
	{
		m_aProjector.Init();
	}

	m_nVerts = (m_nLengthSegments * 2 + 2) * m_nWidthSegments;
}

void TLightFan::PreCache() // FUNCTION: SHH 0x107ca6f0
{
	if (!m_strTexture.IsEmpty())
	{
		StdGetInterface()->base.pIF->pRes->PreCache(*m_strTexture, RESOURCETYPE_TEXTURE, 0);
	}

	m_aProjector.PreCache();
}


void TLightFan::Render(const TMatrix4& tmWorld) // STUB: SHH 0x107ca7a0 // Retail calls TVectorP(const TVector&) and TVector(const TVectorP&) out of line; StdMathVector.h inlines them.
{
	struct TInline
	{
		static float Lerp(float t, float a, float b) // FUNCTION: SHH 0x107caeb0
		{
			return (b - a) * t + a;
		}
	};

	const TMatrix4& tmCam = TGO::GetCamera()->Mtx_GetWorld();
	TVector vSide = tmWorld.ry % tmCam.rz;
	vSide.Normalize();

	TRndImm::SetMaterial(m_hndTexture, 10, RND_FINALBLEND_ADD_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	TRndImmStreamAPI* pStream = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 0x41, m_nVerts, (eRndCoordSystem)0, 3);
	if (pStream)
	{
		float fDot = tmCam.ry ^ tmWorld.rz;
		float fFade = 1.0f;

		const TVector& vDir = tmWorld.ry;
		TPlane plane;
		plane.n = TVectorP(vDir);
		plane.d = vDir ^ tmWorld.rl;

		float fDot2 = TVector(plane.n) ^ tmCam.rl;
		float fDist = fDot2 - plane.d;
		if (fDist > 0.0f)
		{
			TVector vProj = tmWorld.rl + tmWorld.ry * fDist;
			float fLenSq = (vProj - tmCam.rl).LengthSquared();
			if (fLenSq < 10000.0f)
			{
				fFade = fLenSq / 10000.0f;
			}
		}

		TColor rgbColor;
		rgbColor.Set(TRGBA(m_fAlpha * fFade, m_rgbColor.r, m_rgbColor.g, m_rgbColor.b));

		float fLen = 0.0f;
		for (int i = 0; i < m_nWidthSegments; ++i)
		{
			float fU0 = (float)i / (float)m_nWidthSegments;
			float fU1 = (float)(i + 1) / (float)m_nWidthSegments;

			TVector2 uv0, uv1;
			uv0.x = fU0;
			uv1.x = fU1;

			fU0 = fU0 * 2.0f - 1.0f;
			fU1 = fU1 * 2.0f - 1.0f;

			for (int j = 0; j < m_nLengthSegments + 1; ++j)
			{
				float fT = (float)j / (float)m_nLengthSegments;
				fLen = fT * m_fLength;

				uv0.y = fT - 0.02f;
				uv1.y = fT - 0.02f;

				float fInvT = 1.0f - fT;
				float fWidth = TInline::Lerp(fT, m_fStartWidth, m_fEndWidth);

				TVector vCenter = tmWorld.rl + tmWorld.ry * fLen;
				TVector vPos = vCenter + vSide * (fWidth * fU0);

				pStream->SetPosition(vPos.x, vPos.y, vPos.z);
				pStream->SetColor(rgbColor);
				pStream->SetUV(uv0.x, uv0.y);
				pStream->Next();

				vPos = vCenter + vSide * (fWidth * fU1);

				pStream->SetPosition(vPos.x, vPos.y, vPos.z);
				pStream->SetUV(uv1.x, uv1.y);
				pStream->SetColor(rgbColor);
				pStream->Next();
			}

			pStream->BreakStrip();
		}

		TRndImm::End();
	}
}

void TLightFan::Tick(float fTimeElapsed) // FUNCTION: SHH 0x107caed0
{

}









TLightFanFlare::TLightFanFlare() : m_bEnableFan(true), m_bEnableFlare(false), m_bTurnedOn(true) // FUNCTION: SHH 0x107caee0
{
}

TLightFanFlare::~TLightFanFlare() // FUNCTION: SHH 0x107caf50
{
}

void TLightFanFlare::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107cafa0
{
	pDef->Prop_AddBool("Enable Light Fan", m_bEnableFan, 0);
	pDef->Prop_AddGrp_("Light Fan", m_aFan, 0, __FILE__, __LINE__);
	pDef->Prop_AddBool("Enable Light Flare", m_bEnableFlare, 0);
	pDef->Prop_AddGrp_("Light Flare", m_aLensflare, 0, __FILE__, __LINE__);
}

void TLightFanFlare::Init() // FUNCTION: SHH 0x107cb080
{
	m_aFan.Init();
	m_aLensflare.Init();
}

void TLightFanFlare::PreCache() // FUNCTION: SHH 0x107cb0a0
{
	m_aFan.PreCache();
	m_aLensflare.PreCache();
}

void TLightFanFlare::Render(const TGTickParams& params, const TMatrix4& tmWorld) // FUNCTION: SHH 0x107cb0c0
{
	if (m_bTurnedOn)
	{
		TMatrix4 tmCamera = TGO::GetCamera()->Mtx_GetWorld();
		m_aFan.Render(tmWorld);
		m_aLensflare.UpdatePosition(tmWorld);
		if (m_aLensflare.Apply_ScreenEdgeFade())
		{
			m_aLensflare.UpdateLens(params.elapsed, tmCamera);
			m_aLensflare.Render(tmCamera);
		}
	}





}

void TLightFanFlare::Tick(float fTimeElapsed) // FUNCTION: SHH 0x107cb160
{
}

// FUNCTION: SHH 0x107cb6f0 ??$Prop_AddGrp__@UTLensFlare@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTLensFlare@@G0H@Z
