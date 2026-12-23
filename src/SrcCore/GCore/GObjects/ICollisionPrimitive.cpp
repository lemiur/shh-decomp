#include "ICollisionPrimitive.h"
#include "InstanceManager.h"
#include "GWatchState.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/StdGlobal/EGlobalPhysicsClasses.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "StdArchive.h"
#include "StdMathMatrix.h"
#include "../../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../GHavokPhysics/HavokCharacterProxyApi.h"
#include "GO.h"
#include "../../GHavokPhysics/HavokShapes.h"


INSTANCE_IMPLEMENT(ICollisionPrimitive, IEntity) // FUNCTION: SHH 0x10280110 // FUNCTION: SHH 0x10280120 // FUNCTION: SHH 0x10280130 // FUNCTION: SHH 0x10280140 // FUNCTION: SHH 0x10280150





































// Starts as an invulnerable box, 64 units on each side, in the scene collision class with the "Default" surface
// material. The radius of 16 only matters if the shape is changed to a sphere or cylinder.
ICollisionPrimitive::ICollisionPrimitive() // FUNCTION: SHH 0x10280190
	: m_Invulnerable(true)
	, m_BoundRadius(16.0f)
	, m_BoundWidth(64.0f)
	, m_BoundDepth(64.0f)
	, m_BoundHeight(64.0f)
	, m_BoundType(BOUND_TYPE_CYLINDER)
	, m_MyClassName(g_CollisionFilterMapName[PHYSICS_CLASS_SCENE])
	, m_MyClass(PHYSICS_CLASS_SCENE)
	, m_SurfaceMaterialName("Default")
	, m_pSurfaceMaterial(0)
{
	managerFlags |= MANAGERFLAG_UNK40;
	managerFlags |= MANAGERFLAG_UNK80;
}



// Names the icon that marks a collision primitive in the editor.
const char* ICollisionPrimitive::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x102802f0
{
	return "CollisionPrimitive";
}




// Adds the shape's outline and its drag handles to the editor view.
void ICollisionPrimitive::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10280300
{
	dList.Add(new TCollisionPrimitiveShapeHandler(this));

	IEntity::SlayEd_QueryDrawInfo(dList);
}




// Exposes the shape and its size, the collision filter, the surface material, invulnerability and the objects
// to trigger. "Width" edits the depth member and "Depth" edits the width member.
void ICollisionPrimitive::Prop_Serialize() // FUNCTION: SHH 0x102803a0
{
	IObject::Prop_Serialize();

	TScriptDef* pSD = GetClassScriptDef();

	pSD->Prop_AddBool("Is Invulnerable", m_Invulnerable, 0)->SetHelpText("If TRUE it will not take any damage");





























	TArray<const char*> BoundsType;
	BoundsType.Add("Sphere");
	BoundsType.Add("Cylinder");
	BoundsType.Add("Box");

	pSD->Prop_AddDrp("Primitive", reinterpret_cast<unsigned int&>(m_BoundType), 0, BoundsType)->nSlayEdPropType = 2;




	pSD->Prop_AddFlt("Radius", m_BoundRadius, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Width", m_BoundDepth, 0, -1e38f, 1e38f)->nSlayEdPropType = 2; // R36: retail binds Width to m_BoundDepth and Depth to m_BoundWidth.
	pSD->Prop_AddFlt("Height", m_BoundHeight, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pSD->Prop_AddFlt("Depth", m_BoundWidth, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;

















	pSD->Prop_AddDrpStr("Collision Filter Name", m_MyClassName, 0, g_CollisionFilterMapName, PHYSICS_CLASS_MAX)->SetHelpText("Refer to the wiki page http://wiki/index.php/CollisionFilters for info.");
	if (TGO::RunningEditor())
	{
		TSurfaceEdgePropertyManager* pSurfaceManager = TSurfaceEdgePropertyManager::GetToolInstance();
		pSD->Prop_AddDrpStr("Collision Material Name", m_SurfaceMaterialName, 0, pSurfaceManager->unk54);
	}
	else
		pSD->Prop_AddStr("Collision Material Name", m_SurfaceMaterialName, 0);
	pSD->Prop_AddInstPtr("Trigger When Hit", m_pTriggerWhenHit, 0);
	pSD->Prop_AddInstPtr("Trigger When Take Damage", m_pTriggerWhenTakeDamage, 0);
	pSD->Prop_AddInstPtr("Trigger When Die", m_pTriggerWhenDie, 0);
}


// Saves or restores the world transform. Init raises a sphere by its radius and a box by half its height, so
// saving takes that offset off again. Returns false if the archive reports an error.
bool ICollisionPrimitive::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10280670
{
	IEntity::SerializePersistentData(aArchive);

	if (aArchive.IsReading())
	{
		TMatrix4 matrix;
		matrix.Serialize(aArchive);
		Mtx_SetWorld(matrix, true);
	}
	else
	{
		TMatrix4 matrix(Mtx_GetWorld());

		switch (m_BoundType)
		{
		case BOUND_TYPE_SPHERE:
			matrix.rl.y -= m_BoundRadius;
			break;

		case BOUND_TYPE_CYLINDER:
			matrix.rl.y -= m_BoundHeight * 0.5f;
			break;
		}

		matrix.Serialize(aArchive);
	}

	return aArchive.errorMessage == 0;
}
bool ICollisionPrimitive::Init() // FUNCTION: SHH 0x10280780
{
	if (!IObject::Init())
		return false;

	physics::InitPhysics(this, physics::TObjectParams());

	physics::TRigidBodyProps props;

	TSurfaceEdgePropertyManager* pSurfaceManager = TSurfaceEdgePropertyManager::GetInstance();
	m_pSurfaceMaterial = pSurfaceManager->Find(TIDString(m_SurfaceMaterialName));
	m_MyClass = (PHYSICS_CLASS)GetCollisionFilterIndex(m_MyClassName.GetBufPtr());
	props.m_myClass = m_MyClass;

	if (Hier_GetParent())
		props.m_motionType = physics::TRigidBodyProps::Keyframed;
	else
		props.m_motionType = physics::TRigidBodyProps::Fixed;

	switch (m_BoundType)
	{
	case 1:
		{
			TMatrix4 mtx(Mtx_GetWorld());
			mtx.ry.Set(0.0f, 1.0f, 0.0f);
			mtx.rx = mtx.ry % mtx.rz;
			mtx.rx.Normalize();
			mtx.rz = mtx.rx % mtx.ry;
			Mtx_SetWorld(mtx, true);

			if (m_BoundHeight <= 0.0f && m_BoundRadius <= 0.0f)
			{
				Warning(WARNING_LevelDesign, TString("Object %s has collision with a height, and radius less than or equal to 0. This is invalid.", m_instanceName.ToString().GetBufPtr()));
				return false;
			}
			physics::collision::CreateRigidBody(this, props, physics::CreateShape(physics::TCylinderProps(m_BoundRadius, m_BoundHeight)));
		}
		break;

	case 0:
		{
			if (m_BoundRadius <= 0.0f)
			{
				Warning(WARNING_LevelDesign, TString("Object %s has collision with a radius less than or equal to 0. This is invalid.", m_instanceName.ToString().GetBufPtr()));
				return false;
			}
			TMatrix4 mtx(Mtx_GetWorld());
			mtx.rl.y += m_BoundRadius;
			Mtx_SetWorld(mtx, true);

			physics::collision::CreateRigidBody(this, props, physics::CreateShape(physics::TSphereProps(m_BoundRadius)));
		}
		break;

	case 2:
		{
			if (m_BoundHeight <= 0.0f && m_BoundWidth <= 0.0f && m_BoundDepth <= 0.0f)
			{
				Warning(WARNING_LevelDesign, TString("Object %s has collision with a height, width, and depth less than or equal to 0. This is invalid.", m_instanceName.ToString().GetBufPtr()));
				return false;
			}
			TMatrix4 mtx(Mtx_GetWorld());
			mtx.rl.y += m_BoundHeight * 0.5f;
			Mtx_SetWorld(mtx, true);

			physics::collision::CreateRigidBody(this, props, physics::CreateShape(physics::TBoxProps(TVector(m_BoundDepth * 0.5f, m_BoundHeight * 0.5f, m_BoundWidth * 0.5f))));
		}
		break;

	default:
		Warning(WARNING_LevelDesign, TString("ICollisionPrimitive: Unknown primitive type for %s id %d", m_instanceName.ToString().GetBufPtr(), GetID()));
		return false;
	}

	return true;
}
// Hides the primitive and turns off all its collision.
void ICollisionPrimitive::Ghost() // FUNCTION: SHH 0x102814c0
{
	IEntity::Ghost();
	if (m_physicsRep)
	{
		GetPhysics()->EnableAllCollision(false);
	}
}




// Brings the primitive back and turns its collision on again.
void ICollisionPrimitive::UnGhost() // FUNCTION: SHH 0x10281500
{
	IEntity::UnGhost();
	if (m_physicsRep)
	{
		GetPhysics()->EnableAllCollision(true);
	}
}




// Fires the "Trigger When Hit" object each time something bumps into the primitive.
void ICollisionPrimitive::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10281540
{
	IEntity::Event_Bump(params, output);

	if (m_pTriggerWhenHit)
		SendTrigger(m_pTriggerWhenHit, false);
}


// Leaves the health unchanged if the primitive is invulnerable. Otherwise damage fires the hit trigger, and
// running out of health also fires the death trigger, but only if a hit trigger is set. The separate "Trigger
// When Take Damage" object is never used.
void ICollisionPrimitive::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x102815a0
{


	if (m_Invulnerable)
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
	}
	else
	{
		if (params.m_pDamage->damage > 0.0)
		{
			if (m_pTriggerWhenHit)
				SendTrigger(m_pTriggerWhenHit, false);

			if (params.m_healthAfter->current <= 0.0)
			{
				if (m_pTriggerWhenHit) // R36: the original tests the hit trigger before sending the death trigger.
					SendTrigger(m_pTriggerWhenDie, false);
			}
		}
	}
}




// Lists the physics class, the surface material, and whether the rigid body is active and its shape type. The
// class is shown in red, with the actual one beside it, if the body ended up in a different class.
bool ICollisionPrimitive::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x102816c0
{
	IObject::GetDebugWatchInfo(dList, mode, worldOrigin);

	if (GetPhysics())
	{
		TArray<physics::TRigidBody*>& dRigidBodyList = GetPhysics()->GetRigidBodies();

		bool PrintDefaultPhysClass = true;

		if (!dRigidBodyList.IsEmpty())
		{
			PHYSICS_CLASS ActualPhysClass = (PHYSICS_CLASS)dRigidBodyList[0]->GetActualPhysClass();
			if (ActualPhysClass != m_MyClass)
			{
				dList.Add(TWatchText(TString("Physics Class = %s Actual = %s", GetCollisionFilterMapName(m_MyClass), GetCollisionFilterMapName(ActualPhysClass)), TColor(0xffff0000)));
				PrintDefaultPhysClass = false;
			}
		}

		if (PrintDefaultPhysClass)
		{
			dList.Add(TWatchText(TString("Physics Class = %s", GetCollisionFilterMapName(m_MyClass)), TColor(0xffffffff)));
		}

		dList.Add(TWatchText(TString("Material = %s", m_SurfaceMaterialName.GetBufPtr()), TColor(0xffffffff)));

		if (!dRigidBodyList.IsEmpty())
		{
			if (dRigidBodyList[0]->GetRigidBody()->isActive())
			{
				TWatchText aText;
				aText.color.a = 255;
				aText.color.r = 255;
				aText.color.g = 85;
				aText.color.b = 85;
				aText.string.Set("Collision = Active   Shape = %s", hkGetShapeTypeName(dRigidBodyList[0]->GetRigidBody()->getCollidable()->getShape()->getType()));
				dList.Add(aText);
			}
			else
			{
				TWatchText aText;
				aText.color.a = 255;
				aText.color.r = 85;
				aText.color.g = 255;
				aText.color.b = 85;
				aText.string.Set("Collision = Inactive   Shape = %s", hkGetShapeTypeName(dRigidBodyList[0]->GetRigidBody()->getCollidable()->getShape()->getType()));
				dList.Add(aText);
			}
		}
	}

	return true;
}

// FUNCTION: SHH 0x10283b80 ?GetTypeInfo@ICollisionPrimitive@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10283bb0 ?IsTypeOf@ICollisionPrimitive@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10283c40 ?GetParentTypeInfo@ICollisionPrimitive@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10283c70 ?GetTypeName@ICollisionPrimitive@@UAEPBDXZ
// FUNCTION: SHH 0x10283c90 ?IsEditorType@ICollisionPrimitive@@UBE_NXZ
// FUNCTION: SHH 0x10283ca0 ??_EICollisionPrimitive@@UAEPAXI@Z



struct TWatchText;

// FUNCTION: SHH 0x10283d40 ??1TWatchText@@QAE@XZ
// FUNCTION: SHH 0x10284030 ?Expand@?$TArray@UTWatchText@@@@AAEXH@Z
// FUNCTION: SHH 0x102842c0 ?Allocate@?$TArray@UTWatchText@@@@CAPAUTWatchText@@H@Z
// FUNCTION: SHH 0x10284310 ??$UninitializedCopy@PAUTWatchText@@PAU1@@opt@@YAXPAUTWatchText@@00@Z
// FUNCTION: SHH 0x102843f0 ?Erase@?$TArray@UTWatchText@@@@QAEXPAUTWatchText@@0@Z
// FUNCTION: SHH 0x102844e0 ??$MoveOpt@PAUTWatchText@@PAU1@@detail@opt@@YAXPAUTWatchText@@00U?$IsPODTag@$0A@@01@@Z





// FUNCTION: SHH 0x10283e00 ?Add@?$TArray@UTWatchText@@@@QAEHABUTWatchText@@@Z

// FUNCTION: SHH 0x102840d0 ?MoveToNewBuffer@?$TArray@UTWatchText@@@@AAEXXZ

// FUNCTION: SHH 0x10284150 ?SetAllocLength@?$TArray@UTWatchText@@@@QAEXH@Z


// FUNCTION: SHH 0x102845d0 ?CreateInstance@?$TScriptDefTemplate@UICollisionPrimitive@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10284750 ?GetTypeInfo@?$TScriptDefTemplate@UICollisionPrimitive@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10284780 ?CreateDefaultInstance@?$TScriptDefTemplate@UICollisionPrimitive@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10284920 ??_G?$TScriptDefTemplate@UICollisionPrimitive@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10283d60 ??0TInstHandleData@@QAE@XZ
// FUNCTION: SHH 0x10283dc0 ??_GTCollisionPrimitiveShapeHandler@@UAEPAXI@Z
// Builds the editor outline of the primitive's shape, with one drag handle for each of its dimensions.
TCollisionPrimitiveShapeHandler::TCollisionPrimitiveShapeHandler(ICollisionPrimitive* pBound) // FUNCTION: SHH 0x10281b30
{
	m_pBound = pBound;

	switch (m_pBound->GetBoundType())
	{
	case 1:
		{
			TInstRenderDataCylinder* pCylinder = new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, m_pBound->GetHeight(), 0.0f), m_pBound->GetRadius(), 4, false);
			pCylinder->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pCylinder);

			TInstHandleDataPosition* pHandle = new TInstHandleDataPosition(TVector(m_pBound->GetRadius(), 0.0f, 0.0f));
			pHandle->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle);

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

			TInstHandleDataPosition* pHandle = new TInstHandleDataPosition(TVector(m_pBound->GetRadius(), 0.0f, 0.0f));
			pHandle->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle);
		}
		break;

	case 2:
		{
			TInstRenderDataBox* pBox = new TInstRenderDataBox(TVector(m_pBound->GetDepth(), m_pBound->GetHeight(), m_pBound->GetWidth()), false, TVector(0.0f, 0.0f, 0.0f));
			pBox->originaAtBase = true;
			pBox->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pBox);

			TInstHandleDataPosition* pHandle = new TInstHandleDataPosition(TVector(m_pBound->GetDepth() * 0.5f, 0.0f, 0.0f));
			pHandle->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle);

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
// Resizes the primitive and its outline as a designer drags a handle. No dimension goes below 1 unit.
bool TCollisionPrimitiveShapeHandler::OnHandleUpdate(TInstHandleData* pInstHandleData) // FUNCTION: SHH 0x10282950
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
