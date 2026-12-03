#include "StdDynArray.hpp"
#include "SHV_TFlashlight.h"
#include "../../SrcCore/GCore/GObjects/ILightEffectsManager.h"
#include "../../Slayer/Standard/TXMLPropertyFormatter.h"

TFlashlightProperties::TFlashlightProperties() // FUNCTION: SHH 0x10e4b760
	: m_nType(1), m_nAttenuation(1), m_fAttenuationPower(1.0f), m_bIsShadowCaster(true), m_rgbColor(1.0f, 1.0f, 1.0f),
	m_fFOV(90.0f), m_fNearDistance(1.0f), m_fFarDistance(1440.0f), m_fProjectionDepthBias(1.0f), m_bUseCustomTexture(false),
	m_strCustomTexture(), m_hndTexture(), m_bRandomFlicker(false), m_fFlickerColorRange(0.5f), m_fFlickerDistanceRange(0.5f),
	m_bFlashOnce(false), m_fAspectRatio(1.0f), m_bEnabled(true), m_fZoffset(0.0f)
{
}

const char* LIGHT_ATTENUATION_TYPE_STRINGS[4] = { "None", "Linear", "Exponential", 0 };

void TFlashlightProperties::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e4b890 // the PC frame keeps unused 0x34-byte locals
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
	f.XML_Attr("FlickerDistanceRange", m_fFlickerDistanceRange);
	f.XML_Attr("UserCustomTexture", m_bUseCustomTexture);
	f.XML_Attr("CustomTextureName", m_strCustomTexture);
	f.XML_Attr("ZOffset", m_fZoffset);
}

TFlashlightOmniProperties::TFlashlightOmniProperties() // FUNCTION: SHH 0x10e4ba10
	: m_color(1.0f, 1.0f, 1.0f), m_fov(120.0f), m_nearClip(3.0f), m_farClip(120.0f), m_aspectRatio(1.0f),
	m_useAttachmentPoint(false), m_bOffsetFromBlocker(true), m_maxDistance(1440.0f), m_minDistance(24.0f),
	m_minBrightness(1.0f), m_maxBrightness(1.0f), m_bEnabled(true), m_bWithinRange(false), m_currentBrightness(0.0f),
	m_currentMatrix(true), m_offset(0.0f, 0.0f, 0.0f), m_bRenderingNow(false), m_bPlayerOnly(true), m_bAlwaysOn(false),
	m_pOmniLight(0)
{
}

void TFlashlightOmniProperties::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e4bb80 // the PC frame keeps unused locals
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

void TFlashlightOmniProperties::SynchronizeOmniRenderState(bool bStateOn) // STUB: SHH 0x10e4bd20
{
}

void TFlashlightOmniProperties::RemoveFromRenderLists() // FUNCTION: SHH 0x10e4bf60
{
	SynchronizeOmniRenderState(false);
}

TFlashlight::TFlashlight() // STUB: SHH 0x10e4bf80 // the EH unwind funclet differs
	: m_IterpMtx(0.2f), m_partFogHighlightingInterpTime(0.5f), m_partFogHighlighting(true), m_partFogHighlightFactor(1.0f),
	m_pLight(0), m_pSpotLight(0), m_bInterpTarget(false), m_bExcluded(false), m_TargetingBeamRadius(8.0f),
	m_pObjectInLight(0), m_fObjectInLightTime(0.0f), m_vContactPoint(0.0f, 0.0f, 0.0f), m_vContactNormal(0.0f, 0.0f, 0.0f),
	m_bStaticContact(false), m_bLockoutCinematicOverride(false), m_bLockedDownForCinematic(false), m_bDebug_Enabled(false),
	m_interpTime(0.2f)
{
	m_dSourceLightEffects.Clear();
	m_dTargetLightEffects.Clear();
}

TFlashlight::~TFlashlight() // STUB: SHH 0x10e4c1b0
{
}

void TFlashlight::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10e4c2d0 // the PC frame keeps unused 0x80-byte locals
{
	f.XML_Element("Projector", m_aProjProps, 0, "id");
	f.XML_Element("Omni", m_omniProp, 0, "id");
}

bool TFlashlight::Init() // STUB: SHH 0x10e4c330
{
	return false; // STUB: the 1138-byte body calls the renderer light constructors, which are not in src yet.
}

void TFlashlight::InitInLevel() // FUNCTION: SHH 0x10e4c810
{
	if (m_pLight)
	{
		UpdateProjectorProperties();
		m_omniProp.m_bRenderingNow = false;
	}
}

void TFlashlight::RenderAtEndOfFrame() // STUB: SHH 0x10e4c840
{
}

TFlashlightOmniProperties* TFlashlight::GetOmniProperties() // FUNCTION: SHH 0x10e4d3a0
{
	return &m_omniProp;
}

void TFlashlight::UpdateOmniProperties() // STUB: SHH 0x10e4d3c0
{
}

void TFlashlight::AddSourceLightEffect(TLightEffectInfo* pLEInfo) // FUNCTION: SHH 0x10e4d5c0
{
	m_dSourceLightEffects.Add(pLEInfo);
	pLEInfo->Enable(m_bOn);
}

void TFlashlight::AddTargetLightEffect(TLightEffectInfo* pLEInfo) // FUNCTION: SHH 0x10e4d5f0
{
	m_dTargetLightEffects.Add(pLEInfo);
	pLEInfo->Enable(m_bOn);
}

TFlashlightProperties* TFlashlight::GetProperties() // FUNCTION: SHH 0x10e4d620
{
	return &m_aProjProps;
}

void TFlashlight::UpdateProjectorProperties() // STUB: SHH 0x10e4d640
{
}

void TFlashlight::SetSourceTrackCharacterJoint(ICharacter* pChar, TString& jointname, TVector& jointoffset) // STUB: SHH 0x10e4d9f0
{
}

void TFlashlight::SetSourceTrackCharacterJoint(ICharacter* pChar, int nJointID, TVector& jointoffset) // STUB: SHH 0x10e4daa0
{
}

void TFlashlight::SetSourceTrackWorldPos(TVector& wldpos) // FUNCTION: SHH 0x10e4db40
{
	TMatrix4 wldmtx(true);

	wldmtx.rl.x = wldpos.x;
	wldmtx.rl.y = wldpos.y;
	wldmtx.rl.z = wldpos.z;
	m_SourceMtx.StoreAsWorldRelative(wldmtx);
}

void TFlashlight::SetSourceTrackWorldMtx(TMatrix4& wldmtx) // FUNCTION: SHH 0x10e4dba0
{
	m_SourceMtx.StoreAsWorldRelative(wldmtx);
}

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

void TFlashlight::SetTargetTrackCharacterJoint(ICharacter* pChar, TString& jointname, TVector& jointoffset) // STUB: SHH 0x10e4dc30
{
}

void TFlashlight::SetTargetTrackCharacterJoint(ICharacter* pChar, int nJointID, TVector& jointoffset) // STUB: SHH 0x10e4dce0
{
}

void TFlashlight::SetTargetTrackWorldPos(TVector& wldpos) // STUB: SHH 0x10e4def0
{
}

void TFlashlight::SetTargetTrackWorldMtx(TMatrix4& wldmtx) // STUB: SHH 0x10e4e000
{
}

void TFlashlight::SetTargetTrackCharRelativeWithCamPitch(ICharacter* pChar, IObject* pCam, TVector& originoffset) // STUB: SHH 0x10e4e0c0
{
}

void TFlashlight::SetTargetTrackObject(IObject* pObj, const TVector& originoffset) // STUB: SHH 0x10e4e200
{
}

void TFlashlight::SetLightExclusion(ICharacter* pNewChar) // STUB: SHH 0x10e4e330
{
}

void TFlashlight::ExcludeLightsFromCharacter(ICharacter* pChar) // STUB: SHH 0x10e4e3a0 // needs TRndLight/TRndProjectorLight complete for the base conversion
{
}

void TFlashlight::RemoveLightExclusionsFromCharacter(ICharacter* pChar) // STUB: SHH 0x10e4e3f0 // needs TRndLight/TRndProjectorLight complete for the base conversion
{
}

void TFlashlight::GetTarget(TVector& vFrom, TVector& vTo) // STUB: SHH 0x10e4e440
{
}

void TFlashlight::UpdateAllLightPositions() // STUB: SHH 0x10e4e720
{
}

void TFlashlight::SnapInterpToTarget() // FUNCTION: SHH 0x10e4ec60
{
	m_IterpMtx.ElapseToTarget();
}

void TFlashlight::SetProjectorPosition() // STUB: SHH 0x10e4ec80
{
}

TVector TFlashlight::GetLightDirection() // FUNCTION: SHH 0x10e4ed40
{
	return (m_CurTargetMtx.rl - m_CurSourceMtx.rl).Normal();
}

void TFlashlight::SetOmniPosition() // STUB: SHH 0x10e4ed80
{
}

void TFlashlight::SetPerPixelSpotPosition() // STUB: SHH 0x10e4f190
{
}

void TFlashlight::SetLightEffectsPositions() // STUB: SHH 0x10e4f1d0
{
}

void TFlashlight::UpdateLightEffectsStates() // STUB: SHH 0x10e4f2a0
{
}

void TFlashlight::TickOmniFlicker() // STUB: SHH 0x10e4f320
{
}

void TFlashlight::SetInterpTargetMode(bool val) // STUB: SHH 0x10e4f4e0
{
}

void TFlashlight::HandleModelDestruction(TRndModel* pModel) // STUB: SHH 0x10e4c7b0 // needs TRndPixelLight complete (renderer light classes not in src)
{
}

void TFlashlight::OnMapUnload() // FUNCTION: SHH 0x10e4c7e0
{
	m_omniProp.SynchronizeOmniRenderState(false);
	m_omniProp.m_bRenderingNow = false;
}

void TFlashlight::ClearSourceLightEffect() // FUNCTION: SHH 0x10e4d5a0
{
	m_dSourceLightEffects.Clear();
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
// FUNCTION: SHH 0x10e51310 ??_E?$TArray@PAUTLightEffectInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e51350 ?Expand@?$TArray@PAUTLightEffectInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10e513f0 ?MoveToNewBuffer@?$TArray@PAUTLightEffectInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10e519e0 ?SetAllocLength@?$TArray@PAUTLightEffectInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10e51b90 ?Allocate@?$TArray@PAUTLightEffectInfo@@@@CAPAPAUTLightEffectInfo@@H@Z
// FUNCTION: SHH 0x10e51be0 ?Erase@?$TArray@PAUTLightEffectInfo@@@@QAEXPAPAUTLightEffectInfo@@0@Z

template TArray<TLightEffectInfo*>::TArray();
template TArray<TLightEffectInfo*>::~TArray();
template void TArray<TLightEffectInfo*>::Clear();
template void TArray<TLightEffectInfo*>::OnHeapSwitch();
template void TArray<TLightEffectInfo*>::OnHeapReset();
template int TArray<TLightEffectInfo*>::Add(TLightEffectInfo* const&);
template void TArray<TLightEffectInfo*>::Expand(int);
template void TArray<TLightEffectInfo*>::MoveToNewBuffer();
template void TArray<TLightEffectInfo*>::SetAllocLength(int);
template TLightEffectInfo** TArray<TLightEffectInfo*>::Allocate(int);
template void TArray<TLightEffectInfo*>::Erase(TLightEffectInfo**, TLightEffectInfo**);
