#include "RenderAPI.h"
#include "TLightFan.h"
#include "InstanceManager.h"
#include "Scene/RndLight.hpp"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "Geometry/RndImm.h"
#include "Scene/RndScene.h"
#include "GO.h"
#include "IObject.h"
#include "StdMathPlane.h"
#include "StdMem_Track.h"
static const char* ATTENUATION_TYPES[] = { "None", "Linear", "Exponential", 0 };


// Sets up a white projector with a 45 degree angle and a range from 1 to 400, but creates no light yet.
TLightFanProjector::TLightFanProjector() : m_rgbColor(1.0f, 1.0f, 1.0f), m_fFOV(45.0f), m_fNearClip(1.0f), m_fFarClip(400.0f), m_intensity(1.0f), m_bCastShadows(true), m_attenuationType(RND_LIGHT_ATTENUATION_NONE), m_pProjectorLight(0) // FUNCTION: SHH 0x107c9b70
{
}
// Deletes the projector light.
TLightFanProjector::~TLightFanProjector() // FUNCTION: SHH 0x107c9c30
{
	Clear();
}
// Loads the texture and creates a light, if the engine runs and a texture is set. The light never shines.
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
// Precaches the projector's texture if the engine runs and a texture is set.
void TLightFanProjector::PreCache() // FUNCTION: SHH 0x107c9f90
{
	if (!m_strSpotLightTexture.IsEmpty() && TGO::RunningEngine())
	{
		StdGetInterface()->base.pIF->pRes->PreCache(*m_strSpotLightTexture, RESOURCETYPE_TEXTURE, 0);
	}
}
// Deletes the projector light, if there is one.
void TLightFanProjector::Clear() // FUNCTION: SHH 0x107ca040
{
	if (m_pProjectorLight)
	{

		m_pProjectorLight->MarkForDeletion();
		m_pProjectorLight = 0;
	}
}













// Exposes the projector's texture, intensity, color, angle, clip distances and attenuation to the editor.
void TLightFanProjector::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107ca080
{
	pDef->Prop_AddRes("Spotlight Texture", "textures\\lensflares", "textures\\lensflares", ".syt", m_strSpotLightTexture, 0)->SetHelpText("Texture resource used to render projector.");
	pDef->Prop_AddFlt("Intensity", m_intensity, 0, 0.0f, 1e38f);
	pDef->Prop_AddClr("Color", m_rgbColor, 0)->SetHelpText("Color of the projected lighting.");
	pDef->Prop_AddFlt("FOV", m_fFOV, 0, 0.0f, 270.0f)->SetHelpText("Size of the projector, measured as a spread angle from the light source.");
	pDef->Prop_AddFlt("Near Clip Distance", m_fNearClip, 0, 0.0f, 1.0f)->SetHelpText("Closest distance from the light source where the projector will be rendered.");
	pDef->Prop_AddFlt("Far Clip Distance", m_fFarClip, 0, 0.0f, 1e38f)->SetHelpText("Farthest distance from the light source where the projector will be rendered.");
	pDef->Prop_AddDrp("Attenuation Type", *(unsigned int*)&m_attenuationType, 0, ATTENUATION_TYPES, RND_LIGHT_ATTENUATION_NUMTYPES);
}









// Sets up a white fan, 60 units long and opening to 30 on each side of its axis. The projector is off.
TLightFan::TLightFan() : m_rgbColor(1.0f, 1.0f, 1.0f), m_fAlpha(0.8f), m_fStartWidth(0.0f), m_fEndWidth(30.0f), m_fLength(60.0f), m_nWidthSegments(9), m_nLengthSegments(15), m_bEnableProjector(false), m_bDisableLightFan(false) // FUNCTION: SHH 0x107ca1e0
{
	m_rgbColor.Set(1.0f, 1.0f, 1.0f);
	m_strTexture.Set("textures\\lensflares\\spotlightStrip");
	m_nVerts = (m_nLengthSegments * 2 + 2) * m_nWidthSegments;
}
// Deletes the projector light; the texture handle releases itself.
TLightFan::~TLightFan() // FUNCTION: SHH 0x107ca340
{
	Clear();
}
// Deletes the projector light and leaves the fan's settings alone.
void TLightFan::Clear() // FUNCTION: SHH 0x107ca3a0
{
	m_aProjector.Clear();
}
// Exposes the fan's texture, color, alpha, size, segment counts and projector settings to the editor.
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
// Loads the fan's texture, creates the projector light if enabled, and computes the vertex count.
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
// Precaches the textures of the fan and the projector, even if the projector is not enabled.
void TLightFan::PreCache() // FUNCTION: SHH 0x107ca6f0
{
	if (!m_strTexture.IsEmpty())
	{
		StdGetInterface()->base.pIF->pRes->PreCache(*m_strTexture, RESOURCETYPE_TEXTURE, 0);
	}

	m_aProjector.PreCache();
}

// Draws the fan turned to the camera; it fades as a camera in front of it gets within 100 units of its axis.
void TLightFan::Render(const TMatrix4& tmWorld) // FUNCTION: SHH 0x107ca7a0
{
	struct TInline
	{
		static float Lerp(float t, float a, float b) // FUNCTION: SHH 0x107caeb0
		{
			return (b - a) * t + a;
		}
	};
	const TMatrix4& tmCameraMatrix = TGO::GetCamera()->Mtx_GetWorld();
	TVector vSide = tmWorld.ry % tmCameraMatrix.rz;
	vSide.Normalize();

	TRndImm::SetMaterial(m_hndTexture, 10, RND_FINALBLEND_ADD_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 0x41, m_nVerts, (eRndCoordSystem)0, 3);

	if (pVtx)
	{

		float fDot = tmCameraMatrix.ry ^ tmWorld.rz; // R36: never read (X360 local fDot)

		float fAlphaScale = 1.0f;

		TPlane plnSpotLightPlane(tmWorld.ry, tmWorld.rl);
		float fDistanceToCamera = plnSpotLightPlane.DistanceToPlane(tmCameraMatrix.rl);
		if (fDistanceToCamera > 0.0f)
		{
			TVector vPointCloseToSpotLight = tmWorld.rl + tmWorld.ry * fDistanceToCamera;
			float fLengthSquared = (vPointCloseToSpotLight - tmCameraMatrix.rl).LengthSquared();

			if (fLengthSquared < 10000.0f)
			{
				fAlphaScale = fLengthSquared / 10000.0f;
			}
		}

		TColor rgbColor;
		rgbColor.Set(TRGBA(m_fAlpha * fAlphaScale, m_rgbColor.r, m_rgbColor.g, m_rgbColor.b));

		float fConeLength = 0.0f;
		TVector2 vTextureUV1, vTextureUV2;
		TVector vPosition;
		for (int ii = 0; ii < m_nWidthSegments; ++ii)
		{
			float fSideScale1 = (float)ii / (float)m_nWidthSegments;
			float fSideScale2 = (float)(ii + 1) / (float)m_nWidthSegments;
			vTextureUV1.x = fSideScale1;
			vTextureUV2.x = fSideScale2;
			fSideScale1 = fSideScale1 * 2.0f - 1.0f;
			fSideScale2 = fSideScale2 * 2.0f - 1.0f;

			for (int jj = 0; jj < m_nLengthSegments + 1; ++jj)
			{
				float fScale = (float)jj / (float)m_nLengthSegments;
				fConeLength = fScale * m_fLength;

				vTextureUV1.y = fScale - 0.02f;
				vTextureUV2.y = fScale - 0.02f;

				float fAlpha = 1.0f - fScale; // R36: never read (X360 local fAlpha)

				float fSideDistance = TInline::Lerp(fScale, m_fStartWidth, m_fEndWidth);

				TVector vForward = tmWorld.ry * fConeLength;
				TVector vStart = tmWorld.rl + vForward;

				vPosition = vStart + vSide * (fSideDistance * fSideScale1);

				pVtx->SetPosition(vPosition.x, vPosition.y, vPosition.z);
				pVtx->SetColor(rgbColor);
				pVtx->SetUV(vTextureUV1.x, vTextureUV1.y);
				pVtx->Next();

				vPosition = vStart + vSide * (fSideDistance * fSideScale2);

				pVtx->SetPosition(vPosition.x, vPosition.y, vPosition.z);
				pVtx->SetUV(vTextureUV2.x, vTextureUV2.y);
				pVtx->SetColor(rgbColor);
				pVtx->Next();
			}

			pVtx->BreakStrip();
		}

		TRndImm::End();
	}
}
// Does nothing.
void TLightFan::Tick(float fTimeElapsed) // FUNCTION: SHH 0x107caed0
{

}








// Starts turned on, with the fan enabled and the lens flare disabled.
TLightFanFlare::TLightFanFlare() : m_bEnableFan(true), m_bEnableFlare(false), m_bTurnedOn(true) // FUNCTION: SHH 0x107caee0
{
}
// The fan and flare members release what they own.
TLightFanFlare::~TLightFanFlare() // FUNCTION: SHH 0x107caf50
{
}
// Exposes the light fan and the lens flare, each with a switch to enable it, to the editor.
void TLightFanFlare::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x107cafa0
{
	pDef->Prop_AddBool("Enable Light Fan", m_bEnableFan, 0);
	pDef->Prop_AddGrp_("Light Fan", m_aFan, 0, __FILE__, __LINE__);
	pDef->Prop_AddBool("Enable Light Flare", m_bEnableFlare, 0);
	pDef->Prop_AddGrp_("Light Flare", m_aLensflare, 0, __FILE__, __LINE__);
}
// Sets up both the fan and the lens flare, whether they are enabled or not.
void TLightFanFlare::Init() // FUNCTION: SHH 0x107cb080
{
	m_aFan.Init();
	m_aLensflare.Init();
}
// Precaches the resources of both the fan and the lens flare.
void TLightFanFlare::PreCache() // FUNCTION: SHH 0x107cb0a0
{
	m_aFan.PreCache();
	m_aLensflare.PreCache();
}
// Draws the fan and the flare while turned on; it ignores the switches that enable each of them.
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
// Does nothing.
void TLightFanFlare::Tick(float fTimeElapsed) // FUNCTION: SHH 0x107cb160
{
}

// FUNCTION: SHH 0x107cb6f0 ??$Prop_AddGrp__@UTLensFlare@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTLensFlare@@G0H@Z
