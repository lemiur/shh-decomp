#include <IDynamicLight.h>
#include "InstanceManager.h"
#include "StdMem_Track.h"
#include "StdTimer.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"

static const char* s_attenuationTypes[RND_LIGHT_ATTENUATION_NUMTYPES] = { "None", "Linear", "Exponential" };
INSTANCE_IMPLEMENT(IDynamicLight, IEntity) // FUNCTION: SHH 0x10295160 // FUNCTION: SHH 0x10295170 // FUNCTION: SHH 0x10295180 // FUNCTION: SHH 0x10295190 // FUNCTION: SHH 0x102951a0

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

void IDynamicLight::Prop_Serialize() // STUB: SHH 0x10295340
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddClr("Color", m_color, 0);
	GetClassScriptDef()->Prop_AddFlt("Intensity", m_intensity, 0, 0.0f, 1e38f);
	GetClassScriptDef()->Prop_AddDrp("Attenuation Type", *(unsigned int*)&m_attenuationType, 0, s_attenuationTypes, RND_LIGHT_ATTENUATION_NUMTYPES);
	GetClassScriptDef()->Prop_AddInstPtr("Attach To Object", m_attachTo, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddIDStr("Attachment Point Name", m_attachmentName, 0);
	GetClassScriptDef()->Prop_AddBool("Orient To Attachment?", m_attachOrientation, 0);
	GetClassScriptDef()->Prop_AddFlt("Attachment Offset X", m_attachmentOffset.x, 0, -1e38f, 1e38f);
	GetClassScriptDef()->Prop_AddFlt("Attachment Offset Y", m_attachmentOffset.y, 0, -1e38f, 1e38f);
	GetClassScriptDef()->Prop_AddFlt("Attachment Offset Z", m_attachmentOffset.z, 0, -1e38f, 1e38f);
}

bool IDynamicLight::Init() { // STUB: SHH 0x10295500 // Retail expands TRndLight::SetColor inline.
	if (!IObject::Init())
		return false;

	m_light = CreateLight();

	ASSERT(m_light);
	if (!m_light)
		return false;


	m_light->SetColor(m_color * m_intensity);

	if (m_attachTo)
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}

	return true;
}

void IDynamicLight::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10295910
{
	m_light->AddToRenderList(TRndScene::GetDefaultWorldListID());
}

void IDynamicLight::Trigger() // FUNCTION: SHH 0x10295940
{
	IObject::Trigger();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}

void IDynamicLight::UnTrigger() // FUNCTION: SHH 0x10295970
{
	IObject::UnTrigger();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

INSTANCE_IMPLEMENT(IOmniLight, IDynamicLight) // FUNCTION: SHH 0x10295cf0 // FUNCTION: SHH 0x10295d00 // FUNCTION: SHH 0x10295d10 // FUNCTION: SHH 0x10295d20 // FUNCTION: SHH 0x10295d30

IOmniLight::IOmniLight() // FUNCTION: SHH 0x10295d70
	: m_light(0)
	, m_range(128.0f)
{
}

IOmniLight::~IOmniLight() // FUNCTION: SHH 0x10295db0
{
	if (m_light)
		m_light->MarkForDeletion();
	m_light = 0;
}

void IOmniLight::Prop_Serialize() // FUNCTION: SHH 0x10295e50
{
	GetClassScriptDef()->Prop_AddFlt("Range", m_range, 0, 0.0f, 1e38f)->nSlayEdPropType = 2;
	IDynamicLight::Prop_Serialize();
}

bool IOmniLight::Init() // FUNCTION: SHH 0x10295ea0
{
	if (!IDynamicLight::Init())
		return false;
	m_light->SetRange(m_range);
	return true;
}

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

TRndLight* IOmniLight::CreateLight() // FUNCTION: SHH 0x10295fa0
{
	return m_light = new TRndPixelLight();
}

INSTANCE_IMPLEMENT(IProjectorLight, IDynamicLight) // FUNCTION: SHH 0x102961a0 // FUNCTION: SHH 0x102961b0 // FUNCTION: SHH 0x102961c0 // FUNCTION: SHH 0x102961d0 // FUNCTION: SHH 0x102961e0

IProjectorLight::IProjectorLight() // FUNCTION: SHH 0x10296220
	: m_light(0)
	, m_fov(90.0f)
	, m_nearClip(1.0f)
	, m_farClip(128.0f)
	, m_castShadowsStatic(false)
	, m_castShadowsDynamic(false)
{
}

IProjectorLight::~IProjectorLight() // FUNCTION: SHH 0x102962f0
{
	if (m_light)
		m_light->MarkForDeletion();
	m_light = 0;
}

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

void IProjectorLight::PreCache() // STUB: SHH 0x102964f0
{
	if (!m_texturePath.IsEmpty())
	{
		m_texturePath.Path_StripExt();
		TFileName filename(m_texturePath, LOWERCASE);
		IStandard->base.pIF->Res()->PreCache(filename, RESOURCETYPE_TEXTURE, 0);
	}
}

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

TRndLight* IProjectorLight::CreateLight() // FUNCTION: SHH 0x10296970
{
	return m_light = new TRndProjectorLight(RND_LIGHT_SPOT, m_attenuationType, m_castShadowsStatic, m_castShadowsDynamic, true);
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
template IInstance* TScriptDefTemplate<IDynamicLight>::CreateInstance();
// FUNCTION: SHH 0x10298010 ?GetTypeInfo@?$TScriptDefTemplate@UIDynamicLight@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IDynamicLight>::GetTypeInfo();
// FUNCTION: SHH 0x10298040 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDynamicLight@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IDynamicLight>::CreateDefaultInstance();
// FUNCTION: SHH 0x10298230 ?CreateInstance@?$TScriptDefTemplate@UIOmniLight@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IOmniLight>::CreateInstance();
// FUNCTION: SHH 0x102983b0 ?GetTypeInfo@?$TScriptDefTemplate@UIOmniLight@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IOmniLight>::GetTypeInfo();
// FUNCTION: SHH 0x102983e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIOmniLight@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IOmniLight>::CreateDefaultInstance();
// FUNCTION: SHH 0x102985d0 ?CreateInstance@?$TScriptDefTemplate@UIProjectorLight@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IProjectorLight>::CreateInstance();
// FUNCTION: SHH 0x10298750 ?GetTypeInfo@?$TScriptDefTemplate@UIProjectorLight@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IProjectorLight>::GetTypeInfo();
// FUNCTION: SHH 0x10298780 ?CreateDefaultInstance@?$TScriptDefTemplate@UIProjectorLight@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IProjectorLight>::CreateDefaultInstance();
