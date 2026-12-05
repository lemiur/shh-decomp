#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "StdSequenceOptimizers.hpp"
#include "IDynamicMesh.h"
#undef PlaySound
#include "ICollisionSoundManager.h"
#include "InstanceManager.h"
#include "../../GMesh/GMMesh.h"
#include "../THavokRagdollManager.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "GO.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "TNavMeshOccupier.h"
#include "GPhysicsInterface.h"
#include "../../GHavokPhysics/HavokRigidBodyApi.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "StdMemory.h"

INSTANCE_IMPLEMENT(IDynamicMesh, IMesh) // FUNCTION: SHH 0x10298970 // FUNCTION: SHH 0x10298980 // FUNCTION: SHH 0x10298990 // FUNCTION: SHH 0x102989a0 // FUNCTION: SHH 0x102989b0
INSTANCE_IMPLEMENT(IRagdollAttachment, IEntity) // FUNCTION: SHH 0x10299610 // FUNCTION: SHH 0x10299620 // FUNCTION: SHH 0x10299630 // FUNCTION: SHH 0x10299640 // FUNCTION: SHH 0x10299650

IDynamicMesh::IDynamicMesh() // FUNCTION: SHH 0x102989f0
	: m_fLastImpactStimulus(0.0f)
	, m_fDeactivateTimer(-1.0f)
	, m_bStartRagdoll(false)
{
	managerFlags |= 0x40;
	Sleep_Allow(true);
	mesh.m_file.SetPath("");
	m_overridePhysicsProps = false;
	m_physicsProps.m_options |= physics::TRigidBodyData::CalculateMass;
	m_physicsProps.m_angularDamping = 0.3f;
	m_myClass = PHYSICS_CLASS_DYNAMIC;
}

void IDynamicMesh::Prop_Serialize() // FUNCTION: SHH 0x10298b00
{
	IMesh::Prop_Serialize();
	GetClassScriptDef()->Prop_AddStr("CollisionSoundEntry", m_collisionSoundEntry, 0);
	GetClassScriptDef()->Prop_AddBool("StartRagdoll", m_bStartRagdoll, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Attachment Point", m_dAttachmentPoints, 256, 2);
}

void IDynamicMesh::PreCache() // FUNCTION: SHH 0x10298b90
{
	IMesh::PreCache();
	if (!m_collisionSoundEntry.IsEmpty())
		static_cast<ICollisionSoundManager*>(ICollisionSoundManager::GetSingleton())->PreCacheSoundEntry(m_collisionSoundEntry);
}

bool IDynamicMesh::Init() // FUNCTION: SHH 0x10298c00
{
	memory::TScopeMemTracker memTracker("DynamicMesh", MEMORYGROUP_ENVIRONMENT_ART);
	physics::SetAllocationMark(8);
	if (!IMesh::Init())
	{
		physics::ClearAllocationMark();
		return false;
	}

	if (m_pNavMeshBlocker)
	{
		m_pNavMeshBlocker->UpdateOnce();
		m_pNavMeshBlocker->UpdateOn();
	}

	if (!Breakable() && (managerFlags & 0x200))
		SetManagerFlags(managerFlags & ~0x200);

	if ((m_bStartRagdoll || m_dAttachmentPoints.Length() > 0) && m_pMesh->GetRagdollMgr() && m_pMesh->GetRagdollMgr()->HasRagdoll())
	{
		SetManagerFlags(managerFlags | 8);
		if (m_dAttachmentPoints.Length() > 0 && m_dAttachmentPoints[0])
		{
			const TMatrix4& mtx = m_dAttachmentPoints[0]->Mtx_GetWorld();
			Mtx_SetWorld(mtx, true);
			SetTranslationOfFrozenRagdollBone(m_dAttachmentPoints[0]->m_idsBoneName, mtx, false);
		}
		physics::sim::SetupRagdoll(this);
		physics::sim::StartRagdoll(this, 0.0f);
		m_pMesh->m_validBoneanimState = true;
	}

	physics::ClearAllocationMark();
	return true;
}

void IDynamicMesh::Event_Bump(const TEventParams_Bump& bump, TEventOutput_Bump& output) // FUNCTION: SHH 0x10298e80
{
	if (!m_collisionSoundEntry.IsEmpty())
	{
		bool bMoving = false; // unused in retail
		const TArray<physics::TRigidBody*> dBodies = m_physicsRep->GetRigidBodies();
		for (unsigned int iBody = 0; iBody < dBodies.Length(); ++iBody)
		{
			if (dBodies[iBody]->GetLinearVelocity().LengthSquared() > 16.0)
			{
				static_cast<ICollisionSoundManager*>(ICollisionSoundManager::GetSingleton())->PlaySound(GetID(), bump, m_collisionSoundEntry);
				if (bump.m_otherRep->GetOwner() == TGO::GetPlayer())
					m_fDeactivateTimer = 15.0f;
				if (m_fLastImpactStimulus == 0.0 || TGO::GetTotalElapsedGameTime() - m_fLastImpactStimulus > 3.0)
				{
					TGO::MakeNoise(this, Mtx_GetWorld().GetTranslation(), 100.0f, STIMTYPE_ObjectImpactSound, 0);
					m_fLastImpactStimulus = TGO::GetTotalElapsedGameTime();
				}
				break;
			}
		}
	}
}

void IDynamicMesh::Ghost() // FUNCTION: SHH 0x102990d0
{
	IMesh::Ghost();

	if (m_pMesh && m_pMesh->m_pModel.IsPtrValid())
	{
		if (GetPhysics())
			GetPhysics()->EnableAllCollision(false);

		m_pMesh->m_pModel->SetVisible(false);
	}
}

void IDynamicMesh::UnGhost() // FUNCTION: SHH 0x102991b0
{
	IMesh::UnGhost();

	if (m_pMesh && m_pMesh->m_pModel.IsPtrValid())
	{
		if (GetPhysics())
			GetPhysics()->EnableAllCollision(true);

		m_pMesh->m_pModel->SetVisible(true);
	}
}

void IDynamicMesh::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10299290
{
	IMesh::Tick(params);

	if (m_fDeactivateTimer > 0.0)
	{
		m_fDeactivateTimer -= params.elapsed;
		if (m_fDeactivateTimer < 0.0)
		{
			m_physicsRep->DeactivateRigidBodies();
			Event_DeactivatedByPhysics();
		}
	}
}

void IDynamicMesh::Event_ActivatedByPhysics() // FUNCTION: SHH 0x10299320
{
	IMesh::Event_ActivatedByPhysics();
	SetManagerFlags(managerFlags | 8);
}

void IDynamicMesh::Event_DeactivatedByPhysics() // FUNCTION: SHH 0x10299350
{
	IMesh::Event_DeactivatedByPhysics();
	if (!m_bStartRagdoll)
	{
		SetManagerFlags(managerFlags & ~8);
	}
}

bool IDynamicMesh::FreezeTranslationOnRagdollBone(const TIDString& boneName) // FUNCTION: SHH 0x10299390
{
	if (m_pMesh && m_pMesh->GetRagdollMgr())
		return m_pMesh->GetRagdollMgr()->FreezeTranslationOfRagdollBone(boneName);
	return false;
}

void IDynamicMesh::SetTranslationOfFrozenRagdollBone(const TIDString& boneName, const TMatrix4& modelToWorld, bool bZeroVelocities) // FUNCTION: SHH 0x102993f0
{
	if (m_pMesh && m_pMesh->GetRagdollMgr())
	{
		m_pMesh->GetRagdollMgr()->SetTranslationOfFrozenRagdollBone(boneName, modelToWorld, bZeroVelocities);
		Mtx_SetWorld(modelToWorld, true);
	}
}

bool IDynamicMesh::UnFreezeTranslationOnRagdollBone(const TIDString& boneName) // FUNCTION: SHH 0x10299470
{
	if (m_pMesh && m_pMesh->GetRagdollMgr())
		return m_pMesh->GetRagdollMgr()->UnfreezeTranslationOfRagdollBone(boneName);
	return false;
}

void IDynamicMesh::GetRagdollBoneNames(TArray<TIDString>& dBonenames) // FUNCTION: SHH 0x102994d0
{
	if (m_pMesh && m_pMesh->GetRagdollMgr())
	{
		m_pMesh->GetRagdollMgr()->GetRagdollBoneNames(dBonenames);
	}
}

void IDynamicMesh::AddAttachmentPoint(IInstancePtr<IRagdollAttachment> pAttachment) // FUNCTION: SHH 0x10299530
{
	m_dAttachmentPoints.AddUnique(pAttachment);
}

void IDynamicMesh::RemoveAttachmentPoint(IInstancePtr<IRagdollAttachment> pAttachment) // FUNCTION: SHH 0x102995b0
{
	m_dAttachmentPoints.RemoveItem(pAttachment);
}

void IRagdollAttachment::Prop_Serialize() // FUNCTION: SHH 0x10299690
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtr("Linked Ragdoll Mesh", m_pDynamicMesh, 0)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddIDStr("Bone Name", m_idsBoneName, 0);
}

void IRagdollAttachment::InitInLevel() // FUNCTION: SHH 0x102996f0
{
	if (!m_pDynamicMesh)
	{
		Warning(WARNING_LevelDesign, TErrorString("IRagdollAttachment is not linked to a mesh"));
		TGO::Object_Delete(this);
	}
	else
	{
		FreezeRagdollBone();
		IObject::InitInLevel();
	}
}

























void IRagdollAttachment::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x102997d0
{
	if (!TGO::RunningEditor())
	{
		ASSERT(m_pDynamicMesh);
		m_pDynamicMesh->SetTranslationOfFrozenRagdollBone(m_idsBoneName, input, false);
	}
	IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
}

void IRagdollAttachment::Trigger() // FUNCTION: SHH 0x10299870
{
	UnfreezeRagdollBone();
	IObject::Trigger();
}

void IRagdollAttachment::UnTrigger() // FUNCTION: SHH 0x10299890
{
	IObject::UnTrigger();
}

bool IRagdollAttachment::FreezeRagdollBone() // FUNCTION: SHH 0x102998b0
{
	m_pDynamicMesh->Mtx_SetWorld(Mtx_GetWorld(), true);
	if (!m_pDynamicMesh->FreezeTranslationOnRagdollBone(m_idsBoneName))
	{
		Warning(WARNING_LevelDesign, TErrorString("IRagdollAttachment does not have a valid bone name"));
		return false;
	}
	m_pDynamicMesh->SetTranslationOfFrozenRagdollBone(m_idsBoneName, Mtx_GetWorld(), false);
	return true;
}

bool IRagdollAttachment::UnfreezeRagdollBone() // FUNCTION: SHH 0x102999e0
{
	IDynamicMesh* pDynamicMesh = m_pDynamicMesh;
	return pDynamicMesh->UnFreezeTranslationOnRagdollBone(m_idsBoneName);
}

void IRagdollAttachment::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10299a20
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	if (unk254 == m_pDynamicMesh)
	{
		return;
	}
	if (unk254)
	{
		unk254->RemoveAttachmentPoint(this);
	}
	if (m_pDynamicMesh)
	{
		m_pDynamicMesh->AddAttachmentPoint(this);
	}
	unk254 = m_pDynamicMesh;
}

// FUNCTION: SHH 0x1029a040 ?GetRenderPosition@IMesh@@UBEABUTMatrix4@@XZ
// FUNCTION: SHH 0x1029a060 ?GetAlphaFadeConvergenceFactor@IMesh@@MAEMXZ
// FUNCTION: SHH 0x1029a080 ?MeshIsLoaded@IMesh@@MAEXXZ
// FUNCTION: SHH 0x1029a090 ?Mesh_Get@IMesh@@UAE_NAAPAUTGMMeshSpec@@AAPAUTGMMesh@@@Z
// FUNCTION: SHH 0x1029a0d0 ?GetTypeInfo@IDynamicMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1029a100 ?IsTypeOf@IDynamicMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1029a1a0 ?IsTypeOf@IMesh@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1029a230 ?GetParentTypeInfo@IDynamicMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1029a260 ?GetTypeName@IDynamicMesh@@UAEPBDXZ
// FUNCTION: SHH 0x1029a280 ?IsEditorType@IDynamicMesh@@UBE_NXZ
// FUNCTION: SHH 0x1029a290 ??_EIDynamicMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x1029c2b0 ?GetTypeInfo@IRagdollAttachment@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1029c2e0 ?IsTypeOf@IRagdollAttachment@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1029c370 ?GetParentTypeInfo@IRagdollAttachment@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1029c3a0 ?GetTypeName@IRagdollAttachment@@UAEPBDXZ
// FUNCTION: SHH 0x1029c3c0 ?IsEditorType@IRagdollAttachment@@UBE_NXZ
// FUNCTION: SHH 0x1029c3d0 ??_GIRagdollAttachment@@UAEPAXI@Z

namespace physics { struct TRigidBody; }

// FUNCTION: SHH 0x1029a870 ??0?$TArray@PAUTRigidBody@physics@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1029a940 ??1?$TArray@PAUTRigidBody@physics@@@@UAE@XZ
// FUNCTION: SHH 0x1029aa30 ?OnHeapSwitch@?$TArray@PAUTRigidBody@physics@@@@UAEXXZ
// FUNCTION: SHH 0x1029aa70 ?OnHeapReset@?$TArray@PAUTRigidBody@physics@@@@UAEXXZ
// FUNCTION: SHH 0x1029b480 ??$Add@PBQAUTRigidBody@physics@@@?$TArray@PAUTRigidBody@physics@@@@QAEXPBQAUTRigidBody@physics@@0@Z
// FUNCTION: SHH 0x1029b560 ?Add@?$TArray@PAUTRigidBody@physics@@@@QAEHABQAUTRigidBody@physics@@@Z
// FUNCTION: SHH 0x1029b6c0 ?SetAllocLength@?$TArray@PAUTRigidBody@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x1029b870 ?Erase@?$TArray@PAUTRigidBody@physics@@@@QAEXPAPAUTRigidBody@physics@@0@Z
// FUNCTION: SHH 0x1029b950 ?Expand@?$TArray@PAUTRigidBody@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x1029b9f0 ?Allocate@?$TArray@PAUTRigidBody@physics@@@@CAPAPAUTRigidBody@physics@@H@Z
// FUNCTION: SHH 0x1029ba40 ?MoveToNewBuffer@?$TArray@PAUTRigidBody@physics@@@@AAEXXZ

template TArray<physics::TRigidBody*>::TArray(TArray<physics::TRigidBody*> const&);
template TArray<physics::TRigidBody*>::~TArray();
template void TArray<physics::TRigidBody*>::OnHeapSwitch();
template void TArray<physics::TRigidBody*>::OnHeapReset();
template void TArray<physics::TRigidBody*>::Add<physics::TRigidBody* const*>(physics::TRigidBody* const*, physics::TRigidBody* const*);
template int TArray<physics::TRigidBody*>::Add(physics::TRigidBody* const&);
template void TArray<physics::TRigidBody*>::SetAllocLength(int);
template void TArray<physics::TRigidBody*>::Erase(physics::TRigidBody**, physics::TRigidBody**);
template void TArray<physics::TRigidBody*>::Expand(int);
template physics::TRigidBody** TArray<physics::TRigidBody*>::Allocate(int);
template void TArray<physics::TRigidBody*>::MoveToNewBuffer();
// FUNCTION: SHH 0x1029ad00 ??_E?$TArray@PAUTRigidBody@physics@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1029a350 ??0?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAE@XZ
template TArray<IInstancePtr<IRagdollAttachment> >::TArray();
// FUNCTION: SHH 0x1029a3d0 ??1?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@UAE@XZ
template TArray<IInstancePtr<IRagdollAttachment> >::~TArray();
// FUNCTION: SHH 0x1029a500 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@UAEXXZ
template void TArray<IInstancePtr<IRagdollAttachment> >::OnHeapSwitch();
// FUNCTION: SHH 0x1029a540 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@UAEXXZ
template void TArray<IInstancePtr<IRagdollAttachment> >::OnHeapReset();
// FUNCTION: SHH 0x1029abf0 ??1?$IInstancePtr@UIRagdollAttachment@@@@QAE@XZ
template IInstancePtr<IRagdollAttachment>::~IInstancePtr();
// FUNCTION: SHH 0x1029ad40 ?At@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAEAAU?$IInstancePtr@UIRagdollAttachment@@@@H@Z
template IInstancePtr<IRagdollAttachment>& TArray<IInstancePtr<IRagdollAttachment> >::At(int);
// FUNCTION: SHH 0x1029ae30 ?Remove@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAE_NH@Z
template bool TArray<IInstancePtr<IRagdollAttachment> >::Remove(int);
// FUNCTION: SHH 0x1029af30 ?Expand@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IRagdollAttachment> >::Expand(int);
// FUNCTION: SHH 0x1029b140 ?Erase@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAEXPAU?$IInstancePtr@UIRagdollAttachment@@@@0@Z
template void TArray<IInstancePtr<IRagdollAttachment> >::Erase(IInstancePtr<IRagdollAttachment>*, IInstancePtr<IRagdollAttachment>*);
// FUNCTION: SHH 0x1029b430 ?Allocate@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@CAPAU?$IInstancePtr@UIRagdollAttachment@@@@H@Z
template IInstancePtr<IRagdollAttachment>* TArray<IInstancePtr<IRagdollAttachment> >::Allocate(int);
// FUNCTION: SHH 0x1029c4c0 ??1?$IInstancePtr@UIDynamicMesh@@@@QAE@XZ
template IInstancePtr<IDynamicMesh>::~IInstancePtr();
// FUNCTION: SHH 0x1029acc0 ??_E?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1029b0b0 ?Add@?$TArray@PAUTRigidBody@physics@@@@QAEXABU1@@Z
template void TArray<physics::TRigidBody*>::Add(TArray<physics::TRigidBody*> const&);

// FUNCTION: SHH 0x1029a640 ?Add@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAEHABU?$IInstancePtr@UIRagdollAttachment@@@@@Z
template int TArray<IInstancePtr<IRagdollAttachment> >::Add(IInstancePtr<IRagdollAttachment> const&);
// FUNCTION: SHH 0x1029afd0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@AAEXXZ
template void TArray<IInstancePtr<IRagdollAttachment> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1029b260 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IRagdollAttachment> >::SetAllocLength(int);
// FUNCTION: SHH 0x1029b4c0 ??$Move@PAU?$IInstancePtr@UIRagdollAttachment@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIRagdollAttachment@@@@00@Z
template void opt::Move<IInstancePtr<IRagdollAttachment>*, IInstancePtr<IRagdollAttachment>*>(IInstancePtr<IRagdollAttachment>*, IInstancePtr<IRagdollAttachment>*, IInstancePtr<IRagdollAttachment>*);

// FUNCTION: SHH 0x1029a7e0 ?Contains@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QBE_NABU?$IInstancePtr@UIRagdollAttachment@@@@@Z
template bool TArray<IInstancePtr<IRagdollAttachment> >::Contains(IInstancePtr<IRagdollAttachment> const&)const ;
// FUNCTION: SHH 0x1029ab30 ??$Prop_AddInstPtrList@UIRagdollAttachment@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@FG@Z
template TProperty* TScriptDef::Prop_AddInstPtrList<IRagdollAttachment>(const char*, TArray<IInstancePtr<IRagdollAttachment> >&, short, unsigned short);
// FUNCTION: SHH 0x1029ac00 ??$Prop_AddInstPtr@UIDynamicMesh@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIDynamicMesh@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IDynamicMesh>(const char*, IInstancePtr<IDynamicMesh>&, unsigned short);
// FUNCTION: SHH 0x1029aea0 ?Idx@?$TArray@U?$IInstancePtr@UIRagdollAttachment@@@@@@QBEHABU?$IInstancePtr@UIRagdollAttachment@@@@@Z
template int TArray<IInstancePtr<IRagdollAttachment> >::Idx(IInstancePtr<IRagdollAttachment> const&)const ;
// FUNCTION: SHH 0x1029baf0 ?CreateInstance@?$TScriptDefTemplate@UIDynamicMesh@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IDynamicMesh>::CreateInstance();
// FUNCTION: SHH 0x1029bc70 ?GetTypeInfo@?$TScriptDefTemplate@UIDynamicMesh@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IDynamicMesh>::GetTypeInfo();
// FUNCTION: SHH 0x1029bca0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIDynamicMesh@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IDynamicMesh>::CreateDefaultInstance();
// FUNCTION: SHH 0x1029be90 ?CreateInstance@?$TScriptDefTemplate@UIRagdollAttachment@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IRagdollAttachment>::CreateInstance();
// FUNCTION: SHH 0x1029c010 ?GetTypeInfo@?$TScriptDefTemplate@UIRagdollAttachment@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IRagdollAttachment>::GetTypeInfo();
// FUNCTION: SHH 0x1029c040 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRagdollAttachment@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IRagdollAttachment>::CreateDefaultInstance();

// FUNCTION: SHH 0x1029be40 ??_G?$TScriptDefTemplate@UIDynamicMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1029c470 ??_G?$TScriptDefTemplate@UIRagdollAttachment@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1029a330 ??1TScopeMemTracker@memory@@QAE@XZ
