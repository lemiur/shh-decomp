#include "RenderAPI.h"
#include <IDynamicLight.h>
#include "InstanceManager.h"
#include "StdTimer.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include <RndLight.hpp>
#include "Scene/RndScene.h"
// include: c:\slayer\pc\slayer\engine\egraphics\scene
static inline TEInterface* IEngine() { return IStandard->base.pIF; } static const char* ATTENUATION_TYPES[] = { "None", "Linear", "Exponential", 0 };
INSTANCE_IMPLEMENT(IDynamicLight, IEntity) // FUNCTION: SHH 0x10295160 // FUNCTION: SHH 0x10295170 // FUNCTION: SHH 0x10295180 // FUNCTION: SHH 0x10295190 // FUNCTION: SHH 0x102951a0
// Starts as a white light of normal strength with linear falloff, attached to nothing.
IDynamicLight::IDynamicLight() // FUNCTION: SHH 0x102951e0
	: m_color(1.0f, 1.0f, 1.0f)
	, m_intensity(1.0f)
	, m_attenuationType(RND_LIGHT_ATTENUATION_LINEAR)
	, m_light(0)
	, m_attachTo(0)
	, m_attachOrientation(true)
	, m_attachment(0)
	, m_attachmentOffset(0.0f, 0.0f, 0.0f)
{
	m_timerGroup = TIMERCAT_RENDERING;
	managerFlags |= MANAGERFLAG_UNK80;
}
// Exposes the colour, intensity and falloff (omni lights ignore it), and the object and place to follow.
void IDynamicLight::Prop_Serialize() // FUNCTION: SHH 0x10295340
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddClr("Color", m_color, 0);
	GetClassScriptDef()->Prop_AddFlt("Intensity", m_intensity, 0, 0.0f, 1e38f);
	GetClassScriptDef()->Prop_AddDrp("Attenuation Type", *(unsigned int*)&m_attenuationType, 0, ATTENUATION_TYPES, RND_LIGHT_ATTENUATION_NUMTYPES);
	GetClassScriptDef()->Prop_AddInstPtr("Attach To Object", m_attachTo, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddIDStr("Attachment Point Name", m_attachmentName, 0);
	GetClassScriptDef()->Prop_AddBool("Orient To Attachment?", m_attachOrientation, 0);
	GetClassScriptDef()->Prop_AddFlt("Attachment Offset X", m_attachmentOffset.x, 0, -1e38f, 1e38f);
	GetClassScriptDef()->Prop_AddFlt("Attachment Offset Y", m_attachmentOffset.y, 0, -1e38f, 1e38f);
	GetClassScriptDef()->Prop_AddFlt("Attachment Offset Z", m_attachmentOffset.z, 0, -1e38f, 1e38f);
}
// Creates the render light and sets its colour. It is on from the start only if it has an object to follow.
bool IDynamicLight::Init() { // FUNCTION: SHH 0x10295500
	if (!IObject::Init())
		return false;

	m_light = CreateLight();

	ASSERT(m_light);
	if (!m_light)
		return false;

	TRGB color = m_color * m_intensity;
	m_light->SetColor(color);

	if (m_attachTo)
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}

	return true;
}

#include "TInstRenderData.h"
#include "GWatchState.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "StdDynArray.hpp"
// Binds the light to the named attachment point of its object, or else to the named bone, or the object itself.
void IDynamicLight::InitInLevel() // FUNCTION: SHH 0x10295640
{
	IObject::InitInLevel();

	if (m_attachTo)
	{
		if (!m_attachmentName.IsEmpty())
		{
			if (TGObjectBind::HasAttachment(m_attachTo->GetID(), m_attachmentName))
			{
				m_binding = TGObjectBind(m_attachTo->GetID(), m_attachmentName);
			}
			else if (TGObjectBind::HasBone(m_attachTo->GetID(), m_attachmentName))
			{
				m_binding = TGObjectBind(m_attachTo->GetID(), m_attachmentName, m_attachmentOffset);
			}
			else
			{
				m_binding = TGObjectBind(m_attachTo->GetID(), m_attachmentOffset);
			}
		}
		else
		{
			m_binding = TGObjectBind(m_attachTo->GetID(), m_attachmentOffset);
		}
	}
}
// Adds the light to this frame's list of lights for the world view.
void IDynamicLight::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10295910
{
	m_light->AddToRenderList(TRndScene::GetDefaultWorldListID());
}
// Switches the light on. A dynamic light is only added to the scene while it ticks.
void IDynamicLight::Trigger() // FUNCTION: SHH 0x10295940
{
	IObject::Trigger();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}
// Switches the light off by stopping its tick.
void IDynamicLight::UnTrigger() // FUNCTION: SHH 0x10295970
{
	IObject::UnTrigger();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}
// Shows the light icon in the editor.
void IDynamicLight::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x102959a0
{
	renderList.Add(new TInstRenderDataSprite("Light", 32.0f));
}
// Lists the light's intensity, falloff type and colour, and draws a small white sphere at its position.
bool IDynamicLight::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10295ab0
{
	IObject::GetDebugWatchInfo(dList, mode, worldOrigin);
	switch (mode)
	{
	case 0:
	case 8:
		{
			worldOrigin = Mtx_GetWorld().GetTranslation();
			TWatchText text;
			text.color = TColor(255, 0, 0, 255);
			text.string = TString("Intensity: %f", m_intensity);
			dList.Add(text);
			text.string = TString("Attenuation: %s", ATTENUATION_TYPES[m_attenuationType]);
			dList.Add(text);
			text.string = TString("Color: R=%.2f G=%.2f B=%.2f", m_color.r, m_color.g, m_color.b);
			dList.Add(text);
			TRnd3DPrim::Sphere(worldOrigin, 10.0f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 8, 8, true, true, -1);
		}
		break;
	}
	return true;
}

INSTANCE_IMPLEMENT(IOmniLight, IDynamicLight) // FUNCTION: SHH 0x10295cf0 // FUNCTION: SHH 0x10295d00 // FUNCTION: SHH 0x10295d10 // FUNCTION: SHH 0x10295d20 // FUNCTION: SHH 0x10295d30
// Starts with a range of 128 units. Init creates the render light.
IOmniLight::IOmniLight() // FUNCTION: SHH 0x10295d70
	: m_light(0)
	, m_range(128.0f)
{
}
// Deletes the point light. Despite its name, MarkForDeletion deletes it at once.
IOmniLight::~IOmniLight() // FUNCTION: SHH 0x10295db0
{
	if (m_light)
		m_light->MarkForDeletion();
	m_light = 0;
}
// Exposes the light's range, besides the settings of every dynamic light.
void IOmniLight::Prop_Serialize() // FUNCTION: SHH 0x10295e50
{
	GetClassScriptDef()->Prop_AddFlt("Range", m_range, 0, 0.0f, 1e38f)->nSlayEdPropType = 2;
	IDynamicLight::Prop_Serialize();
}
// Creates the point light and gives it its range.
bool IOmniLight::Init() // FUNCTION: SHH 0x10295ea0
{
	if (!IDynamicLight::Init())
		return false;
	m_light->SetRange(m_range);
	return true;
}
// Moves the light to its own position or to the object it follows, then adds it to this frame's lights.
void IOmniLight::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10295f00
{
	TMatrix4 lightMatrix(Mtx_GetWorld());

	if (m_attachTo)
	{
		if (m_attachOrientation)
		{
			m_binding.GetBindPosition(lightMatrix);
		}
		else
		{
			m_binding.GetBindPosition(lightMatrix.rl);
		}
	}

	m_light->SetMatrix(lightMatrix);
	IDynamicLight::RenderSetup(params);
}
// Creates the per-pixel point light that does the actual lighting, for Init to set up.
TRndLight* IOmniLight::CreateLight() // FUNCTION: SHH 0x10295fa0
{
	return m_light = new TRndPixelLight();
}
// Shows the light's range in the editor as a sphere in the light's colour.
void IOmniLight::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x10296030
{
	IDynamicLight::SlayEd_QueryDrawInfo(renderList);
	TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_range);
	pSphere->m_rgbColor = m_color;
	pSphere->m_nFilter = RENDER_BOUND;
	renderList.Add(pSphere);
}

INSTANCE_IMPLEMENT(IProjectorLight, IDynamicLight) // FUNCTION: SHH 0x102961a0 // FUNCTION: SHH 0x102961b0 // FUNCTION: SHH 0x102961c0 // FUNCTION: SHH 0x102961d0 // FUNCTION: SHH 0x102961e0
// Starts with a 90 degree beam that reaches 128 units and casts no shadows.
IProjectorLight::IProjectorLight() // FUNCTION: SHH 0x10296220
	: m_light(0)
	, m_fov(90.0f)
	, m_nearClip(1.0f)
	, m_farClip(128.0f)
	, m_castShadowsStatic(false)
	, m_castShadowsDynamic(false)
{
}
// Deletes the spotlight and unregisters it from shadow mapping.
IProjectorLight::~IProjectorLight() // FUNCTION: SHH 0x102962f0
{
	if (m_light)
		m_light->MarkForDeletion();
	m_light = 0;
}
// Exposes the shadow options, the beam angle and its clip distances, and an optional texture to project.
void IProjectorLight::Prop_Serialize() // FUNCTION: SHH 0x102963a0
{
	IDynamicLight::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Cast Shadows For Statics?", m_castShadowsStatic, 0);
	GetClassScriptDef()->Prop_AddBool("Cast Shadows For Dynamics?", m_castShadowsDynamic, 0);
	GetClassScriptDef()->Prop_AddFlt("FOV", m_fov, 0, 0.0f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Near Clip Distance", m_nearClip, 0, 0.0f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Far Clip Distance", m_farClip, 0, 0.0f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddImg("Custom Texture", "Textures", m_texturePath, 0)->nSlayEdPropType = 2;
}
// Precaches the texture that the light projects, if it has one.
void IProjectorLight::PreCache() // FUNCTION: SHH 0x102964f0
{
	if (!m_texturePath.IsEmpty())
	{
		m_texturePath.Path_StripExt();
		IEngine()->pRes->PreCache(m_texturePath, RESOURCETYPE_TEXTURE, 0);
	}
}
// Creates the spotlight and sets its beam and projected texture. A missing texture only gives a warning.
bool IProjectorLight::Init() // FUNCTION: SHH 0x102965b0
{
	if (!IDynamicLight::Init())
		return false;

	if (!m_texturePath.IsEmpty())
	{
		m_texturePath.Path_StripExt();
		IEngine()->pRes->GetResource(m_resTexture, m_texturePath, RESOURCETYPE_TEXTURE);
		IEngine()->Res()->Lock(m_resTexture.m_pResBase, 0);
		if (!m_resTexture.IsPtrValid())
		{
			Warning(WARNING_FXArt, TString("Could not load spotlight texture '%s'", *m_texturePath));
		}
		else
		{
			m_light->SetTexture(m_resTexture);
		}
	}

	m_light->SetNearClip(m_nearClip);
	m_light->SetFarClip(m_farClip);
	m_light->SetFOV(static_cast<float>(m_fov * 3.14159265358979323846f / 180.0));
	return true;
}
// Aims the light from its own transform or from the object it follows, then adds it to this frame's lights.
void IProjectorLight::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x102968d0
{
	TMatrix4 lightMatrix(Mtx_GetWorld());

	if (m_attachTo)
	{
		if (m_attachOrientation)
		{
			m_binding.GetBindPosition(lightMatrix);
		}
		else
		{
			m_binding.GetBindPosition(lightMatrix.rl);
		}
	}

	m_light->SetMatrix(lightMatrix);
	IDynamicLight::RenderSetup(params);
}
// Creates the spotlight, with shadows for static and moving objects as set in the editor.
TRndLight* IProjectorLight::CreateLight() // FUNCTION: SHH 0x10296970
{
	return m_light = new TRndProjectorLight(RND_LIGHT_SPOT, m_attenuationType, m_castShadowsStatic, m_castShadowsDynamic, true);
}
// Shows which way the light points in the editor, along its positive Z axis.
void IProjectorLight::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x10296a20
{
	IDynamicLight::SlayEd_QueryDrawInfo(renderList);
	renderList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
}
// Adds the shadow options, clip distances and projected texture to the debug text of the light.
bool IProjectorLight::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10296b10
{
	IDynamicLight::GetDebugWatchInfo(dList, mode, worldOrigin);
	switch (mode)
	{
	case 0:
	case 8:
		{
			worldOrigin = Mtx_GetWorld().GetTranslation();
			TWatchText text;
			text.color = TColor(255, 0, 0, 255);
			if (m_castShadowsStatic)
			{
				text.string = TString("Static Shadows: TRUE");
				dList.Add(text);
			}
			else
			{
				text.string = TString("Static Shadows: FALSE");
				dList.Add(text);
			}
			if (m_castShadowsDynamic)
			{
				text.string = TString("Dynamic Shadows: TRUE");
				dList.Add(text);
			}
			else
			{
				text.string = TString("Dynamic Shadows: FALSE");
				dList.Add(text);
			}
			text.string = TString("Near Clip Distance: %.2f", m_nearClip);
			dList.Add(text);
			text.string = TString("Far Clip Distance: %.2f", m_farClip);
			dList.Add(text);
			if (m_texturePath.Length())
			{
				text.string = TString("Custom Texture: %s", m_texturePath);
				dList.Add(text);
			}
		}
		break;
	}
	return true;
}

// FUNCTION: SHH 0x10297510 ?GetTypeInfo@IDynamicLight@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10297540 ?IsTypeOf@IDynamicLight@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x102975d0 ?GetParentTypeInfo@IDynamicLight@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10297600 ?GetTypeName@IDynamicLight@@UAEPBDXZ
// FUNCTION: SHH 0x10297620 ?IsEditorType@IDynamicLight@@UBE_NXZ
// FUNCTION: SHH 0x10297630 ?CreateLight@IDynamicLight@@MAEPAUTRndLight@@XZ
// FUNCTION: SHH 0x10297680 ??_GIDynamicLight@@UAEPAXI@Z
// FUNCTION: SHH 0x102978a0 ?GetTypeInfo@IOmniLight@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102978d0 ?IsTypeOf@IOmniLight@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10297970 ?GetParentTypeInfo@IOmniLight@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102979a0 ?GetTypeName@IOmniLight@@UAEPBDXZ
// FUNCTION: SHH 0x102979c0 ?IsEditorType@IOmniLight@@UBE_NXZ
// FUNCTION: SHH 0x102979d0 ??_EIOmniLight@@UAEPAXI@Z
// FUNCTION: SHH 0x10297a10 ??1IDynamicLight@@UAE@XZ
// FUNCTION: SHH 0x10297b60 ?GetTypeInfo@IProjectorLight@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10297b90 ?IsTypeOf@IProjectorLight@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10297c30 ?GetParentTypeInfo@IProjectorLight@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10297c60 ?GetTypeName@IProjectorLight@@UAEPBDXZ
// FUNCTION: SHH 0x10297c80 ?IsEditorType@IProjectorLight@@UBE_NXZ
// FUNCTION: SHH 0x10297c90 ??_EIProjectorLight@@UAEPAXI@Z
// FUNCTION: SHH 0x102981e0 ??_E?$TScriptDefTemplate@UIDynamicLight@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10298580 ??_E?$TScriptDefTemplate@UIOmniLight@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10298920 ??_G?$TScriptDefTemplate@UIProjectorLight@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10297e90 ?CreateInstance@?$TScriptDefTemplate@UIDynamicLight@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10298010 ?GetTypeInfo@?$TScriptDefTemplate@UIDynamicLight@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10298040 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDynamicLight@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10298230 ?CreateInstance@?$TScriptDefTemplate@UIOmniLight@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x102983b0 ?GetTypeInfo@?$TScriptDefTemplate@UIOmniLight@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x102983e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIOmniLight@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x102985d0 ?CreateInstance@?$TScriptDefTemplate@UIProjectorLight@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10298750 ?GetTypeInfo@?$TScriptDefTemplate@UIProjectorLight@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10298780 ?CreateDefaultInstance@?$TScriptDefTemplate@UIProjectorLight@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10297db0 ?SetTexture@TRndProjectorLight@@QAEXU?$TResource@UTRndTexture@@@@@Z
