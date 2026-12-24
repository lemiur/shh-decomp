#include "RenderAPI.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "StdDynArray.hpp"
#include "SHV_TFlashlight.h"
#include "../../SrcCore/GCore/GObjects/ILightEffectsManager.h"
#include "TXMLPropertyFormatter.h"
#include "../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "Geometry/rndModel.h"
#include "../../Slayer/Engine/eGraphics/Components/rndWeatherParticleFog.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "StdTimer.h"
#include "GO.h"
#include "ICharacter.h"
#include "ICameraAnim.h"
#include "ICameraControl.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "CameraDebugModes.h"
#undef GetObject
// include: c:\slayer\pc\slayer\engine\egraphics\scene








const char* LIGHT_ATTENUATION_TYPE_STRINGS[4] = { "None", "Linear", "Exponential", 0 };
// Defaults for the beam: a white 90 degree spot light that reaches 1440 units and casts shadows.
TFlashlightProperties::TFlashlightProperties() // FUNCTION: SHH 0x10e4b760
	: m_nType(1), m_nAttenuation(1), m_fAttenuationPower(1.0f), m_bIsShadowCaster(true), m_rgbColor(1.0f, 1.0f, 1.0f),
	m_fFOV(90.0f), m_fNearDistance(1.0f), m_fFarDistance(1440.0f), m_fProjectionDepthBias(1.0f), m_bUseCustomTexture(false),
	m_strCustomTexture(), m_hndTexture(), m_bRandomFlicker(false), m_fFlickerColorRange(0.5f), m_fFlickerDistanceRange(0.5f),
	m_bFlashOnce(false), m_fAspectRatio(1.0f), m_bEnabled(true), m_fZoffset(0.0f)
{
}
// Reads or writes the beam's settings. FlickerDistanceRange uses the color range's value by mistake.
void TFlashlightProperties::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e4b890
{
	f.XML_Attr("Enabled", m_bEnabled);
	f.XML_EnumAttr("Attenuation", m_nAttenuation, LIGHT_ATTENUATION_TYPE_STRINGS);
	f.XML_Attr("AttenuationPower", m_fAttenuationPower);
	f.XML_Attr("ShadowCaster", m_bIsShadowCaster);
	f.XML_Attr("ColorRed", m_rgbColor.r);
	f.XML_Attr("ColorGreen", m_rgbColor.g);
	f.XML_Attr("ColorBlue", m_rgbColor.b);
	f.XML_Attr("FOV", m_fFOV);
	f.XML_Attr("Near", m_fNearDistance);
	f.XML_Attr("Far", m_fFarDistance);
	f.XML_Attr("DepthBias", m_fProjectionDepthBias);
	f.XML_Attr("AspectRatio", m_fAspectRatio);
	f.XML_Attr("RandomFlicker", m_bRandomFlicker);
	f.XML_Attr("FlickerColorRange", m_fFlickerColorRange);
	// Original bug: FlickerDistanceRange serializes m_fFlickerColorRange instead of m_fFlickerDistanceRange.
	f.XML_Attr("FlickerDistanceRange", m_fFlickerColorRange);
	f.XML_Attr("UserCustomTexture", m_bUseCustomTexture);
	f.XML_Attr("CustomTextureName", m_strCustomTexture);
	f.XML_Attr("ZOffset", m_fZoffset);
}
// Defaults for the glow where the beam lands: a white light that reaches 120 units and lights only the player.
TFlashlightOmniProperties::TFlashlightOmniProperties() // FUNCTION: SHH 0x10e4ba10
	: m_color(1.0f, 1.0f, 1.0f), m_fov(120.0f), m_nearClip(3.0f), m_farClip(120.0f), m_aspectRatio(1.0f),
	m_useAttachmentPoint(false), m_bOffsetFromBlocker(true), m_maxDistance(1440.0f), m_minDistance(24.0f),
	m_minBrightness(1.0f), m_maxBrightness(1.0f), m_bEnabled(true), m_bWithinRange(false), m_currentBrightness(0.0f),
	m_currentMatrix(true), m_offset(0.0f, 0.0f, 0.0f), m_bRenderingNow(false), m_bPlayerOnly(true), m_bAlwaysOn(false),
	m_pOmniLight(0)
{
}
// Reads or writes the glow's color, reach, brightness, offset and distance limits.
void TFlashlightOmniProperties::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e4bb80
{
	f.XML_Attr("Enabled", m_bEnabled);
	f.XML_Attr("ColorRed", m_color.r);
	f.XML_Attr("ColorGreen", m_color.g);
	f.XML_Attr("ColorBlue", m_color.b);
	f.XML_Attr("FOVdegrees", m_fov);
	f.XML_Attr("Near", m_nearClip);
	f.XML_Attr("Far", m_farClip);
	f.XML_Attr("AspectRatio", m_aspectRatio);
	f.XML_Attr("OffsetFromAttachment", m_useAttachmentPoint);
	f.XML_Attr("OffsetFromBlocker", m_bOffsetFromBlocker);
	f.XML_Attr("OffsetX", m_offset.x);
	f.XML_Attr("OffsetY", m_offset.y);
	f.XML_Attr("OffsetZ", m_offset.z);
	f.XML_Attr("MaxDistance", m_maxDistance);
	f.XML_Attr("MinDistance", m_minDistance);
	f.XML_Attr("MaxBrightness", m_maxBrightness);
	f.XML_Attr("MinBrightness", m_minBrightness);
	f.XML_Attr("EffectsPlayerOnly", m_bPlayerOnly);
	f.XML_Attr("AlwaysOn", m_bAlwaysOn);
}
// Adds the glow to the player's model or the scene, or takes it off the model, to match its settings.
void TFlashlightOmniProperties::SynchronizeOmniRenderState(bool bStateOn) // FUNCTION: SHH 0x10e4bd20
{
	bool bTurnOnExclusive = false;
	bool bTurnOffExclusive = false;
	bool bAddToRenderList = false;
	if (bStateOn || m_bAlwaysOn)
	{
		if (m_bPlayerOnly)
		{
			if (m_bEnabled && m_bWithinRange && !m_bRenderingNow)
			{
				bTurnOnExclusive = true;
			}
			else if (!m_bEnabled && m_bRenderingNow)
			{
				bTurnOffExclusive = true;
			}
			else if (!m_bWithinRange && m_bRenderingNow)
			{
				bTurnOffExclusive = true;
			}
		}
		else
		{
			if (m_bEnabled && m_bWithinRange)
			{
				if (m_bRenderingNow)
				{
					bTurnOffExclusive = true;
				}
				bAddToRenderList = true;
			}
			else if (m_bRenderingNow)
			{
				bTurnOffExclusive = true;
			}
		}
	}
	else if (m_bRenderingNow)
	{
		bTurnOffExclusive = true;
	}

	TGMMesh* pGameMesh = TGO::GetPlayer()->Mesh();
	if (bTurnOnExclusive)
	{
		if (pGameMesh->m_pModel.IsResourceValid())
		{
			m_pOmniLight->AddToRenderable(pGameMesh->m_pModel.GetPtr());
		}
		m_bRenderingNow = true;
	}
	if (bTurnOffExclusive)
	{
		if (pGameMesh->m_pModel.IsResourceValid())
		{
			m_pOmniLight->RemoveFromRenderable(pGameMesh->m_pModel.GetPtr());
		}
		m_bRenderingNow = false;
	}
	if (bAddToRenderList)
	{
		m_pOmniLight->AddToRenderList(TRndScene::GetDefaultWorldListID());
	}
}
// Stops the glow from lighting the player's model, unless the glow is set to be always on.
void TFlashlightOmniProperties::RemoveFromRenderLists() // FUNCTION: SHH 0x10e4bf60
{
	SynchronizeOmniRenderState(false);
}
// Starts without lights, which Init creates. A smooth move of the beam's target takes 12 frames.
TFlashlight::TFlashlight() // FUNCTION: SHH 0x10e4bf80
	: m_IterpMtx(0.2f), m_partFogHighlightingInterpTime(0.5f), m_partFogHighlighting(true), m_partFogHighlightFactor(1.0f),
	m_pLight(0), m_pSpotLight(0), m_bInterpTarget(false), m_bExcluded(false), m_TargetingBeamRadius(8.0f),
	m_pObjectInLight(0), m_fObjectInLightTime(0.0f), m_vContactPoint(0.0f, 0.0f, 0.0f), m_vContactNormal(0.0f, 0.0f, 0.0f),
	m_bStaticContact(false), m_bLockoutCinematicOverride(false), m_bLockedDownForCinematic(false), m_bDebug_Enabled(false),
	m_interpTime(0.2f)
{
	m_dSourceLightEffects.Clear();
	m_dTargetLightEffects.Clear();
}
// Hands the three lights to the renderer for deletion.
TFlashlight::~TFlashlight() // FUNCTION: SHH 0x10e4c1b0
{
	if (m_pLight)
		m_pLight->MarkForDeletion();
	if (m_omniProp.m_pOmniLight)
		m_omniProp.m_pOmniLight->MarkForDeletion();
	if (m_pSpotLight)
		m_pSpotLight->MarkForDeletion();
}
// Reads or writes the settings of the beam ("Projector") and of the glow where it lands ("Omni").
void TFlashlight::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e4c2d0
{
	f.XML_Element("Projector", m_aProjProps, 0, "id");
	f.XML_Element("Omni", m_omniProp, 0, "id");
}
// Creates the shadow-casting beam, the glow where it lands and a spot light for particles, once only.
bool TFlashlight::Init() // FUNCTION: SHH 0x10e4c330
{
	if (m_pLight)
		return true;

	m_pLight = new TRndProjectorLight((TRndLightType)m_aProjProps.m_nType, (TRndLightAttenuationType)m_aProjProps.m_nAttenuation, m_aProjProps.m_bIsShadowCaster, false, false);
	m_pLight->SetName("TFlashlight");

	m_omniProp.m_pOmniLight = new TRndPixelLight(RND_LIGHT_OMNI);
	m_omniProp.m_pOmniLight->SetAttenuationType(RND_LIGHT_ATTENUATION_LINEAR, 1.0f);
	m_omniProp.m_pOmniLight->SetColor(m_omniProp.m_color);
	m_omniProp.m_pOmniLight->SetRange(m_omniProp.m_farClip);
	m_omniProp.m_pOmniLight->SetInner(0.0f);
	m_omniProp.m_pOmniLight->SetOuter(3.1415927f);
	m_omniProp.m_bEnabled = true;

	m_pSpotLight = new TRndPixelLight(RND_LIGHT_SPOT);
	m_pSpotLight->SetAffectsFlags(RND_LIGHT_FLAG_AFFECTS_PARTICLES);
	m_pSpotLight->SetAttenuationType(RND_LIGHT_ATTENUATION_LINEAR, 1.0f);
	m_pSpotLight->SetColor(m_omniProp.m_color);
	m_pSpotLight->SetRange(m_aProjProps.m_fFarDistance);
	float fOuter = m_aProjProps.m_fFOV * 0.85f;
	m_pSpotLight->SetInner(fOuter * 0.66f * 0.017453292f);
	m_pSpotLight->SetOuter(fOuter * 0.017453292f);
	s_fOverrideRange = (float)(m_aProjProps.m_fFarDistance / 12.0);

	UpdateProjectorProperties();
	return true;
}
// Stops the glow from lighting a model that is about to be destroyed.
void TFlashlight::HandleModelDestruction(TRndModel* pModel) // FUNCTION: SHH 0x10e4c7b0
{
	if (m_omniProp.m_pOmniLight)
		m_omniProp.m_pOmniLight->RemoveFromRenderable(pModel);
}
// Stops the glow from lighting the player's model when the map is unloaded.
void TFlashlight::OnMapUnload() // FUNCTION: SHH 0x10e4c7e0
{
	m_omniProp.SynchronizeOmniRenderState(false);
	m_omniProp.m_bRenderingNow = false;
}
// Applies the beam's settings again when a level starts. Does nothing before Init has made the lights.
void TFlashlight::InitInLevel() // FUNCTION: SHH 0x10e4c810
{
	if (m_pLight)
	{
		UpdateProjectorProperties();
		m_omniProp.m_bRenderingNow = false;
	}
}









































































// Moves the flashlight's lights and gives them to the renderer for this frame. The beam is left out while the
// character who holds it is disabled or hidden. During an investigation the glow and the particle light go off
// and the highlight in the fog fades out.
void TFlashlight::RenderAtEndOfFrame() // FUNCTION: SHH 0x10e4c840
{
	if (!m_pSpotLight)
		return;
	TTimerManager::PushTimer(__FILE__, __LINE__, "TFlashlight");
	const bool isOnNow = m_bOn || m_omniProp.m_bAlwaysOn;
	IInvestigation* pInvestigation = IInvestigation::GetActiveInvestigation();
	bool bInvestigationActive = false;
	if (pInvestigation)
		bInvestigationActive = !pInvestigation->InvitingOrOff();
	if (m_partFogHighlighting && !bInvestigationActive)
	{
		if (m_partFogHighlightFactor < 1.0)
		{
			m_partFogHighlightFactor += TGO::GetElapsedTimeThisFrame() / MathMax(0.0001f, m_partFogHighlightingInterpTime);
			if (m_partFogHighlightFactor > 1.0)
				m_partFogHighlightFactor = 1.0f;
		}
	}
	else if (m_partFogHighlightFactor > 0.0)
	{
		m_partFogHighlightFactor -= TGO::GetElapsedTimeThisFrame() / MathMax(0.0001f, m_partFogHighlightingInterpTime);
		if (m_partFogHighlightFactor < 0.0)
			m_partFogHighlightFactor = 0.0f;
	}
	TRndWeatherParticleFog::PullLightParamsFromFlashlight(m_pSpotLight, isOnNow, m_partFogHighlightFactor);
	if (isOnNow)
	{
		bool bAddlight = false;
		if (m_SourceMtx.IsUsingCharacter())
		{
			if (!m_SourceMtx.GetCharacter()->Disabled() && !m_SourceMtx.GetCharacter()->Ghosted())
				bAddlight = true;
		}
		else if (m_SourceMtx.IsUsingWorldMtx())
		{
			bAddlight = true;
		}
		else if (m_SourceMtx.IsUsingObject())
		{
			bAddlight = true;
			IObject* pCam = TGO::GetCamera();
			if (m_SourceMtx.GetObject() != pCam)
			{
				m_SourceMtx.ConvertToObjectRelative(pCam);
				m_TargetMtx.ConvertToObjectRelative(pCam);
			}
		}
		if (bAddlight)
		{
			if (s_fOverrideRange * 12.0 != m_aProjProps.m_fFarDistance)
			{
				m_aProjProps.m_fFarDistance = (float)(s_fOverrideRange * 12.0);
				m_pSpotLight->SetRange(m_aProjProps.m_fFarDistance);
				m_pLight->SetFarClip(m_aProjProps.m_fFarDistance);
			}
			UpdateAllLightPositions();
			TickOmniFlicker();
			if (m_aProjProps.m_bEnabled && m_bOn)
				m_pLight->TRndLight::AddToRenderList(TRndScene::GetDefaultWorldListID());
			float rgb = m_omniProp.m_color.r + m_omniProp.m_color.g + m_omniProp.m_color.b;
			if (rgb != 0.0 && !bInvestigationActive)
			{
				m_omniProp.SynchronizeOmniRenderState(true);
				if (m_bOn)
					m_pSpotLight->AddToRenderList(TRndScene::GetDefaultWorldListID());
			}
			else if (bInvestigationActive)
			{
				m_omniProp.SynchronizeOmniRenderState(false);
			}
		}
		else
		{
			m_omniProp.SynchronizeOmniRenderState(false);
		}
		if (m_bDebug_Enabled)
		{
			TRnd3DPrim::Line(m_CurSourceMtx.rl, m_CurTargetMtx.rl, 0.3f, g_colorYellow, false, -1);
			TRnd3DPrim::CoordinateSystem(m_CurSourceMtx, TVector(1.0f, 1.0f, 1.0f), TVector(0.0f, 0.0f, 0.0f), 0.5f, false, g_colorRed, g_colorGreen, g_colorBlue, -1);
			if (m_bInterpTarget)
			{
				float time;
				TVector to;
				TVector from;
				TMatrix4 mat;
				m_IterpMtx.GetDebugInfo(mat, from, to, time);
				TMatrix4 convmat(true);
				convmat.rl = from;
				m_IterpConversionMtx.StoreAsObjectRelative(convmat, TGO::GetCamera());
				from = m_IterpConversionMtx.Mtx_GetWorld().rl;
				convmat.rl = to;
				m_IterpConversionMtx.StoreAsObjectRelative(convmat, TGO::GetCamera());
				to = m_IterpConversionMtx.Mtx_GetWorld().rl;
				convmat.rl = mat.rl;
				m_IterpConversionMtx.StoreAsObjectRelative(convmat, TGO::GetCamera());
				mat.rl = m_IterpConversionMtx.Mtx_GetWorld().rl;
				TRnd3DPrim::Sphere(from, 2.0f, g_colorRed, 6, 6, false, false, -1);
				TRnd3DPrim::Sphere(to, 2.0f, g_colorBlue, 6, 6, false, false, -1);
				TRnd3DPrim::Sphere(mat, 2.0f, g_colorGreen, 6, 6, false, false, -1);
				TRnd3DPrim::Line(from, mat.rl, 0.5f, g_colorYellow, false, -1);
				TRnd3DPrim::Line(mat.rl, to, 0.5f, g_colorYellow, false, -1);
			}
			else
			{
				TRnd3DPrim::Sphere(m_CurTargetMtx, 3.0f, g_colorBlue, 6, 6, false, false, -1);
			}
			if (m_omniProp.m_bEnabled && m_omniProp.m_bWithinRange)
			{
				TRnd3DPrim::CoordinateSystem(m_omniProp.m_currentMatrix, TVector(1.0f, 1.0f, 1.0f), TVector(0.1f, 0.1f, 0.1f), 1.0f, false, g_colorBlue, g_colorBlue, g_colorBlue, -1);
			}
		}
	}
	else
	{
		m_omniProp.SynchronizeOmniRenderState(false);
	}
	UpdateLightEffectsStates();





















	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Returns the settings of the glow. After a change, call UpdateOmniProperties.
TFlashlightOmniProperties* TFlashlight::GetOmniProperties() // FUNCTION: SHH 0x10e4d3a0
{
	return &m_omniProp;
}
// Applies changed settings to the glow, and its color and the beam's reach to the particle light.
void TFlashlight::UpdateOmniProperties() // FUNCTION: SHH 0x10e4d3c0
{
	TRGB color = m_omniProp.m_color * m_omniProp.m_currentBrightness;
	m_omniProp.m_pOmniLight->SetColor(color);
	m_omniProp.m_pOmniLight->SetNearClip(m_omniProp.m_nearClip);
	m_omniProp.m_pOmniLight->SetRange(m_omniProp.m_farClip);
	m_omniProp.m_pOmniLight->SetAspectRatio(m_omniProp.m_aspectRatio);
	m_omniProp.m_currentBrightness = m_omniProp.m_maxBrightness;
	m_pSpotLight->SetColor(color);
	s_fOverrideRange = (float)(m_aProjProps.m_fFarDistance / 12.0);
	m_pSpotLight->SetRange(m_aProjProps.m_fFarDistance);
}
// Forgets all light effects at the flashlight itself, such as its flare. Does not turn them off.
void TFlashlight::ClearSourceLightEffect() // FUNCTION: SHH 0x10e4d5a0
{
	m_dSourceLightEffects.Clear();
}
// Adds a light effect that sits at the flashlight and goes on and off with it.
void TFlashlight::AddSourceLightEffect(TLightEffectInfo* pLEInfo) // FUNCTION: SHH 0x10e4d5c0
{
	m_dSourceLightEffects.Add(pLEInfo);
	pLEInfo->Enable(m_bOn);
}
// Adds a light effect for the end of the beam. It is switched once here; nothing updates it later.
void TFlashlight::AddTargetLightEffect(TLightEffectInfo* pLEInfo) // FUNCTION: SHH 0x10e4d5f0
{
	m_dTargetLightEffects.Add(pLEInfo);
	pLEInfo->Enable(m_bOn);
}
// Returns the settings of the beam. After a change, call UpdateProjectorProperties.
TFlashlightProperties* TFlashlight::GetProperties() // FUNCTION: SHH 0x10e4d620
{
	return &m_aProjProps;
}
// Applies changed settings to the beam, and loads its custom texture if it has one.
void TFlashlight::UpdateProjectorProperties() // FUNCTION: SHH 0x10e4d640
{
	if (!m_pLight)
		return;

	s_fOverrideRange = (float)(m_aProjProps.m_fFarDistance / 12.0);
	m_pLight->SetLightType((TRndLightType)m_aProjProps.m_nType);
	m_pLight->SetShadowmapContainsStatic(m_aProjProps.m_bIsShadowCaster);
	m_pLight->SetShadowmapContainsDynamic(m_aProjProps.m_bIsShadowCaster);
	m_pLight->SetAttenuationType((TRndLightAttenuationType)m_aProjProps.m_nAttenuation, m_aProjProps.m_fAttenuationPower);
	m_pLight->SetColor(m_aProjProps.m_rgbColor);
	m_pLight->SetFOV(m_aProjProps.m_fFOV * 0.017453292f);
	if (m_aProjProps.m_fZoffset < 0.0)
		m_pLight->SetNearClip(m_aProjProps.m_fNearDistance - m_aProjProps.m_fZoffset);
	else
		m_pLight->SetNearClip(m_aProjProps.m_fNearDistance);
	m_pLight->SetFarClip(m_aProjProps.m_fFarDistance);
	m_pLight->SetAspectRatio(m_aProjProps.m_fAspectRatio);

	if (m_aProjProps.m_bUseCustomTexture && !m_aProjProps.m_hndTexture.IsPtrValid() && m_aProjProps.m_strCustomTexture.Length() > 0)
	{
		m_aProjProps.m_hndTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_aProjProps.m_strCustomTexture, true);
		if (m_aProjProps.m_hndTexture.IsPtrValid())
			m_pLight->SetTexture(m_aProjProps.m_hndTexture);
		else
			Warning((TWarningCategory)6, TString("Failed to load projector light texture: %s", *m_aProjProps.m_strCustomTexture));
	}
}
// Lets the beam start at a character's joint, found by name, plus an offset. No joint: his origin.
void TFlashlight::SetSourceTrackCharacterJoint(ICharacter* pChar, TString& jointname, TVector& jointoffset) // FUNCTION: SHH 0x10e4d9f0
{
	if (pChar)
	{
		int nJointID = TAnimationAPI::Skel_GetBoneIndex(pChar->m_pMesh->GetSkelInst(), TIDStringLiteral(*jointname));
		SetSourceTrackCharacterJoint(pChar, nJointID, jointoffset);
	}
}
// Lets the beam start at a character's joint, or at his origin for -1. The beam does not light him.
void TFlashlight::SetSourceTrackCharacterJoint(ICharacter* pChar, int nJointID, TVector& jointoffset) // FUNCTION: SHH 0x10e4daa0
{
	if (pChar)
	{
		TMatrix4 mat(true);
		mat.rl.x = jointoffset.x;
		mat.rl.y = jointoffset.y;
		mat.rl.z = jointoffset.z;

		SetLightExclusion(pChar);
		if (nJointID != -1)
			m_SourceMtx.StoreAsCharacterJointRelative(mat, pChar, nJointID);
		else
			m_SourceMtx.StoreAsCharacterRelative(mat, pChar);
	}
}
// Lets the beam start at a fixed point in the world.
void TFlashlight::SetSourceTrackWorldPos(TVector& wldpos) // FUNCTION: SHH 0x10e4db40
{
	TMatrix4 wldmtx(true);

	wldmtx.rl.x = wldpos.x;
	wldmtx.rl.y = wldpos.y;
	wldmtx.rl.z = wldpos.z;
	m_SourceMtx.StoreAsWorldRelative(wldmtx);
}
// Lets the beam start at a fixed position and rotation in the world.
void TFlashlight::SetSourceTrackWorldMtx(TMatrix4& wldmtx) // FUNCTION: SHH 0x10e4dba0
{
	m_SourceMtx.StoreAsWorldRelative(wldmtx);
}
// Lets the beam start at an object, plus an offset in the object's axes.
void TFlashlight::SetSourceTrackObject(IObject* pObj, const TVector& originoffset) // FUNCTION: SHH 0x10e4dbc0
{
	if (pObj)
	{
		TMatrix4 mtx(true);

		mtx.rl.x = originoffset.x;
		mtx.rl.y = originoffset.y;
		mtx.rl.z = originoffset.z;
		m_SourceMtx.StoreAsObjectRelative(mtx, pObj);
	}
}
// Aims the beam at a character's joint, found by name, plus an offset. No joint: his origin.
void TFlashlight::SetTargetTrackCharacterJoint(ICharacter* pChar, TString& jointname, TVector& jointoffset) // FUNCTION: SHH 0x10e4dc30
{
	if (pChar)
	{
		int nJointID = TAnimationAPI::Skel_GetBoneIndex(pChar->m_pMesh->GetSkelInst(), TIDStringLiteral(*jointname));
		SetTargetTrackCharacterJoint(pChar, nJointID, jointoffset);
	}
}
// Aims the beam at a character's joint, or at his origin for -1. Moves there smoothly if that mode is on.
void TFlashlight::SetTargetTrackCharacterJoint(ICharacter* pChar, int nJointID, TVector& jointoffset) // FUNCTION: SHH 0x10e4dce0
{
	if (pChar)
	{
		TMatrix4 mat(true);
		mat.rl.x = jointoffset.x;
		mat.rl.y = jointoffset.y;
		mat.rl.z = jointoffset.z;

		if (nJointID != -1)
		{
			if (m_bInterpTarget)
			{
				m_TargetMtx.ConvertToCharacterJointRelative(pChar, nJointID);
				m_IterpConversionMtx.StoreAsCharacterJointRelative(mat, pChar, nJointID);
				m_IterpMtx.Reset(m_TargetMtx.GetCurrentRelMtx());
				m_IterpMtx.SetTarget(m_IterpConversionMtx.GetCurrentRelMtx());
			}
			else
				m_TargetMtx.StoreAsCharacterJointRelative(mat, pChar, nJointID);
		}
		else
		{
			if (m_bInterpTarget)
			{
				m_TargetMtx.ConvertToCharacterRelative(pChar);
				m_IterpConversionMtx.StoreAsCharacterRelative(mat, pChar);
				m_IterpMtx.Reset(m_TargetMtx.GetCurrentRelMtx());
				m_IterpMtx.SetTarget(m_IterpConversionMtx.GetCurrentRelMtx());
			}
			else
				m_TargetMtx.StoreAsCharacterRelative(mat, pChar);
		}
	}
}
// Aims the beam at a fixed point in the world. Moves there smoothly if that mode is on.
void TFlashlight::SetTargetTrackWorldPos(TVector& wldpos) // FUNCTION: SHH 0x10e4def0
{
	TMatrix4 mat(true);
	mat.rl.x = wldpos.x;
	mat.rl.y = wldpos.y;
	mat.rl.z = wldpos.z;

	if (m_bInterpTarget)
	{
		m_TargetMtx.ConvertToWorldRelative();
		m_IterpConversionMtx.StoreAsWorldRelative(mat);
		m_IterpMtx.Reset(m_TargetMtx.GetCurrentRelMtx());
		m_IterpMtx.SetTarget(m_IterpConversionMtx.GetCurrentRelMtx());
	}
	else
		m_TargetMtx.StoreAsWorldRelative(mat);
}
// Aims the beam at a fixed matrix in the world. Moves there smoothly if that mode is on.
void TFlashlight::SetTargetTrackWorldMtx(TMatrix4& wldmtx) // FUNCTION: SHH 0x10e4e000
{
	if (m_bInterpTarget)
	{
		m_TargetMtx.ConvertToWorldRelative();
		m_IterpConversionMtx.StoreAsWorldRelative(wldmtx);
		m_IterpMtx.Reset(m_TargetMtx.GetCurrentRelMtx());
		m_IterpMtx.SetTarget(m_IterpConversionMtx.GetCurrentRelMtx());
	}
	else
		m_TargetMtx.StoreAsWorldRelative(wldmtx);
}
// Aims the beam at a point in front of a character that goes up and down with the camera's pitch.
void TFlashlight::SetTargetTrackCharRelativeWithCamPitch(ICharacter* pChar, IObject* pCam, TVector& originoffset) // FUNCTION: SHH 0x10e4e0c0
{
	if (pChar && pCam)
	{
		TMatrix4 mat(true);
		mat.rl.x = originoffset.x;
		mat.rl.y = originoffset.y;
		mat.rl.z = originoffset.z;

		if (m_bInterpTarget)
		{
			m_TargetMtx.ConvertToCharacterRelativeWithCamPitch(pChar, pCam);
			m_IterpConversionMtx.StoreAsCharacterRelativeWithCamPitch(mat, pChar, pCam);
			m_IterpMtx.Reset(m_TargetMtx.GetCurrentRelMtx());
			m_IterpMtx.SetTarget(m_IterpConversionMtx.GetCurrentRelMtx());
		}
		else
			m_TargetMtx.StoreAsCharacterRelativeWithCamPitch(mat, pChar, pCam);
	}
}
// Aims the beam at an object, plus an offset. Moves there smoothly if that mode is on.
void TFlashlight::SetTargetTrackObject(IObject* pObj, const TVector& originoffset) // FUNCTION: SHH 0x10e4e200
{
	if (pObj)
	{
		TMatrix4 mat(true);
		mat.rl.x = originoffset.x;
		mat.rl.y = originoffset.y;
		mat.rl.z = originoffset.z;

		if (m_bInterpTarget)
		{
			m_TargetMtx.ConvertToObjectRelative(pObj);
			m_IterpConversionMtx.StoreAsObjectRelative(mat, pObj);
			m_IterpMtx.Reset(m_TargetMtx.GetCurrentRelMtx());
			m_IterpMtx.SetTarget(m_IterpConversionMtx.GetCurrentRelMtx());
		}
		else
			m_TargetMtx.StoreAsObjectRelative(mat, pObj);
	}
}
// Keeps the beam from lighting the character who holds it, and lets it light the last holder again.
void TFlashlight::SetLightExclusion(ICharacter* pNewChar) // FUNCTION: SHH 0x10e4e330
{
	bool m_bRemoveOldExclusion = false; // Original quirk: this flag remains unused.
	ICharacter* pCurChar = m_SourceMtx.GetCharacter();
	if (pCurChar != pNewChar)
	{
		m_bExcluded = false;
		if (pCurChar)
			RemoveLightExclusionsFromCharacter(pCurChar);
	}

	if (!m_bExcluded)
	{
		ExcludeLightsFromCharacter(pNewChar);
		m_bExcluded = true;
	}
}
// Keeps the beam and the particle light from lighting this character.
void TFlashlight::ExcludeLightsFromCharacter(ICharacter* pChar) // FUNCTION: SHH 0x10e4e3a0
{
	pChar->AddLightExclusion(m_pLight);
	pChar->AddLightExclusion(m_pSpotLight);
}
// Lets the beam and the particle light light this character again.
void TFlashlight::RemoveLightExclusionsFromCharacter(ICharacter* pChar) // FUNCTION: SHH 0x10e4e3f0
{
	pChar->RemoveLightExclusion(m_pLight);
	pChar->RemoveLightExclusion(m_pSpotLight);
}
// Finds what the beam hits. With no hit, or the same object as before, the old contact point is kept.
void TFlashlight::GetTarget(TVector& vFrom, TVector& vTo) // FUNCTION: SHH 0x10e4e440
{
	TCollision Collision;
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	TArray<IObject*> dIgnore;
	dIgnore.Add(pPlayer);
	dIgnore.Add((IObject*)pPlayer->pCapsules);
	IObject* pCollidesWith = 0;
	m_bStaticContact = false;
	if (TGO::TestCollision_LineTrace(Collision, vFrom, vTo, m_TargetingBeamRadius, 0x114, &pCollidesWith, &dIgnore))
	{
		if (pCollidesWith)
		{
			if (m_pObjectInLight == pCollidesWith)
			{
				m_fObjectInLightTime += TGO::Time_GetModifiedElapsed();
			}
			else
			{
				// Original computes vDir and leaves it unused (Slayer_d.pdb).
				TVector vDir = (vTo - vFrom).Normal();
				m_fObjectInLightTime = 0.0f;
				m_pObjectInLight = pCollidesWith;
				m_vContactPoint = Collision.contactPoint;
				m_vContactNormal = Collision.normal;
			}
		}
		else
		{
			m_pObjectInLight = 0;
			m_bStaticContact = true;
			m_vContactPoint = Collision.contactPoint;
			m_vContactNormal = Collision.normal;
		}
	}
}
// Moves all lights to the beam's new position. In cutscenes, the beam follows the joint that holds the light.
void TFlashlight::UpdateAllLightPositions() // FUNCTION: SHH 0x10e4e720
{
	if (TGO::IsGameFrozen() && !TGO::IsFrozenTimeStepped())
		return;

	if (TGO::Cine_IsCutsceneRunning() || ((IAnimCamManager*)IAnimCamManager::GetSingleton())->IsPlaying() || TGO::Interface_MasterCamera()->GetPrimaryCamera()->GetPriority() == 2)
	{
		if (!m_bLockedDownForCinematic || (m_bLockedDownForCinematic && m_TargetMtx.GetMode() != CHAR_JOINT_REL_MTX))
		{
			TMatrix4 oldMtx = m_TargetMtx.Mtx_GetWorld();
			float dist = 480.0f;
			TVector vOff(-108.0f, -1680.0f, 204.0f);
			float scale = (float)(dist / 1680.0);
			TVector vScaled = vOff * scale;
			SetInterpTargetMode(true);
			SetTargetTrackCharacterJoint(m_SourceMtx.GetCharacter(), m_SourceMtx.GetJoint(), vScaled);
			SnapInterpToTarget();
			m_bLockedDownForCinematic = true;
		}
	}
	else
	{
		m_bLockoutCinematicOverride = false;
		if (m_bLockedDownForCinematic)
		{
			TMatrix4 oldMtx = m_TargetMtx.Mtx_GetWorld();
			TVector vZero(0.0f, 0.0f, 0.0f);
			SetInterpTargetMode(true);
			float dist = 480.0f;
			TVector vOff(204.0f, 108.0f, 1680.0f);
			float scale = (float)(dist / 1680.0);
			TVector vScaled = vOff * scale;
			SetInterpTargetMode(true);
			SetTargetTrackCharRelativeWithCamPitch(m_SourceMtx.GetCharacter(), TGO::GetCamera(), vScaled);
			SnapInterpToTarget();
			m_bLockedDownForCinematic = false;
		}
	}

	if (!m_bInterpTarget)
	{
		m_CurSourceMtx = m_SourceMtx.Mtx_GetWorld();
		m_CurTargetMtx = m_TargetMtx.Mtx_GetWorld();
	}
	else
	{
		TMatrix4 mat = m_IterpMtx.Elapse(0.016667f);
		m_TargetMtx.SetCurrentRelMtx(mat);
		m_CurSourceMtx = m_SourceMtx.Mtx_GetWorld();
		m_CurTargetMtx = m_TargetMtx.Mtx_GetWorld();
		if (!m_IterpMtx.IsActive())
			m_bInterpTarget = false;
	}

	m_CurDirection = (m_CurTargetMtx.rl - m_CurSourceMtx.rl).Normal();
	SetProjectorPosition();
	SetOmniPosition();
	SetPerPixelSpotPosition();
	SetLightEffectsPositions();
}
// Ends a smooth move of the beam's target at once, at its goal.
void TFlashlight::SnapInterpToTarget() // FUNCTION: SHH 0x10e4ec60
{
	m_IterpMtx.ElapseToTarget();
}
// Points the beam from the flashlight to its target, moved along the beam by the Z offset setting.
void TFlashlight::SetProjectorPosition() // FUNCTION: SHH 0x10e4ec80
{
	TVector vDir = m_CurTargetMtx.rl - m_CurSourceMtx.rl;
	vDir.Normalize();
	vDir *= m_aProjProps.m_fZoffset;
	TVector vPos = m_CurSourceMtx.rl + vDir;
	m_pLight->SetLookAtMatrix(vPos, m_CurTargetMtx.rl);
	m_pLight->SetFarClip(m_aProjProps.m_fFarDistance);
}
// Returns the unit vector from the flashlight to the beam's target.
TVector TFlashlight::GetLightDirection() // FUNCTION: SHH 0x10e4ed40
{
	return (m_CurTargetMtx.rl - m_CurSourceMtx.rl).Normal();
}
// Puts the glow where the beam lands, if that is near enough, or at a fixed offset from the flashlight.
void TFlashlight::SetOmniPosition() // FUNCTION: SHH 0x10e4ed80
{
	TVector vFrom(m_CurSourceMtx.rl);
	TMatrix4 mat;
	Matrix4LookAt(mat, vFrom, m_CurTargetMtx.rl, g_vY);
	if (m_omniProp.m_bOffsetFromBlocker)
	{
		GetTarget(m_CurSourceMtx.rl, m_CurTargetMtx.rl);
		m_omniProp.m_bWithinRange = false;
		if (m_pObjectInLight || m_bStaticContact)
		{
			TVector vDist = m_vContactPoint - m_CurSourceMtx.rl;
			float fDist = vDist.Length();
			m_omniProp.m_currentBrightness = m_omniProp.m_maxBrightness;
			if (fDist <= m_omniProp.m_maxDistance)
			{
				m_omniProp.m_bWithinRange = true;
				m_omniProp.m_currentMatrix = mat;
				m_omniProp.m_currentMatrix.rx *= -1.0f;
				m_omniProp.m_currentMatrix.rz *= -1.0f;
				m_omniProp.m_currentMatrix.rl = m_vContactPoint + mat.rx * m_omniProp.m_offset.x + mat.ry * m_omniProp.m_offset.y + mat.rz * m_omniProp.m_offset.z;
				m_omniProp.m_pOmniLight->SetMatrix(m_omniProp.m_currentMatrix);
			}
		}
	}
	else if (m_omniProp.m_useAttachmentPoint)
	{
		m_omniProp.m_currentBrightness = m_omniProp.m_maxBrightness;
		m_omniProp.m_currentMatrix = mat;
		m_omniProp.m_currentMatrix.rl = mat.rl + mat.rx * m_omniProp.m_offset.x + mat.ry * m_omniProp.m_offset.y + mat.rz * m_omniProp.m_offset.z;
		m_omniProp.m_pOmniLight->SetMatrix(m_omniProp.m_currentMatrix);
		m_omniProp.m_bWithinRange = true;
	}
}
// Moves the spot light that lights particles to the start of the beam.
void TFlashlight::SetPerPixelSpotPosition() // FUNCTION: SHH 0x10e4f190
{
	m_pSpotLight->SetPosition(m_CurSourceMtx.rl);
	m_pSpotLight->SetDirection(m_CurDirection);
}
// Moves the light effects at the flashlight along with it and turns them to the beam's target.
void TFlashlight::SetLightEffectsPositions() // FUNCTION: SHH 0x10e4f1d0
{
	TLightEffectInfo** ppIter = m_dSourceLightEffects.Begin();
	TMatrix4 srcMtx = m_SourceMtx.Mtx_GetWorld();
	TMatrix4 tgtMtx = m_TargetMtx.Mtx_GetWorld();
	while (ppIter != m_dSourceLightEffects.End())
	{
		TMatrix4 lookAt;
		Matrix4LookAt(lookAt, srcMtx.rl, tgtMtx.rl, g_vY);
		(*ppIter)->SetInstanceWorld(lookAt);
		++ppIter;
	}
}
// Switches the light effects at the flashlight on or off with it. Any active investigation keeps them off.
void TFlashlight::UpdateLightEffectsStates() // FUNCTION: SHH 0x10e4f2a0
{
	TLightEffectInfo** ppLightEffect = m_dSourceLightEffects.Begin();
	IInvestigation* pInvestigation = IInvestigation::GetActiveInvestigation();
	while (ppLightEffect != m_dSourceLightEffects.End())
	{
		if (pInvestigation)
			(*ppLightEffect)->Enable(false);
		else
			(*ppLightEffect)->Enable(m_bOn);
		++ppLightEffect;
	}
}
// Sets the color of the glow. With random flicker on, dims it by up to 20 percent, new each frame.
void TFlashlight::TickOmniFlicker() // FUNCTION: SHH 0x10e4f320
{
	TRGB color = m_omniProp.m_color * m_omniProp.m_currentBrightness;
	if (m_aProjProps.m_bRandomFlicker)
	{
		m_omniProp.m_pOmniLight->SetColor(color * (float)(TGO::Rand(1.0f) * (1.0f - 0.8f) + 0.8f));
	}
	else
	{
		m_omniProp.m_pOmniLight->SetColor(color);
	}
	m_pSpotLight->SetColor(color);
}
// Turns smooth moves of the beam's target on or off. A move takes 12 frames, 0.2 seconds at 60 a second.
void TFlashlight::SetInterpTargetMode(bool val) // FUNCTION: SHH 0x10e4f4e0
{
	m_bInterpTarget = val;
	m_IterpMtx.SetInterpTime(m_interpTime);
	m_interpTime = 0.2f;
}













// Compiler-generated in this object:
// FUNCTION: SHH 0x10e50650 ??1TFlashlightProperties@@QAE@XZ
// FUNCTION: SHH 0x10e51310 ??_E?$TArray@PAUTLightEffectInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e50c40 ??0?$TArray@PAUTLightEffectInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10e50cc0 ??1?$TArray@PAUTLightEffectInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10e50db0 ?Clear@?$TArray@PAUTLightEffectInfo@@@@QAEXXZ
// FUNCTION: SHH 0x10e50e30 ?OnHeapSwitch@?$TArray@PAUTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10e50e70 ?OnHeapReset@?$TArray@PAUTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10e50f30 ?Add@?$TArray@PAUTLightEffectInfo@@@@QAEHABQAUTLightEffectInfo@@@Z

// FUNCTION: SHH 0x10e51350 ?Expand@?$TArray@PAUTLightEffectInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10e513f0 ?MoveToNewBuffer@?$TArray@PAUTLightEffectInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10e519e0 ?SetAllocLength@?$TArray@PAUTLightEffectInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10e51b90 ?Allocate@?$TArray@PAUTLightEffectInfo@@@@CAPAPAUTLightEffectInfo@@H@Z
// FUNCTION: SHH 0x10e51be0 ?Erase@?$TArray@PAUTLightEffectInfo@@@@QAEXPAPAUTLightEffectInfo@@0@Z












// FUNCTION: SHH 0x10e51090 ??$XML_Element@UTFlashlightProperties@@@TXMLPropertyFormatter@@QAEXPBDAAUTFlashlightProperties@@00@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x10e511d0 ??$XML_Element@UTFlashlightOmniProperties@@@TXMLPropertyFormatter@@QAEXPBDAAUTFlashlightOmniProperties@@00@Z

// FUNCTION: SHH 0x10e514a0 ??$XML_Element@UTFlashlightProperties@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTFlashlightProperties@@11@Z

// FUNCTION: SHH 0x10e51740 ??$XML_Element@UTFlashlightOmniProperties@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTFlashlightOmniProperties@@11@Z


// GLOBAL: SHH 0x11deebd4
float TFlashlight::s_fOverrideRange = 0.0f;
// GLOBAL: SHH 0x11deebd8
bool TFlashlight::m_bOn = false;
