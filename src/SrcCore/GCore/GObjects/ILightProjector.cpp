#include "RenderAPI.h"
#include "ILightProjector.h"
#include "InstanceManager.h"
#include "../IInstancePtr.hpp"
#include "Scene/RndLight.hpp"
#include "StdAssert.h"
#include "StdTimer.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "StdFileName.h"
#include "TProperty.h"
#include "StdMemory.h"
#include "TInstRenderData.h"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "Scene/RndScene.h"
#include "StdDynArray.hpp"
#include "GO.h"
#include "../../GMesh/GMAttachment.h"
// Asks the level editor to draw a light projector with the given settings.
struct TInstRenderDataLightProjector : public TInstRenderData
{
	RTTI_DECLARE(TInstRenderDataLightProjector, TInstRenderData) // FUNCTION: SHH 0x104afc00 // FUNCTION: SHH 0x104afc30 // FUNCTION: SHH 0x104afcb0 // FUNCTION: SHH 0x104afce0

	TLightProjector* m_pProjectorProps;

	TInstRenderDataLightProjector(TLightProjector* pProjectorProps)
		: TInstRenderData(RENDER_DEFAULT), m_pProjectorProps(pProjectorProps)
	{
	}
};
























// Default settings: a shadow-casting spot light with a 90 degree field of view, no attenuation and a range of 1
// to 200, without a custom texture or flicker.
TLightProjector::TLightProjector() // FUNCTION: SHH 0x104ad370
	: m_nType(RND_LIGHT_SPOT), m_nAttenuation(RND_LIGHT_ATTENUATION_NONE),
	  m_bIsShadowCaster(true), m_fFOV(90.0f), m_fNearDistance(1.0f), m_fFarDistance(200.0f),
	  m_fProjectionDepthBias(1.0f), m_bUseCustomTexture(false), m_offset(0.0f, 0.0f, 0.0f),
	  m_pAttachedTo(0), m_attachmentPointName(""), m_pAttachmentPoint(0), m_bRandomFlicker(false),
	  m_fFlickerColorRange(0.5f), m_fFlickerDistanceRange(0.5f), m_bFlashOnce(false), m_fAspectRatio(1.0f)
{
}

INSTANCE_IMPLEMENT(ILightProjector, IEntity) // FUNCTION: SHH 0x104ad510 // FUNCTION: SHH 0x104ad520 // FUNCTION: SHH 0x104ad530 // FUNCTION: SHH 0x104ad540 // FUNCTION: SHH 0x104ad550
// Starts switched off. The light it creates is always an omni light, whatever type is chosen.
ILightProjector::ILightProjector() // FUNCTION: SHH 0x104ad590
{

	m_timerGroup = TIMERCAT_RENDERING;
	m_pLight = new TRndPixelLight(RND_LIGHT_OMNI);
	m_bDisabled = true;
	ASSERT(m_pLight);
}
// Preloads the custom texture if one is in use.
void ILightProjector::PreCache() // FUNCTION: SHH 0x104ad690
{


	if (m_aProjProps.m_bUseCustomTexture && m_aProjProps.m_strCustomTexture.Length() > 0)
	{

		IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>(m_aProjProps.m_strCustomTexture), RESOURCETYPE_TEXTURE, 0);
	}
}
bool ILightProjector::Init() // FUNCTION: SHH 0x104ad720
{
	Mem_PushCategory("LightProjector", MEMORYGROUP_ENVIRONMENT_ART);
	UpdateLightFromProps();
	bool bResult = IObject::Init();

	if (m_aProjProps.m_pAttachedTo.GetPtr() || !m_aProjProps.m_attachmentPointName.IsEmpty())
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}

	Mem_PopCategory("LightProjector");
	return bResult;
}
// Marks the light for deletion.
ILightProjector::~ILightProjector() // FUNCTION: SHH 0x104ad7d0
{
	if (m_pLight)
	{
		m_pLight->MarkForDeletion();
		m_pLight = 0;
	}
}
// Applies the settings to the light, which also loads the custom texture.
void ILightProjector::Texture_Precache() // FUNCTION: SHH 0x104ad880
{
	UpdateLightFromProps();
}
// Copies colour, FOV, range and aspect to the light and aims it. Type, shadow, bias and texture have no effect.
void ILightProjector::UpdateLightFromProps() // FUNCTION: SHH 0x104ad8a0
{
	m_pLight->SetAttenuationType((TRndLightAttenuationType)m_aProjProps.m_nAttenuation, 1.0f);
	m_pLight->SetColor(m_aProjProps.m_rgbColor);
	m_pLight->SetFOV((float)(m_aProjProps.m_fFOV * (double)(3.14159265358979323846f / 180.0f)));
	m_pLight->SetNearClip(m_aProjProps.m_fNearDistance);
	m_pLight->SetFarClip(m_aProjProps.m_fFarDistance);

	if (m_aProjProps.m_bUseCustomTexture && !m_aProjProps.m_hndTexture.IsPtrValid() && m_aProjProps.m_strCustomTexture.Length() > 0)
	{
		m_aProjProps.m_hndTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*TString(*m_aProjProps.m_strCustomTexture), true);
		if (m_aProjProps.m_hndTexture.IsPtrValid())
		{
		}
		else
		{
			Warning(WARNING_FXArt, TString("Failed to load projector light texture: %s", *m_aProjProps.m_strCustomTexture));
		}
	}

	m_pLight->SetAspectRatio(m_aProjProps.m_fAspectRatio);

	if (!m_aProjProps.m_pAttachedTo || m_aProjProps.m_pAttachedTo->Disabled() || m_aProjProps.m_pAttachedTo->Ghosted())
	{
		TVector orig = Mtx_GetWorld() * m_aProjProps.m_offset;

		TVector target = Mtx_GetWorld() * (m_aProjProps.m_offset + TVector(0.0f, -100.0f, 0.0f));

		m_pLight->SetLookAtMatrix(orig, target);
	}
	else if (!m_aProjProps.m_attachmentPointName.IsEmpty())
	{
		const TGMAttachment* pAttachment = m_aProjProps.m_pAttachedTo->Attachment_Get(TIDString(m_aProjProps.m_attachmentPointName), true);
		if (pAttachment)
		{
			TVector orig = pAttachment->GetWorld() * TVector(0.0f, 0.0f, 0.0f);
			TVector target = pAttachment->GetWorld() * m_aProjProps.m_offset;
			m_pLight->SetLookAtMatrix(orig, target);
		}
		else
		{
			Warning(WARNING_FXArt, TString("Failed to find attachment point %s in object %s", *m_aProjProps.m_attachmentPointName, m_aProjProps.m_pAttachedTo->GetScriptName()));
		}
	}
	else
	{
		TVector orig = m_aProjProps.m_pAttachedTo->Mtx_GetWorld() * m_aProjProps.m_offset;
		TVector target = m_aProjProps.m_pAttachedTo->Mtx_GetWorld() * (m_aProjProps.m_offset + TVector(0.0f, -100.0f, 0.0f));
		m_pLight->SetLookAtMatrix(orig, target);
	}
}





// Returns the projector's own settings. Changes to them reach the light at the next update.
TLightProjector* ILightProjector::GetProperties() // FUNCTION: SHH 0x104ae430
{
	return &m_aProjProps;
}
// Copies a whole set of projector settings. They reach the light at the next update.
void ILightProjector::SetProperties(TLightProjector* pProps) // FUNCTION: SHH 0x104ae450
{
	m_aProjProps = *pProps;
}
// Updates and draws the light while it is on, with random flicker if set. "Flash once" then turns it off.
void ILightProjector::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x104ae480
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "ProjectorLight");
	if (!m_bDisabled)
	{
		if (!m_aProjProps.m_pAttachedTo || (m_aProjProps.m_pAttachedTo.GetPtr() && !m_aProjProps.m_pAttachedTo->Disabled() && !m_aProjProps.m_pAttachedTo->Ghosted()))
		{
			UpdateLightFromProps();
			if (m_aProjProps.m_bRandomFlicker)
			{
				m_pLight->SetColor(m_aProjProps.m_rgbColor * (TGO::Rand(1.0f) * (1.0f - m_aProjProps.m_fFlickerColorRange) + m_aProjProps.m_fFlickerColorRange));
				m_pLight->SetFarClip((TGO::Rand(1.0f) * (1.0f - m_aProjProps.m_fFlickerDistanceRange) + m_aProjProps.m_fFlickerDistanceRange) * m_aProjProps.m_fFarDistance);
			}

			m_pLight->AddToRenderList(TRndScene::GetDefaultWorldListID());
			if (m_aProjProps.m_bFlashOnce)
				m_bDisabled = true;
		}
	}







	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Switches the light on.
void ILightProjector::Trigger() // FUNCTION: SHH 0x104ae6e0
{
	m_bDisabled = false;
}
// Switches the light off.
void ILightProjector::UnTrigger() // FUNCTION: SHH 0x104ae700
{
	m_bDisabled = true;
}
// Exposes the light type, range, colour, texture, offset, attachment, flicker and "flash once" settings.
void ILightProjector::Prop_Serialize() // FUNCTION: SHH 0x104ae720
{
	IObject::Prop_Serialize();

	const char* pszProjectorTypeList[] = { "Omni", "Spot", "Parallel", 0 };
	const char* pszProjectorAttenuationList[] = { "None", "Linear", "Exponential", 0 };













	GetClassScriptDef()->Prop_AddDrp("Projector Type", m_aProjProps.m_nType, 0, pszProjectorTypeList, RND_LIGHT_NUMTYPES)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddDrp("Attenuation", m_aProjProps.m_nAttenuation, 0, pszProjectorAttenuationList, RND_LIGHT_ATTENUATION_NUMTYPES)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Shadow Caster", m_aProjProps.m_bIsShadowCaster, 0);
	GetClassScriptDef()->Prop_AddClr("Color", m_aProjProps.m_rgbColor, 0);
	GetClassScriptDef()->Prop_AddFlt("FOV", m_aProjProps.m_fFOV, 0, 0.0f, 359.999f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Near Distance", m_aProjProps.m_fNearDistance, 0, 0.0f, 1024.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Far Distance", m_aProjProps.m_fFarDistance, 0, 0.0f, 32768.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Projection depth bias", m_aProjProps.m_fProjectionDepthBias, 0, 0.0f, 5.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Use Custom Texture", m_aProjProps.m_bUseCustomTexture, 0);

	GetClassScriptDef()->Prop_AddImg("Custom Texture", "Textures", m_aProjProps.m_strCustomTexture, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Emit Offset X", m_aProjProps.m_offset.x, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Emit Offset Y", m_aProjProps.m_offset.y, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Emit Offset Z", m_aProjProps.m_offset.z, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtr("Attached to", m_aProjProps.m_pAttachedTo, 0);
	GetClassScriptDef()->Prop_AddStr("Attachment point name", m_aProjProps.m_attachmentPointName, 0);
	GetClassScriptDef()->Prop_AddBool("Do Random Flicker", m_aProjProps.m_bRandomFlicker, 0);
	GetClassScriptDef()->Prop_AddBool("Flash once on trigger", m_aProjProps.m_bFlashOnce, 0);
}

// Draws the light icon, a downward direction marker and the projector itself in the level editor.
void ILightProjector::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104aeb30
{
	dList.Add(new TInstRenderDataSprite("Light", 32.0f));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_yNeg));

	if (!m_aProjProps.m_strCustomTexture.IsEmpty())
		m_aProjProps.m_hndTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*TString(*m_aProjProps.m_strCustomTexture), true);
	else
		m_aProjProps.m_hndTexture = 0;

	TInstRenderDataLightProjector* pLightProjector = new TInstRenderDataLightProjector(&m_aProjProps);
	pLightProjector->m_nFilter = RENDER_LIGHT;
	dList.Add(pLightProjector);
	IEntity::SlayEd_QueryDrawInfo(dList);
}







// Does nothing.
void ILightProjector::SlayEd_Init() // FUNCTION: SHH 0x104aef40 // The retail editor hook is empty. Compile verification pending.
{
}




// FUNCTION: SHH 0x104af770 ??_EILightProjector@@UAEPAXI@Z // Generated by the projector lifetime path and pending compile verification.
// FUNCTION: SHH 0x104af7b0 ??1TLightProjector@@QAE@XZ // The original emitting caller is still open.
// FUNCTION: SHH 0x104afa40 ??4TLightProjector@@QAEAAU0@ABU0@@Z


// FUNCTION: SHH 0x104afd00 ??_ETInstRenderDataLightProjector@@UAEPAXI@Z
// FUNCTION: SHH 0x104afd40 ?CreateInstance@?$TScriptDefTemplate@UILightProjector@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104afec0 ?GetTypeInfo@?$TScriptDefTemplate@UILightProjector@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104afef0 ?CreateDefaultInstance@?$TScriptDefTemplate@UILightProjector@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104b0090 ??_E?$TScriptDefTemplate@UILightProjector@@@@UAEPAXI@Z // Generated by the script definition lifetime path and pending compile verification.
// FUNCTION: SHH 0x104af820 ??0TRndColorConvert@@QAE@ABUTRGB@@@Z
// FUNCTION: SHH 0x104af880 ?SetAspectRatio@TRndCameraBase@@QAEXM@Z
