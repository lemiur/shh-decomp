#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "IBreakable.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../GMesh/GMMesh.h"
#include "TargetFinder.h"

// include: c:\slayer\PC

#include "StdMathBound.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"

#include "IWeapon.h"
#include "StdTimer.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "IProjectileManager.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/rndScene.h"
#include "ICharacter.h"






void TBreakableInclusionItem::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10352d50 // Verify the property helper and editor type store.
{
	pScriptDef->Prop_AddInstPtr("Linked Object", m_pObject, 0)->SetHelpText("Use this to link to a placed object in the world.");
	pScriptDef->Prop_AddRes("Weapon", ".", "gameinfo\\weapons", ".xml", m_weaponFileName, 0)->SetHelpText("Use this to specify the file name of a certain type of weapon.")->nSlayEdPropType = 3;
}



bool TBreakableInclusionItem::Compare(IInstancePtr<IObject> pObject) // FUNCTION: SHH 0x10352dc0
{
	if (m_pObject == pObject)
		return true;
	if (!m_weaponFileName.IsEmpty())
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(pObject.GetPtr());
		if (pWeapon)
		{
			if (pWeapon->m_fileName == m_weaponFileName)
				return true;
		}
	}
	return false;
}







INSTANCE_IMPLEMENT(IBreakable, IDynamicMesh) // FUNCTION: SHH 0x10352f00 // FUNCTION: SHH 0x10352f10 // FUNCTION: SHH 0x10352f20 // FUNCTION: SHH 0x10352f30 // FUNCTION: SHH 0x10352f40





IBreakable::IBreakable() // FUNCTION: SHH 0x10352f80
	: m_offsetToCenter(0.0f, 0.0f, 0.0f), m_pOriginalMesh(0), m_pDestroyedMesh(0), m_destroyedStatic(0), m_triggerWhenHit(0),
	  m_damageFlags(0), m_useDestroyedMesh(true), m_dead(false), m_IsFixed(false), m_explosionOnlyDamageAttacker(false),
	  m_destroyedCollisionInit(false), m_enableExplosion(true), m_damageThreshold(0.0f), m_bHandledStreamUnload(false)
{
	managerFlags |= 0x200;
	mesh.m_file.SetPath("");
}

IBreakable::~IBreakable() // FUNCTION: SHH 0x10353140
{
}


void IBreakable::Object_Remove() // FUNCTION: SHH 0x10353230 // Verify the temporary mesh ownership and deleting destructor.
{
	if (m_pOriginalMesh != m_pMesh && m_pOriginalMesh != m_pDestroyedMesh)
	{
		delete m_pOriginalMesh;
		m_pOriginalMesh = 0;
	}

	if (m_pDestroyedMesh != m_pMesh)
	{
		delete m_pDestroyedMesh;
		m_pDestroyedMesh = 0;
	}

	Parent::Object_Remove();
}





void IBreakable::PreCache() // FUNCTION: SHH 0x10353310
{
	Parent::PreCache();
	IStandard->base.pIF->pRes->PreCache(m_destroyedMeshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
	m_explosionProps.PreCache(this);
}




bool IBreakable::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x103533a0
{
	Parent::SerializePersistentData(aArchive);
	aArchive << m_dead;
	return aArchive.errorMessage == 0;
}




bool IBreakable::Init() // FUNCTION: SHH 0x103533e0
{
	Mem_PushCategory("Breakable", MEMORYGROUP_LEVEL_DESIGN);
	if (!IDynamicMesh::Init())
	{
		Mem_PopCategory("Breakable");
		return false;
	}
	if (StrLen(m_destroyedMeshSpec.m_file.GetFilePath(KEEP_EXT)))
	{
		m_pDestroyedMesh = new TGMMesh();
		if (!m_pDestroyedMesh->Load(m_destroyedMeshSpec))
		{
			Mem_PopCategory("Breakable");
			Warning(WARNING_LevelDesign, TString("IBreakable could not load specified destroyed mesh '%s'", m_destroyedMeshSpec.m_file.GetFilePath(KEEP_EXT)));
			return false;
		}
	}
	m_explosionProps.Init(this);
	if (!m_pMesh->m_pModel.CanBeStreamed())
	{
		TBoundBox box;
		m_pMesh->GetLocalBounds(m_pMesh->m_baseMesh, box);
		m_offsetToCenter = box.GetCenter();
	}
	Mem_PopCategory("Breakable");
	for (int iWeapon = 0; iWeapon < m_weaponsSpawned.Length(); ++iWeapon)
	{
		if (!m_weaponsSpawned[iWeapon]->Ghosted())
		{
			m_weaponsSpawned[iWeapon]->Ghost();
		}
	}
	if (m_dead)
	{
		if (m_pMesh)
			m_pMesh->m_pModel->SetVisible(false);
		if (m_pTemplate.CanBeStreamed()) {} // R36: retail evaluates the test and drops it; the X360 line table leaves the block after it empty (body compiled out of this build).
		m_pOriginalMesh = m_pMesh;
		m_pMesh = 0;
		if (m_destroyedStatic.GetPtr())
			m_destroyedStatic.GetPtr()->UnGhost();
		if (m_pDestroyedMesh)
		{
			m_pMesh = m_pDestroyedMesh;
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
			m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), TVector::ZERO);
			m_destroyedCollisionInit = true;
		}
	}
	return true;
}





















void IBreakable::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10353a20
{
	TScopeTimer timer(__FILE__, __LINE__, "IBreakableTick");
	if (m_pMesh == m_pDestroyedMesh && !m_keepCollisionAfterDeath && m_destroyedCollisionInit)
	{
		delete m_physicsRep;
		m_physicsRep = 0;
		InitBounds();
		GetPhysics()->EnableAllCollision(true);
		m_destroyedCollisionInit = false;
	}
	IDynamicMesh::Tick(params);
	SetVelocityZero();
}









void IBreakable::Prop_Serialize() // STUB: SHH 0x10353bc0 // The property registration frame reserves four extra bytes.
{
	IDynamicMesh::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Damage Threshold", m_damageThreshold, 0, 0.0f, 1e38f);
	GetClassScriptDef()->Prop_AddMesh("Destroyed Mesh", "", m_destroyedMeshSpec, 0);
	GetClassScriptDef()->Prop_AddBool("Keep Undestroyed Collision", m_keepCollisionAfterDeath, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Destroyed Static", m_destroyedStatic, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When Take Damage", m_triggerWhenHit, 0);
	GetClassScriptDef()->Prop_AddFlg_Begin_("Damage Options", m_damageFlags, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Player?", m_damageFlags, 0, 1);
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Melee Attacks?", m_damageFlags, 0, 2);
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Projectile Attacks?", m_damageFlags, 0, 4);
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Characters?", m_damageFlags, 0, 8)->SetHelpText("Only by NPC physical attacks (or throwing them into one)");
	GetClassScriptDef()->Prop_AddFlgBit("Damaged Only By Inclusion List?", m_damageFlags, 0, 16)->SetHelpText("Only the specified list of items can damage the breakable.  Use this with the 'Inclusion List' property");
	GetClassScriptDef()->Prop_AddFlg_End();
	GetClassScriptDef()->Prop_AddBool("Explosion Enabled?", m_enableExplosion, 0);
	GetClassScriptDef()->Prop_AddGrp_("Explosion", m_explosionProps, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Explosion only damages attacker", m_explosionOnlyDamageAttacker, 0)->SetHelpText("The explosion only damages what caused the explosion.");
	GetClassScriptDef()->Prop_AddBool("Is Fixed", m_IsFixed, 0)->SetHelpText("If true this object will not move when collided with.");
	GetClassScriptDef()->Prop_AddInstPtrList("Weapons Spawned", m_weaponsSpawned, 16, 0);

	GetClassScriptDef()->Prop_AddGrpList_("Inclusion List", m_dInclusionList, 256, 0, __FILE__, __LINE__)->SetHelpText("A list of items that can damage the breakable.  Use this with the 'Damaged only by Inclusion List' Flag.");
}

void IBreakable::Trigger() // FUNCTION: SHH 0x10354020
{
	TGDamage damage = m_breakController.CreateBreakDamage(this, 0);
	TEventParams_Die params;
	params.m_pKilledBy = 0;
	params.m_pDamage = &damage;
	params.m_allowDeath = true;
	Event_Die(params);
}



void IBreakable::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x10354080
{
	if (m_dead)
	{
		params.m_allowDeath = false;
		return;
	}
	IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(this));
	IMesh::Event_Die(params);
	IExplosion* pExplosion = 0;
	if (m_enableExplosion)
	{
		pExplosion = static_cast<IExplosion*>(TGO::Object_SpawnBegin(IExplosion::GetClassScriptDef()));
	}
	if (pExplosion)
	{
		pExplosion->m_props = m_explosionProps;
		if (m_explosionOnlyDamageAttacker)
		{
			IPickup* pPickup = rtti_cast<IPickup>(params.m_pDamage->pObjectAttacker);
			if (pPickup)
				pExplosion->OnlyCauseDamageTo(pPickup->Owner());
			else
				pExplosion->OnlyCauseDamageTo(params.m_pDamage->pObjectAttacker);
		}
		else
		{
			pExplosion->OnlyCauseDamageTo(0);
		}
		if (TGO::Object_SpawnEnd(pExplosion, 0, m4Identity, true))
		{
			TMatrix4 world(Mtx_GetWorld());
			TVector center;
			Matrix4Transform(&center, &world, &m_offsetToCenter);
			world.rl = TVector(center);
			pExplosion->Mtx_SetWorld(world, true);
			pExplosion->Trigger();
		}
	}
	IStandard->base.pIF->pRes->EndStreamGroup();
	m_pMesh->m_pModel->SetVisible(false);
	m_pOriginalMesh = m_pMesh;
	m_pMesh = 0;
	m_dead = true;
	GetPhysics()->EnableAllCollision(false);
	if (m_useDestroyedMesh)
	{
		if (m_destroyedStatic.GetPtr())
		{
			m_destroyedStatic.GetPtr()->UnGhost();
		}
		else if (m_pDestroyedMesh)
		{
			m_pMesh = m_pDestroyedMesh;
			params.m_allowDeath = false;
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
			m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), TVector::ZERO);
			m_destroyedCollisionInit = true;
			params.m_allowDeath = false;
		}
		else
		{
			params.m_allowDeath = true;
		}
	}
	else
	{
		params.m_allowDeath = true;
	}
	for (int i = 0; i < m_weaponsSpawned.Length(); ++i)
	{
		if (m_weaponsSpawned[i].GetPtr())
		{
			m_weaponsSpawned[i].GetPtr()->Mtx_SetWorld(Mtx_GetWorld(), true);
			m_weaponsSpawned[i].GetPtr()->UnGhost();
		}
	}
}

















bool IBreakable::IsObjectInInclusionList(IInstancePtr<IObject> pObject) // FUNCTION: SHH 0x103545d0 // Verify by-value instance pointer copying and cleanup.
{
	for (int i = 0; i < m_dInclusionList.Length(); ++i)
	{
		if (m_dInclusionList[i].Compare(pObject))
			return true;
	}

	return false;
}



void IBreakable::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x103546a0
{
	m_breakController.TakeDamage(*params.m_pDamage);
	bool ignore = false;
	IPickup* weapon = rtti_cast<IPickup>(params.m_pAttacker);
	if (m_damageFlags & 1)
	{
		IObject* p = TGO::GetPlayer();
		if (weapon && weapon->Owner() != p)
			ignore = true;
		else if (!weapon && params.m_pAttacker != p)
			ignore = true;
	}
	if (m_damageFlags & 8)
	{
		if (weapon && !weapon->Owner())
			ignore = true;
		else if (!rtti_cast<ICharacter>(params.m_pAttacker))
			ignore = true;
	}
	TProjectileManager* projManager = rtti_cast<TProjectileManager>(params.m_pAttacker);
	const TWeaponProjectile* proj = 0;
	if (projManager)
		proj = projManager->GetCollidingProjectile();
	if ((m_damageFlags & 2) && proj)
		ignore = true;
	else if ((m_damageFlags & 4) && !proj && (!weapon || weapon->m_moveMode != 1))
		ignore = true;
	if (m_damageFlags & 16)
		ignore = !IsObjectInInclusionList(params.m_pAttacker);
	if (!EnablerEnabled())
		ignore = true;
	if (params.m_healthBefore->current - params.m_healthAfter->current < m_damageThreshold)
		ignore = true;
	if (ignore)
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
	}
	else if (params.m_healthAfter->current < params.m_healthBefore->current)
	{
		SendTrigger(m_triggerWhenHit.GetPtr(), false);
	}
}

























void IBreakable::GetAsTarget(TGTargetProspect& prospect, const IObject* triggerer, const TGTargeterTransform& transform) const // FUNCTION: SHH 0x10354950 // Verify delegation to the inherited mesh target implementation.
{
	Parent::GetAsTarget(prospect, triggerer, transform);
	prospect.type = GTARGETTYPE_BREAKABLE;
}



void IBreakable::RegisterStreamingMesh() // FUNCTION: SHH 0x10354980
{
	TFileName meshName;
	mesh.GetResourceLockName(meshName);
	IStandard->base.pIF->pRes->GetResource(m_pTemplate, meshName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);
	if (m_pTemplate.CanBeStreamed())
	{
		IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(m_pTemplate.GetResourceBase(), this, 0, StreamingCallbackLoad, StreamingCallbackActivate, StreamingCallbackDeactivate, StreamingCallbackUnload);
	}
}












void IBreakable::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10354b10
{
	IBreakable* pThis = static_cast<IBreakable*>(pThisInstance);

	if (!pThis || pThis->IsDead())
		return;

	pThis->m_bHandledStreamUnload = false;

	IMesh::StreamingCallbackLoad(pMasterResource, pThisInstance, pData);
	Mem_PushCategory("Stream_BreakableLoad", MEMORYGROUP_PROGRAMMING);


	if (pThis->m_pMesh->m_pModel->GetNumMeshes())
	{
		TBoundBox box;
		pThis->m_pMesh->GetLocalBounds(pThis->m_pMesh->m_baseMesh, box);
		pThis->m_offsetToCenter = box.GetCenter();
	}
	Mem_PopCategory("Stream_BreakableLoad");
}

void IBreakable::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10354c10
{

	IBreakable* pThis = static_cast<IBreakable*>(pThisInstance);
	if (!pThis || pThis->IsDead())
		return;

	TGMMesh* pPrevMesh = pThis->m_pMesh;
	pThis->m_pMesh = pThis->m_pOriginalMesh ? pThis->m_pOriginalMesh : pThis->m_pMesh;
	IMesh::StreamingCallbackActivate(pMasterResource, pThisInstance, pData);
	pThis->m_pMesh = pPrevMesh;
}
void IBreakable::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10354ca0
{

	IBreakable* pThis = static_cast<IBreakable*>(pThisInstance);

	if (!pThis || (pThis->m_bHandledStreamUnload && pThis->IsDead()))
		return;

	TGMMesh* pPrevMesh = pThis->m_pMesh;
	pThis->m_pMesh = pThis->m_pOriginalMesh ? pThis->m_pOriginalMesh : pThis->m_pMesh;
	IMesh::StreamingCallbackDeactivate(pMasterResource, pThisInstance, pData);
	pThis->m_pMesh = pPrevMesh;
}
void IBreakable::StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10354d40
{

	IBreakable* pThis = static_cast<IBreakable*>(pThisInstance);

	if (!pThis || (pThis->m_bHandledStreamUnload && pThis->IsDead()))
		return;


	TGMMesh* pPrevMesh = pThis->m_pMesh;
	pThis->m_pMesh = pThis->m_pOriginalMesh ? pThis->m_pOriginalMesh : pThis->m_pMesh;
	IMesh::StreamingCallbackUnload(pMasterResource, pThisInstance, pData);
	pThis->m_pMesh = pPrevMesh;

	pThis->m_bHandledStreamUnload = true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10355740 ??_GIBreakable@@UAEPAXI@Z
// FUNCTION: SHH 0x10355780 ??1IDynamicMesh@@UAE@XZ
// FUNCTION: SHH 0x10355800 ??1TExplosionProperties@@QAE@XZ
// FUNCTION: SHH 0x10355870 ??4TExplosionProperties@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103559d0 ??4GSound@@QAEAAU0@ABU0@@Z


// FUNCTION: SHH 0x103562b0 ??1TBreakableInclusionItem@@QAE@XZ

// FUNCTION: SHH 0x10356e50 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10357c00 ??_E?$TScriptDefTemplate@UIBreakable@@@@UAEPAXI@Z

struct TArchive;
struct TProperty;
struct TRTTI;

struct TBreakableInclusionItem;

// FUNCTION: SHH 0x10355aa0 ??0?$TArray@UTBreakableInclusionItem@@@@QAE@XZ
template TArray<TBreakableInclusionItem>::TArray();
// FUNCTION: SHH 0x10355b20 ??1?$TArray@UTBreakableInclusionItem@@@@UAE@XZ
template TArray<TBreakableInclusionItem>::~TArray();
// FUNCTION: SHH 0x10355c20 ?OnHeapSwitch@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ
template void TArray<TBreakableInclusionItem>::OnHeapSwitch();
// FUNCTION: SHH 0x10355c60 ?OnHeapReset@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ
template void TArray<TBreakableInclusionItem>::OnHeapReset();
// FUNCTION: SHH 0x10355de0 ?At@?$TArray@UTBreakableInclusionItem@@@@QAEAAUTBreakableInclusionItem@@H@Z
template TBreakableInclusionItem& TArray<TBreakableInclusionItem>::At(int);
// FUNCTION: SHH 0x10355ed0 ??$Destroy@PAUTBreakableInclusionItem@@@opt@@YAXPAUTBreakableInclusionItem@@0@Z
template void opt::Destroy<TBreakableInclusionItem*>(TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x10357220 ?Remove@?$TArray@UTBreakableInclusionItem@@@@QAE_NH@Z
template bool TArray<TBreakableInclusionItem>::Remove(int);
// FUNCTION: SHH 0x10357300 ?Erase@?$TArray@UTBreakableInclusionItem@@@@QAEXPAUTBreakableInclusionItem@@0@Z
template void TArray<TBreakableInclusionItem>::Erase(TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x103573f0 ?Expand@?$TArray@UTBreakableInclusionItem@@@@AAEXH@Z
template void TArray<TBreakableInclusionItem>::Expand(int);
// FUNCTION: SHH 0x10357490 ?MoveToNewBuffer@?$TArray@UTBreakableInclusionItem@@@@AAEXXZ
template void TArray<TBreakableInclusionItem>::MoveToNewBuffer();
// FUNCTION: SHH 0x10357510 ?SetAllocLength@?$TArray@UTBreakableInclusionItem@@@@QAEXH@Z
template void TArray<TBreakableInclusionItem>::SetAllocLength(int);
// FUNCTION: SHH 0x10357680 ?Allocate@?$TArray@UTBreakableInclusionItem@@@@CAPAUTBreakableInclusionItem@@H@Z
template TBreakableInclusionItem* TArray<TBreakableInclusionItem>::Allocate(int);
// FUNCTION: SHH 0x10355da0 ??_G?$TArray@UTBreakableInclusionItem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10356290 ??1?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAE@XZ
template TProperty_GroupList<TBreakableInclusionItem>::~TProperty_GroupList();
// FUNCTION: SHH 0x10356310 ?GetTypeInfo@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TBreakableInclusionItem>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10356340 ?IsTypeOf@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TBreakableInclusionItem>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103563c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TBreakableInclusionItem>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103563f0 ?GetTypeName@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEPBDXZ
template char const* TProperty_GroupList<TBreakableInclusionItem>::GetTypeName();
// FUNCTION: SHH 0x10356410 ?NewProperty@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TBreakableInclusionItem>::NewProperty()const ;
// FUNCTION: SHH 0x103564f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TBreakableInclusionItem>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10356520 ?GetValue@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAUTBreakableInclusionItem@@QAXF@Z
template TBreakableInclusionItem* TProperty_GroupList<TBreakableInclusionItem>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103565c0 ?SetValue@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEXPAXABQAUTBreakableInclusionItem@@F@Z
template void TProperty_GroupList<TBreakableInclusionItem>::SetValue(void*, TBreakableInclusionItem* const&, short);
// FUNCTION: SHH 0x103566e0 ?SerializeList@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TBreakableInclusionItem>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10356830 ?SerializeItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TBreakableInclusionItem>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10356890 ?ConstrainItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXPAXF@Z
template void TProperty_GroupList<TBreakableInclusionItem>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103568d0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::NewProperty()const ;
// FUNCTION: SHH 0x10356980 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10356a60 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10356aa0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10356ae0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10356b40 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10356bc0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::Constrain(void*, short);
// FUNCTION: SHH 0x10356c70 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTBreakableInclusionItem@@@@QAX@Z
template TArray<TBreakableInclusionItem>& TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10356cd0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTBreakableInclusionItem@@QAXF@Z
template TBreakableInclusionItem& TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10356d90 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10357290 ??$rtti_cast@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@@@YAPAU?$TProperty_GroupList@UTBreakableInclusionItem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TBreakableInclusionItem>* rtti_cast<TProperty_GroupList<TBreakableInclusionItem> >(TRTTI*);
// FUNCTION: SHH 0x10356e10 ??_E?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10356e90 ?SetLength@?$TArray@UTBreakableInclusionItem@@@@QAEXHABUTBreakableInclusionItem@@@Z
template void TArray<TBreakableInclusionItem>::SetLength(int, TBreakableInclusionItem const&);
// FUNCTION: SHH 0x10357000 ?Add@?$TArray@UTBreakableInclusionItem@@@@QAEHABUTBreakableInclusionItem@@@Z
template int TArray<TBreakableInclusionItem>::Add(TBreakableInclusionItem const&);
// FUNCTION: SHH 0x10355610 ?GetTypeInfo@IBreakable@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10355640 ?IsTypeOf@IBreakable@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x103556e0 ?GetParentTypeInfo@IBreakable@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10355710 ?GetTypeName@IBreakable@@UAEPBDXZ
// FUNCTION: SHH 0x10355730 ?IsEditorType@IBreakable@@UBE_NXZ
// FUNCTION: SHH 0x103578b0 ?CreateInstance@?$TScriptDefTemplate@UIBreakable@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10357a30 ?GetTypeInfo@?$TScriptDefTemplate@UIBreakable@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10357a60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIBreakable@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10354920
void IBreakable::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
{
	Parent::SlayEd_QueryDrawInfo(dList);
	m_explosionProps.SlayEd_QueryDrawInfo(this, dList);
}

// FUNCTION: SHH 0x103576d0 ??$UninitializedCopy@PAUTBreakableInclusionItem@@PAU1@@opt@@YAXPAUTBreakableInclusionItem@@00@Z
template void opt::UninitializedCopy<TBreakableInclusionItem*, TBreakableInclusionItem*>(TBreakableInclusionItem*, TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x103577b0 ??$MoveOpt@PAUTBreakableInclusionItem@@PAU1@@detail@opt@@YAXPAUTBreakableInclusionItem@@00U?$IsPODTag@$0A@@01@@Z
template void opt::detail::MoveOpt<TBreakableInclusionItem*, TBreakableInclusionItem*>(TBreakableInclusionItem*, TBreakableInclusionItem*, TBreakableInclusionItem*, opt::detail::IsPODTag<false>);
#include "IProjectileManager.h"
// FUNCTION: SHH 0x10355d30 ??$rtti_cast@UTProjectileManager@@@@YAPAUTProjectileManager@@PAUTRTTI@@@Z
template TProjectileManager* rtti_cast<TProjectileManager>(TRTTI*);
// FUNCTION: SHH 0x10355f70 ??$Prop_AddGrpList__@UTBreakableInclusionItem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTBreakableInclusionItem@@@@FG0H@Z // Bytes match; the referent at +0xca is a __FILE__ string (c:\slayer\pc\srccore\gcore\gobje...) that the unit's path spelling must reproduce.
template TProperty* TPropertySystem::Prop_AddGrpList__<TBreakableInclusionItem, TScriptDef>(const char*, TArray<TBreakableInclusionItem>&, short, unsigned short, const char*, int);
