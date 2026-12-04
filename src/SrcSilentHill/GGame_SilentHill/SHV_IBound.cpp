#include <InstanceManager.h>
#include "SHV_IBound.h"
#include "StdDynArray.hpp"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
INSTANCE_IMPLEMENT(IBound, IEntity) // FUNCTION: SHH 0x10e0e340 // FUNCTION: SHH 0x10e0e350 // FUNCTION: SHH 0x10e0e360 // FUNCTION: SHH 0x10e0e370 // FUNCTION: SHH 0x10e0e380

INSTANCE_IMPLEMENT(ISpecialTriggerBound, IEntity) // FUNCTION: SHH 0x10e0e3c0 // FUNCTION: SHH 0x10e0e3d0 // FUNCTION: SHH 0x10e0e3e0 // FUNCTION: SHH 0x10e0e3f0 // FUNCTION: SHH 0x10e0e400

IBound::IBound() // FUNCTION: SHH 0x10e0e440
{
	m_CreateCollision = true;
	m_BoundRadius = 16.0f;
	m_BoundWidth = 64.0f;
	m_BoundDepth = 64.0f;
	m_BoundHeight = 64.0f;
	m_BoundType = 2;
	managerFlags = 0xC0;
}

const char* IBound::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e0e640
{
	return "bound";
}

void IBound::Prop_Serialize() // FUNCTION: SHH 0x10e0e650
{
	Parent::Prop_Serialize();
	TScriptDef* pSD = GetClassScriptDef();
	pSD->Prop_AddFlt("Bound Radius", m_BoundRadius, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Bound Width", m_BoundWidth, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Bound Height", m_BoundHeight, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Bound Depth", m_BoundDepth, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	TArray<const char*> BoundsType;
	BoundsType.Add("Sphere");
	BoundsType.Add("Cylinder");
	BoundsType.Add("Box");
	pSD->Prop_AddDrp("Bounds Type", (unsigned int&)m_BoundType, 0, BoundsType)->nSlayEdPropType = 2;
	pSD->Prop_AddBool("Create Collision", m_CreateCollision, 0)->SetHelpText("Should this IBound create collision?");
}

void IBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e0f2f0
{
}

void IBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10e0f300
{
}

TVector IBound::GetBottom() // FUNCTION: SHH 0x10e11b50
{
	return Mtx_GetPosition();
}

TVector IBound::GetCenter() // FUNCTION: SHH 0x10e11b90
{
	return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHalfHeight;
}

TVector IBound::GetTop() // FUNCTION: SHH 0x10e11be0
{
	return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHeight;
}

TVector IBound::GetLeft() // FUNCTION: SHH 0x10e11c30
{
	return Mtx_GetPosition() + Mtx_GetWorld().rx * -m_BoundHalfDepth + Mtx_GetWorld().ry * m_BoundHalfHeight;
}

TVector IBound::GetRight() // FUNCTION: SHH 0x10e11cc0
{
	return Mtx_GetPosition() + Mtx_GetWorld().rx * m_BoundHalfDepth + Mtx_GetWorld().ry * m_BoundHalfHeight;
}

TVector IBound::GetFront() // FUNCTION: SHH 0x10e11d40
{
	return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHalfHeight + Mtx_GetWorld().rz * m_BoundHalfWidth;
}

TVector IBound::GetBack() // FUNCTION: SHH 0x10e11dd0
{
	return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHalfHeight + Mtx_GetWorld().rz * -m_BoundHalfWidth;
}

ISpecialTriggerBound::ISpecialTriggerBound() // FUNCTION: SHH 0x10e11e60
	: m_bTriggered(false)
	, m_BoundRadius(16.0f)
	, m_BoundWidth(64.0f)
	, m_BoundDepth(64.0f)
	, m_BoundHeight(64.0f)
	, m_BoundType(2)
{
	managerFlags = 0xC0;
}

const char* ISpecialTriggerBound::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e122a0
{
	return "bound";
}

void ISpecialTriggerBound::Prop_Serialize() // FUNCTION: SHH 0x10e122b0
{
	Parent::Prop_Serialize();
	TScriptDef* pSD = GetClassScriptDef();
	pSD->Prop_AddFlt("Bound Radius", m_BoundRadius, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Bound Width", m_BoundWidth, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Bound Height", m_BoundHeight, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Bound Depth", m_BoundDepth, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	TArray<const char*> BoundsType;
	BoundsType.Add("Sphere");
	BoundsType.Add("Cylinder");
	BoundsType.Add("Box");
	pSD->Prop_AddDrp("Bounds Type", (unsigned int&)m_BoundType, 0, BoundsType)->nSlayEdPropType = 2;
	pSD->Prop_AddInstPtrList("Objects", m_dObjects, 256, 0)->nSlayEdPropType = 2;
}

// Header and compiler-generated functions owned by this object:
// FUNCTION: SHH 0x10e15d00 ?GetTypeInfo@IBound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e15d30 ?GetParentTypeInfo@IBound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e15d60 ?GetTypeName@IBound@@UAEPBDXZ
// FUNCTION: SHH 0x10e15d80 ?IsEditorType@IBound@@UBE_NXZ
// FUNCTION: SHH 0x10e15d90 ??_EIBound@@UAEPAXI@Z
// FUNCTION: SHH 0x10e15e10 ?GetTypeInfo@ISpecialTriggerBound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e15e40 ?IsTypeOf@ISpecialTriggerBound@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e15ed0 ?GetParentTypeInfo@ISpecialTriggerBound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e15f00 ?GetTypeName@ISpecialTriggerBound@@UAEPBDXZ
// FUNCTION: SHH 0x10e15f20 ?IsEditorType@ISpecialTriggerBound@@UBE_NXZ
// FUNCTION: SHH 0x10e15f30 ??_GISpecialTriggerBound@@UAEPAXI@Z
// FUNCTION: SHH 0x10e16000 ?CreateInstance@?$TScriptDefTemplate@UIBound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e16180 ?GetTypeInfo@?$TScriptDefTemplate@UIBound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e161b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIBound@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e16350 ??_E?$TScriptDefTemplate@UIBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e163a0 ?CreateInstance@?$TScriptDefTemplate@UISpecialTriggerBound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e16520 ?GetTypeInfo@?$TScriptDefTemplate@UISpecialTriggerBound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e16550 ?CreateDefaultInstance@?$TScriptDefTemplate@UISpecialTriggerBound@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e166f0 ??_G?$TScriptDefTemplate@UISpecialTriggerBound@@@@UAEPAXI@Z
