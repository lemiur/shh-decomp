
#include <exception>
#include "CameraPriorityNames.h"
#include <InstanceManager.h>
#include "SHV_IBound.h"
#include "StdDynArray.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "gobjects\ICharacter.h"
#include "CharScriptImplement.h"
#include "GCharGrappling.h"
#include "GO.h"
#include "TInstRenderData.h"
#include "../../SrcCore/GHavokPhysics/HavokShapes.h"
#include "CameraDebugModes.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
INSTANCE_IMPLEMENT(IBound, IEntity) // FUNCTION: SHH 0x10e0e340 // FUNCTION: SHH 0x10e0e350 // FUNCTION: SHH 0x10e0e360 // FUNCTION: SHH 0x10e0e370 // FUNCTION: SHH 0x10e0e380

INSTANCE_IMPLEMENT(ISpecialTriggerBound, IEntity) // FUNCTION: SHH 0x10e0e3c0 // FUNCTION: SHH 0x10e0e3d0 // FUNCTION: SHH 0x10e0e3e0 // FUNCTION: SHH 0x10e0e3f0 // FUNCTION: SHH 0x10e0e400
// Editor drawing of an IBound: its shape plus the drag handles that resize it.
struct TInstRenderDataBoundHandler : public TInstRenderDataHandler
{
private:
	IBound* m_pBound;
public:
	TInstRenderDataBoundHandler(IBound* pBound);
	virtual bool OnHandleUpdate(TInstHandleData* pInstHandleData);
};
// Editor drawing of an ISpecialTriggerBound: its shape plus the drag handles that resize it.
struct TInstRenderDataBoundHandlerSpecial : public TInstRenderDataHandler
{
private:
	ISpecialTriggerBound* m_pBound;
public:
	TInstRenderDataBoundHandlerSpecial(ISpecialTriggerBound* pBound);
	virtual bool OnHandleUpdate(TInstHandleData* pInstHandleData);
};
// Starts as a box of 64 units on each side that creates its own touch collision.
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
// Adds the resizable shape and an arrow along the local +Z axis to what the editor draws.
void IBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e0e4d0
{
	dList.Add(new TInstRenderDataBoundHandler(this));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	Parent::SlayEd_QueryDrawInfo(dList);
}
// Returns the name of the editor icon for a bound.
const char* IBound::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e0e640
{
	return "bound";
}
// Exposes the shape (sphere, cylinder or box), its dimensions and the "Create Collision" switch to the editor.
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
// Caches the half sizes and the squared radius, then creates the collision. Fails if the size is not valid.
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
// Creates the touch volume, if enabled; cylinders are set upright first. False if every size is 0 or less.
bool IBound::CreateCollision() // FUNCTION: SHH 0x10e0e950
{
	if (!m_CreateCollision)
	{
		SetManagerFlags(managerFlags & ~0x40);
		return true;
	}

	if (m_BoundType == 1)
	{
		TMatrix4 mtx = Mtx_GetWorld();
		mtx.ry.Set(0.0f, 1.0f, 0.0f);
		mtx.rx = mtx.ry % mtx.rz;
		mtx.rx.Normalize();
		mtx.rz = mtx.rx % mtx.ry;
		Mtx_SetWorld(mtx, true);
	}

	physics::InitPhysics(this, physics::TObjectParams());
	physics::TPhantomProps PhantomProps(PHYSICS_CLASS_ALL_CHARACTERS_TRIGGER);

	switch (m_BoundType)
	{
	case 1:
		if (m_BoundHeight <= 0.0 && m_BoundRadius <= 0.0)
		{
			Warning(WARNING_LevelDesign, TString("Object %s has collision with a height, and radius less than or equal to 0. This is invalid.", *m_instanceName.ToString()));
			return false;
		}
		physics::collision::CreatePhantom(this, PhantomProps, physics::CreateShape(physics::TCylinderProps(m_BoundRadius, m_BoundHeight)));
		break;
	case 0:
		if (m_BoundRadius <= 0.0)
		{
			Warning(WARNING_LevelDesign, TString("Object %s has collision with a radius less than or equal to 0. This is invalid.", *m_instanceName.ToString()));
			return false;
		}
		PhantomProps.m_offset.y += m_BoundRadius;
		physics::collision::CreatePhantom(this, PhantomProps, physics::CreateShape(physics::TSphereProps(m_BoundRadius)));
		break;
	case 2:
		if (m_BoundHeight <= 0.0 && m_BoundWidth <= 0.0 && m_BoundDepth <= 0.0)
		{
			Warning(WARNING_LevelDesign, TString("Object %s has collision with a height, width, and depth less than or equal to 0. This is invalid.", *m_instanceName.ToString()));
			return false;
		}
		PhantomProps.m_offset.y = m_BoundHeight * 0.5;
		physics::collision::CreatePhantom(this, PhantomProps, physics::CreateShape(physics::TBoxProps(TVector(m_BoundDepth * 0.5, m_BoundHeight * 0.5, m_BoundWidth * 0.5))));
		break;
	}

	return true;
}
// Ignores objects that enter the bound; derived bounds react here.
void IBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x10e0f2f0
{
}
// Ignores objects that leave the bound; derived bounds react here.
void IBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x10e0f300
{
}
// Draws the shape in translucent blue while nav drawing is on. A cylinder appears half its height too low.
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
// Returns true if the point is inside the shape. The bound's position is the base of a box or cylinder.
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
// Like InBound, but the shape has no floor: points below it also count as inside.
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
// Like InBound, but the shape has no ceiling: points above it also count as inside.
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
// Tests only the horizontal outline of the shape, so points at any height above or below it count as inside.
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
// Returns a random point of the bound, on the surface of a sphere. A cylinder never varies z; y can overshoot.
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
// Builds the editor outline and one drag handle for each dimension that the bound's shape has.
TInstRenderDataBoundHandler::TInstRenderDataBoundHandler(IBound* pBound) // FUNCTION: SHH 0x10e105f0
{
	m_pBound = pBound;

	switch (m_pBound->GetBoundType())
	{
	case 1:
	{
		TInstRenderDataCylinder* pCylinder = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_pBound->GetHeight(), 0.0f), m_pBound->GetRadius(), 4, false);
		pCylinder->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pCylinder);

		TInstHandleDataPosition* pHandle1 = new TInstHandleDataPosition(TVector(m_pBound->GetRadius(), 0.0f, 0.0f));
		pHandle1->m_nHandleAxis = 1;
		m_aInstHandleDataArray.Add(pHandle1);

		TInstHandleDataPosition* pHandle2 = new TInstHandleDataPosition(TVector(0.0f, m_pBound->GetHeight(), 0.0f));
		pHandle2->m_nHandleAxis = 2;
		m_aInstHandleDataArray.Add(pHandle2);
	}
	break;
	case 0:
	{
		TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_pBound->GetRadius());
		pSphere->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pSphere);

		TInstHandleDataPosition* pHandle1 = new TInstHandleDataPosition(TVector(m_pBound->GetRadius(), 0.0f, 0.0f));
		pHandle1->m_nHandleAxis = 1;
		m_aInstHandleDataArray.Add(pHandle1);
	}
	break;
	case 2:
	{
		TInstRenderDataBox* pBox = new TInstRenderDataBox(TVector(m_pBound->GetDepth(), m_pBound->GetHeight(), m_pBound->GetWidth()), false, TVector(0.0f, 0.0f, 0.0f));
		pBox->originaAtBase = true;
		pBox->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pBox);

		TInstHandleDataPosition* pHandle1 = new TInstHandleDataPosition(TVector(m_pBound->GetDepth() * 0.5f, 0.0f, 0.0f));
		pHandle1->m_nHandleAxis = 1;
		m_aInstHandleDataArray.Add(pHandle1);

		TInstHandleDataPosition* pHandle2 = new TInstHandleDataPosition(TVector(0.0f, m_pBound->GetHeight(), 0.0f));
		pHandle2->m_nHandleAxis = 2;
		m_aInstHandleDataArray.Add(pHandle2);

		TInstHandleDataPosition* pHandle3 = new TInstHandleDataPosition(TVector(0.0f, 0.0f, m_pBound->GetWidth() * 0.5f));
		pHandle3->m_nHandleAxis = 4;
		m_aInstHandleDataArray.Add(pHandle3);
	}
	break;
	}
}
// Resizes the bound and its outline after a handle was dragged. No dimension can go below 1 unit.
bool TInstRenderDataBoundHandler::OnHandleUpdate(TInstHandleData* pInstHandleData) // FUNCTION: SHH 0x10e11410
{
	switch (m_pBound->GetBoundType())
	{
	case 1:
	{
		TInstRenderDataCylinder* pCylinder = rtti_cast<TInstRenderDataCylinder>(m_aInstRenderDataArray[0]);
		switch (pInstHandleData->m_nHandleAxis)
		{
		case 1:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetRadius(MathRange(1.0f, pPos->m_vPosition.Length(), 1e19f));
			pCylinder->radius = m_pBound->GetRadius();
		}
		break;
		case 2:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetHeight(MathRange(1.0f, pPos->m_vPosition.y, 1e38f));
			pCylinder->v2.y = m_pBound->GetHeight();
		}
		break;
		}
	}
	break;
	case 0:
	{
		TInstRenderDataSphere* pSphere = rtti_cast<TInstRenderDataSphere>(m_aInstRenderDataArray[0]);
		TInstHandleDataPosition* pPosition = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
		m_pBound->SetRadius(MathRange(1.0f, pPosition->m_vPosition.Length(), 1e19f));
		pSphere->radius = m_pBound->GetRadius();
	}
	break;
	case 2:
	{
		TInstRenderDataBox* pBox = rtti_cast<TInstRenderDataBox>(m_aInstRenderDataArray[0]);
		switch (pInstHandleData->m_nHandleAxis)
		{
		case 1:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetDepth(MathRange(1.0f, pPos->m_vPosition.x * 2.0f, 1e38f));
			pBox->vSize.x = m_pBound->GetDepth();
		}
		break;
		case 2:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetHeight(MathRange(1.0f, pPos->m_vPosition.y, 1e38f));
			pBox->vSize.y = m_pBound->GetHeight();
		}
		break;
		case 4:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetWidth(MathRange(1.0f, pPos->m_vPosition.z * 2.0f, 1e38f));
			pBox->vSize.z = m_pBound->GetWidth();
		}
		break;
		}
	}
	break;
	}
	return true;
}
// Returns the bound's position, which is the middle of the base for a box or cylinder.
TVector IBound::GetBottom() // FUNCTION: SHH 0x10e11b50
{
	return Mtx_GetPosition();
}
// Returns the point half the bound's height above its position, along the local up axis.
TVector IBound::GetCenter() // FUNCTION: SHH 0x10e11b90
{
	return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHalfHeight;
}
// Returns the point at the bound's full height above its position, along the local up axis.
TVector IBound::GetTop() // FUNCTION: SHH 0x10e11be0
{
	return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHeight;
}
// Returns the middle of the face on the local -X side, half the depth from the centre.
TVector IBound::GetLeft() // FUNCTION: SHH 0x10e11c30
{
	return Mtx_GetPosition() + Mtx_GetWorld().rx * -m_BoundHalfDepth + Mtx_GetWorld().ry * m_BoundHalfHeight;
}
// Returns the middle of the face on the local +X side, half the depth from the centre.
TVector IBound::GetRight() // FUNCTION: SHH 0x10e11cc0
{
	return Mtx_GetPosition() + Mtx_GetWorld().rx * m_BoundHalfDepth + Mtx_GetWorld().ry * m_BoundHalfHeight;
}
// Returns the middle of the face on the local +Z side, half the width from the centre.
TVector IBound::GetFront() // FUNCTION: SHH 0x10e11d40
{
	return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHalfHeight + Mtx_GetWorld().rz * m_BoundHalfWidth;
}
// Returns the middle of the face on the local -Z side, half the width from the centre.
TVector IBound::GetBack() // FUNCTION: SHH 0x10e11dd0
{
	return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHalfHeight + Mtx_GetWorld().rz * -m_BoundHalfWidth;
}
// Starts as an untriggered box of 64 units on each side.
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
// Adds the resizable shape, a +Z arrow and a magenta link to each object it triggers to the editor view.
void ISpecialTriggerBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e11f30
{
	dList.Add(new TInstRenderDataBoundHandlerSpecial(this));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	Parent::SlayEd_QueryDrawInfo(dList);
	for (int i = 0, len = m_dObjects.Length(); i < len; ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dObjects[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
}
// Returns the name of the editor icon, the same one as for a plain bound.
const char* ISpecialTriggerBound::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e122a0
{
	return "bound";
}
// Exposes the shape, its dimensions and the list of objects to trigger to the editor.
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
// Creates the touch volume; a cylinder is set upright first. Fails if every size of the shape is 0 or less.
bool ISpecialTriggerBound::Init() // FUNCTION: SHH 0x10e12490
{
	if (!IObject::Init())
		return false;

	if (m_BoundType == 1)
	{
		TMatrix4 mtx = Mtx_GetWorld();
		mtx.ry.Set(0.0f, 1.0f, 0.0f);
		mtx.rx = mtx.ry % mtx.rz;
		mtx.rx.Normalize();
		mtx.rz = mtx.rx % mtx.ry;
		Mtx_SetWorld(mtx, true);
	}

	physics::InitPhysics(this, physics::TObjectParams());
	physics::TPhantomProps PhantomProps(PHYSICS_CLASS_ALL_CHARACTERS_TRIGGER);

	switch (m_BoundType)
	{
	case 1:
		if (m_BoundHeight <= 0.0 && m_BoundRadius <= 0.0)
		{
			Warning(WARNING_LevelDesign, TString("Object %s has collision with a height, and radius less than or equal to 0. This is invalid.", *m_instanceName.ToString()));
			return false;
		}
		physics::collision::CreatePhantom(this, PhantomProps, physics::CreateShape(physics::TCylinderProps(m_BoundRadius, m_BoundHeight)));
		break;
	case 0:
		if (m_BoundRadius <= 0.0)
		{
			Warning(WARNING_LevelDesign, TString("Object %s has collision with a radius less than or equal to 0. This is invalid.", *m_instanceName.ToString()));
			return false;
		}
		PhantomProps.m_offset.y += m_BoundRadius;
		physics::collision::CreatePhantom(this, PhantomProps, physics::CreateShape(physics::TSphereProps(m_BoundRadius)));
		break;
	case 2:
		if (m_BoundHeight <= 0.0 && m_BoundWidth <= 0.0 && m_BoundDepth <= 0.0)
		{
			Warning(WARNING_LevelDesign, TString("Object %s has collision with a height, width, and depth less than or equal to 0. This is invalid.", *m_instanceName.ToString()));
			return false;
		}
		PhantomProps.m_offset.y = m_BoundHeight * 0.5;
		physics::collision::CreatePhantom(this, PhantomProps, physics::CreateShape(physics::TBoxProps(TVector(m_BoundDepth * 0.5, m_BoundHeight * 0.5, m_BoundWidth * 0.5))));
		break;
	}

	return true;
}
// Waits until the player is no longer grappling, then triggers the linked objects and stops ticking.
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
// Triggers the linked objects on the player's first touch only. During a grapple, Tick does it afterwards.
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
// Builds the editor outline and a drag handle for each dimension of the trigger's shape.
TInstRenderDataBoundHandlerSpecial::TInstRenderDataBoundHandlerSpecial(ISpecialTriggerBound* pBound) // FUNCTION: SHH 0x10e13010
{
	m_pBound = pBound;

	switch (m_pBound->GetBoundType())
	{
	case 1:
	{
		TInstRenderDataCylinder* pCylinder = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_pBound->GetHeight(), 0.0f), m_pBound->GetRadius(), 4, false);
		pCylinder->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pCylinder);

		TInstHandleDataPosition* pHandle1 = new TInstHandleDataPosition(TVector(m_pBound->GetRadius(), 0.0f, 0.0f));
		pHandle1->m_nHandleAxis = 1;
		m_aInstHandleDataArray.Add(pHandle1);

		TInstHandleDataPosition* pHandle2 = new TInstHandleDataPosition(TVector(0.0f, m_pBound->GetHeight(), 0.0f));
		pHandle2->m_nHandleAxis = 2;
		m_aInstHandleDataArray.Add(pHandle2);
	}
	break;
	case 0:
	{
		TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_pBound->GetRadius());
		pSphere->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pSphere);

		TInstHandleDataPosition* pHandle1 = new TInstHandleDataPosition(TVector(m_pBound->GetRadius(), 0.0f, 0.0f));
		pHandle1->m_nHandleAxis = 1;
		m_aInstHandleDataArray.Add(pHandle1);
	}
	break;
	case 2:
	{
		TInstRenderDataBox* pBox = new TInstRenderDataBox(TVector(m_pBound->GetDepth(), m_pBound->GetHeight(), m_pBound->GetWidth()), false, TVector(0.0f, 0.0f, 0.0f));
		pBox->originaAtBase = true;
		pBox->m_nFilter = RENDER_BOUND;
		m_aInstRenderDataArray.Add(pBox);

		TInstHandleDataPosition* pHandle1 = new TInstHandleDataPosition(TVector(m_pBound->GetDepth() * 0.5f, 0.0f, 0.0f));
		pHandle1->m_nHandleAxis = 1;
		m_aInstHandleDataArray.Add(pHandle1);

		TInstHandleDataPosition* pHandle2 = new TInstHandleDataPosition(TVector(0.0f, m_pBound->GetHeight(), 0.0f));
		pHandle2->m_nHandleAxis = 2;
		m_aInstHandleDataArray.Add(pHandle2);

		TInstHandleDataPosition* pHandle3 = new TInstHandleDataPosition(TVector(0.0f, 0.0f, m_pBound->GetWidth() * 0.5f));
		pHandle3->m_nHandleAxis = 4;
		m_aInstHandleDataArray.Add(pHandle3);
	}
	break;
	}
}
// Resizes the trigger and its outline after a handle was dragged, to at least 1 unit in each dimension.
bool TInstRenderDataBoundHandlerSpecial::OnHandleUpdate(TInstHandleData* pInstHandleData) // FUNCTION: SHH 0x10e13e30
{
	switch (m_pBound->GetBoundType())
	{
	case 1:
	{
		TInstRenderDataCylinder* pCylinder = rtti_cast<TInstRenderDataCylinder>(m_aInstRenderDataArray[0]);
		switch (pInstHandleData->m_nHandleAxis)
		{
		case 1:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetRadius(MathRange(1.0f, pPos->m_vPosition.Length(), 1e19f));
			pCylinder->radius = m_pBound->GetRadius();
		}
		break;
		case 2:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetHeight(MathRange(1.0f, pPos->m_vPosition.y, 1e38f));
			pCylinder->v2.y = m_pBound->GetHeight();
		}
		break;
		}
	}
	break;
	case 0:
	{
		TInstRenderDataSphere* pSphere = rtti_cast<TInstRenderDataSphere>(m_aInstRenderDataArray[0]);
		TInstHandleDataPosition* pPosition = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
		m_pBound->SetRadius(MathRange(1.0f, pPosition->m_vPosition.Length(), 1e19f));
		pSphere->radius = m_pBound->GetRadius();
	}
	break;
	case 2:
	{
		TInstRenderDataBox* pBox = rtti_cast<TInstRenderDataBox>(m_aInstRenderDataArray[0]);
		switch (pInstHandleData->m_nHandleAxis)
		{
		case 1:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetDepth(MathRange(1.0f, pPos->m_vPosition.x * 2.0f, 1e38f));
			pBox->vSize.x = m_pBound->GetDepth();
		}
		break;
		case 2:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetHeight(MathRange(1.0f, pPos->m_vPosition.y, 1e38f));
			pBox->vSize.y = m_pBound->GetHeight();
		}
		break;
		case 4:
		{
			TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_pBound->SetWidth(MathRange(1.0f, pPos->m_vPosition.z * 2.0f, 1e38f));
			pBox->vSize.z = m_pBound->GetWidth();
		}
		break;
		}
	}
	break;
	}
	return true;
}

// Header and compiler-generated functions owned by this object:
// FUNCTION: SHH 0x10e15dd0 ??_GTInstRenderDataBoundHandler@@UAEPAXI@Z
// FUNCTION: SHH 0x10e15fc0 ??_GTInstRenderDataBoundHandlerSpecial@@UAEPAXI@Z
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
