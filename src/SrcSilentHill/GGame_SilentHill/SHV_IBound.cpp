#include <InstanceManager.h>
#include "SHV_IBound.h"
#include "StdDynArray.hpp"
#include "StdMathPlane.h"
#include "StdMathTrig.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "ICharacter.h"
#include "CharScriptImplement.h"
#include "GCharGrappling.h"
#include "GO.h"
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

bool IBound::Init() // FUNCTION: SHH 0x10e0e820
{
	SetRadius(m_BoundRadius);
	SetWidth(m_BoundWidth);
	SetHeight(m_BoundHeight);
	SetDepth(m_BoundDepth);

	if (!IObject::Init())
		return false;

	if (!CreateCollision())
		return false;

	return true;
}

void IBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e0f2f0
{
}

void IBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10e0f300
{
}

void IBound::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x10e0f310
{
	IObject::Render_Debug(options);

	if (IStandard->base.pIF->pDynamicParams->drawDebug.drawNav)
	{
		TMatrix4 World = Mtx_GetWorld();
		switch (m_BoundType)
		{
		default:
		case 0:
			TRnd3DPrim::Sphere(World, m_BoundRadius, TRGBA(0.75f, 0.0f, 0.0f, 1.0f), 12, 12, false, false, -1);
			break;
		case 1:
			World.rl.y -= m_BoundHalfHeight;
			TRnd3DPrim::Cylinder(World, m_BoundRadius, m_BoundHeight, TRGBA(0.75f, 0.0f, 0.0f, 1.0f), 2, 16, false, false, -1);
			break;
		case 2:
			World.rl.y += m_BoundHalfHeight;
			TRnd3DPrim::Box(World, m_BoundDepth, m_BoundHeight, m_BoundWidth, TRGBA(0.75f, 0.0f, 0.0f, 1.0f), true, false, -1);
			break;
		}
	}
}

bool IBound::InBound(const TVector& point) // FUNCTION: SHH 0x10e0f540
{
	TMatrix4 world = Mtx_GetWorld();

	if (m_BoundType == 2)
	{
		TPlane plane;
		float dist;

		plane.Set(world.rx, world.rl);
		dist = plane.DistanceToPlane(point);
		if (MAbs(dist) >= m_BoundHalfDepth)
			return false;

		plane.Set(world.rz, world.rl);
		dist = plane.DistanceToPlane(point);
		if (MAbs(dist) >= m_BoundHalfWidth)
			return false;

		plane.Set(world.ry, world.rl);
		dist = plane.DistanceToPlane(point);
		if (dist >= m_BoundHeight || dist <= 0.0)
			return false;

		return true;
	}
	else if (m_BoundType == 1)
	{
		if (point.y < world.rl.y || point.y > world.rl.y + m_BoundHeight)
			return false;
		else
		{
			TVector delta = point - world.rl;
			return delta.LengthHorizSquared() <= m_BoundRadiusSq;
		}
	}
	else
	{
		TVector delta = point - world.rl;
		return delta.LengthSquared() <= m_BoundRadiusSq;
	}
}

bool IBound::InOpenBottomBound(const TVector& point) // FUNCTION: SHH 0x10e0f900
{
	TMatrix4 world = Mtx_GetWorld();

	if (m_BoundType == 2)
	{
		TPlane plane;
		float dist;

		plane.Set(world.rx, world.rl);
		dist = plane.DistanceToPlane(point);
		if (MAbs(dist) >= m_BoundHalfDepth)
			return false;

		plane.Set(world.rz, world.rl);
		dist = plane.DistanceToPlane(point);
		if (MAbs(dist) >= m_BoundHalfWidth)
			return false;

		plane.Set(world.ry, world.rl);
		dist = plane.DistanceToPlane(point);
		if (dist >= m_BoundHeight)
			return false;

		return true;
	}
	else if (m_BoundType == 1)
	{
		if (point.y > world.rl.y + m_BoundHeight)
			return false;
		else
		{
			TVector delta = point - world.rl;
			return delta.LengthHorizSquared() <= m_BoundRadiusSq;
		}
	}
	else
	{
		TVector delta = point - world.rl;
		if (delta.LengthSquared() <= m_BoundRadiusSq)
			return true;
		else if (point.y > world.rl.y)
			return false;
		else
			return delta.LengthHorizSquared() <= m_BoundRadiusSq;
	}
}

bool IBound::InOpenTopBound(const TVector& point) // FUNCTION: SHH 0x10e0fcf0
{
	TMatrix4 world = Mtx_GetWorld();

	if (m_BoundType == 2)
	{
		TPlane plane;
		float dist;

		plane.Set(world.rx, world.rl);
		dist = plane.DistanceToPlane(point);
		if (MAbs(dist) >= m_BoundHalfDepth)
			return false;

		plane.Set(world.rz, world.rl);
		dist = plane.DistanceToPlane(point);
		if (MAbs(dist) >= m_BoundHalfWidth)
			return false;

		plane.Set(world.ry, world.rl);
		dist = plane.DistanceToPlane(point);
		if (dist <= 0.0)
			return false;

		return true;
	}
	else if (m_BoundType == 1)
	{
		if (point.y < world.rl.y)
			return false;
		else
		{
			TVector delta = point - world.rl;
			return delta.LengthHorizSquared() <= m_BoundRadiusSq;
		}
	}
	else
	{
		TVector delta = point - world.rl;
		if (delta.LengthSquared() <= m_BoundRadiusSq)
			return true;
		else if (point.y < world.rl.y)
			return false;
		else
			return delta.LengthHorizSquared() <= m_BoundRadiusSq;
	}
}

bool IBound::InOpenTopAndBottomBound(const TVector& point) // FUNCTION: SHH 0x10e100c0
{
	TMatrix4 world = Mtx_GetWorld();

	if (m_BoundType == 2)
	{
		TPlane plane;
		float dist;

		plane.Set(world.rx, world.rl);
		dist = plane.DistanceToPlane(point);
		if (MAbs(dist) >= m_BoundHalfDepth)
			return false;

		plane.Set(world.rz, world.rl);
		dist = plane.DistanceToPlane(point);
		if (MAbs(dist) >= m_BoundHalfWidth)
			return false;

		return true;
	}
	else
	{
		TVector delta = point - world.rl;
		return delta.LengthHorizSquared() <= m_BoundRadiusSq;
	}
}

TVector IBound::GetRandomPointInBound() // FUNCTION: SHH 0x10e10300
{
	const TMatrix4& world = Mtx_GetWorld();
	TVector point;

	switch (m_BoundType)
	{
	default:
	case 0:
		point = TGO::RandInUnitSphere();
		point *= m_BoundRadius;
		point = world.rl + point;
		break;
	case 1:
	{
		point = world.rl;
		point.y += TGO::Rand(m_BoundHeight);
		TVector2 circle;
		circle = TGO::RandInUnitCircle();
		circle *= m_BoundRadius;
		point.x += circle.x;
		point.y += circle.y; // original quirk: adds circle.y to y instead of z
		break;
	}
	case 2:
		point = world.rl;
		point += world.rx * (TGO::Rand(m_BoundDepth) - m_BoundHalfDepth);
		point += world.rz * (TGO::Rand(m_BoundWidth) - m_BoundHalfWidth);
		point += world.ry * TGO::Rand(m_BoundHeight);
		break;
	}

	return point;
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

void ISpecialTriggerBound::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e12e10
{
	IObject::Tick(params);

	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (pPlayer && pPlayer->pScriptData && pPlayer->pScriptData->m_grappleManager && !pPlayer->pScriptData->m_grappleManager->IsGrappling())
	{
		for (int i = 0, len = m_dObjects.Length(); i < len; ++i)
		{
			SendTrigger(m_dObjects[i], 0);
		}
		SetManagerFlags(managerFlags & ~8);
	}
}

void ISpecialTriggerBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e12f00
{
	if (m_bTriggered)
		return;

	if (params.m_pObject == TGO::GetPlayer())
	{
		m_bTriggered = true;

		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
		if (pPlayer && pPlayer->pScriptData && pPlayer->pScriptData->m_grappleManager && pPlayer->pScriptData->m_grappleManager->IsGrappling())
		{
			SetManagerFlags(managerFlags | 8);
			return;
		}

		for (int i = 0, len = m_dObjects.Length(); i < len; ++i)
		{
			SendTrigger(m_dObjects[i], 0);
		}
	}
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
