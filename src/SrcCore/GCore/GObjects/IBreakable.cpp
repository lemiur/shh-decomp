#include "RenderAPI.h"
#include "XMLHeader.h"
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
#include "Geometry/rndModel.h"

#include "IWeapon.h"
#include "StdTimer.h"
#include "SrcCore\GHavokPhysics\HavokCollisionSystem.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "IProjectileManager.h"
#include "RndModel.hpp"
#include "Scene/RndScene.h"
#include "ICharacter.h"





// Exposes the two ways to name an item that may cause damage: a placed object or a weapon type.
void TBreakableInclusionItem::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10352d50 // Verify the property helper and editor type store.
{
	pScriptDef->Prop_AddInstPtr("Linked Object", m_pObject, 0)->SetHelpText("Use this to link to a placed object in the world.");
	pScriptDef->Prop_AddRes("Weapon", ".", "gameinfo\\weapons", ".xml", m_weaponFileName, 0)->SetHelpText("Use this to specify the file name of a certain type of weapon.")->nSlayEdPropType = 3;
}


// Returns true if the object is the linked one, or a weapon of the given type.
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





// Starts intact, with its explosion enabled and no restrictions on what can damage it.
IBreakable::IBreakable() // FUNCTION: SHH 0x10352f80
	: m_offsetToCenter(0.0f, 0.0f, 0.0f), m_pOriginalMesh(0), m_pDestroyedMesh(0), m_destroyedStatic(0), m_triggerWhenHit(0),
	  m_damageFlags(0), m_useDestroyedMesh(true), m_dead(false), m_IsFixed(false), m_explosionOnlyDamageAttacker(false),
	  m_destroyedCollisionInit(false), m_enableExplosion(true), m_damageThreshold(0.0f), m_bHandledStreamUnload(false)
{
	managerFlags |= 0x200;
	mesh.m_file.SetPath("");
}
// Does nothing; Object_Remove deletes the meshes.
IBreakable::~IBreakable() // FUNCTION: SHH 0x10353140
{
}

// Deletes the intact and destroyed meshes that are not in use; the base class takes care of the rest.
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




// Precaches the intact mesh, the destroyed mesh and the explosion.
void IBreakable::PreCache() // FUNCTION: SHH 0x10353310
{
	Parent::PreCache();
	IStandard->base.pIF->pRes->PreCache(m_destroyedMeshSpec.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
	m_explosionProps.PreCache(this);
}


// Saves or loads whether the object is broken, along with the base class's state. Returns false on an archive
// error.
bool IBreakable::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x103533a0
{
	Parent::SerializePersistentData(aArchive);
	aArchive << m_dead;
	return aArchive.errorMessage == 0;
}

// Loads the intact and the destroyed mesh, prepares the explosion and hides the items that it will spawn. An
// object that was already broken in the saved game appears broken at once. Returns false if a mesh cannot be
// loaded.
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


















// Keeps the object in place. In the first tick after breaking, switches to the collision of the destroyed mesh.
// With "Keep Undestroyed Collision" set nothing is switched, but Event_Die has already disabled the old
// collision, so it is not kept either.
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







// Exposes the damage threshold and restrictions, what is left after breaking, the explosion, the items to spawn
// and the trigger that is sent when it is damaged.
void IBreakable::Prop_Serialize() // FUNCTION: SHH 0x10353bc0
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
// Breaks the object at once, regardless of its health and damage restrictions.
void IBreakable::Trigger() // FUNCTION: SHH 0x10354020
{
	TGDamage damage = m_breakController.CreateBreakDamage(this, 0);
	TEventParams_Die params;
	params.m_pKilledBy = 0;
	params.m_pDamage = &damage;
	params.m_allowDeath = true;
	Event_Die(params);
}

// Breaks the object: sets off the explosion, shows the destroyed mesh or static object and reveals the items
// inside. Forbids its deletion if a destroyed mesh is shown. If already broken, only forbids its deletion.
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















// Returns true if the object matches an entry in the list of items that can cause damage. Always false for an
// empty list.
bool IBreakable::IsObjectInInclusionList(IInstancePtr<IObject> pObject) // FUNCTION: SHH 0x103545d0 // Verify by-value instance pointer copying and cleanup.
{
	for (int i = 0; i < m_dInclusionList.Length(); ++i)
	{
		if (m_dInclusionList[i].Compare(pObject))
			return true;
	}

	return false;
}

// Cancels damage that comes from the wrong kind of attacker, is below the threshold, or arrives while the
// object is disabled. If damage remains, sends the trigger for being hit.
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
// Draws the object in the editor, together with its explosion.
// FUNCTION: SHH 0x10354920
void IBreakable::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
{
	Parent::SlayEd_QueryDrawInfo(dList);
	m_explosionProps.SlayEd_QueryDrawInfo(this, dList);
}

















// Offers the object to the target finder as a breakable target.
void IBreakable::GetAsTarget(TGTargetProspect& prospect, const IObject* triggerer, const TGTargeterTransform& transform) const // FUNCTION: SHH 0x10354950 // Verify delegation to the inherited mesh target implementation.
{
	Parent::GetAsTarget(prospect, triggerer, transform);
	prospect.type = GTARGETTYPE_BREAKABLE;
}


// Registers the streaming callbacks below, if the mesh is one that can be streamed.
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











// Loads the streamed mesh and finds its center, where the explosion will be. Ignored once the object is broken.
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
// Shows the streamed-in intact mesh. Ignored once the object is broken.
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
// Takes the intact mesh out of use before its data is unloaded, even if the destroyed mesh is shown now.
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

















// Compiler-generated in this object:












struct TArchive;
struct TProperty;
struct TRTTI;

struct TBreakableInclusionItem;
// Releases the streamed data of the intact mesh. A broken object ignores all later unloads.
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


















































































#include "IProjectileManager.h"

// FUNCTION: SHH 0x10355740 ??_GIBreakable@@UAEPAXI@Z
// FUNCTION: SHH 0x10355780 ??1IDynamicMesh@@UAE@XZ
// FUNCTION: SHH 0x10355800 ??1TExplosionProperties@@QAE@XZ
// FUNCTION: SHH 0x10355870 ??4TExplosionProperties@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103559d0 ??4GSound@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103562b0 ??1TBreakableInclusionItem@@QAE@XZ
// FUNCTION: SHH 0x10356e50 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10357c00 ??_E?$TScriptDefTemplate@UIBreakable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10355aa0 ??0?$TArray@UTBreakableInclusionItem@@@@QAE@XZ
// FUNCTION: SHH 0x10355b20 ??1?$TArray@UTBreakableInclusionItem@@@@UAE@XZ
// FUNCTION: SHH 0x10355c20 ?OnHeapSwitch@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ
// FUNCTION: SHH 0x10355c60 ?OnHeapReset@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ
// FUNCTION: SHH 0x10355de0 ?At@?$TArray@UTBreakableInclusionItem@@@@QAEAAUTBreakableInclusionItem@@H@Z
// FUNCTION: SHH 0x10355ed0 ??$Destroy@PAUTBreakableInclusionItem@@@opt@@YAXPAUTBreakableInclusionItem@@0@Z
// FUNCTION: SHH 0x10357220 ?Remove@?$TArray@UTBreakableInclusionItem@@@@QAE_NH@Z
// FUNCTION: SHH 0x10357300 ?Erase@?$TArray@UTBreakableInclusionItem@@@@QAEXPAUTBreakableInclusionItem@@0@Z
// FUNCTION: SHH 0x103573f0 ?Expand@?$TArray@UTBreakableInclusionItem@@@@AAEXH@Z
// FUNCTION: SHH 0x10357490 ?MoveToNewBuffer@?$TArray@UTBreakableInclusionItem@@@@AAEXXZ
// FUNCTION: SHH 0x10357510 ?SetAllocLength@?$TArray@UTBreakableInclusionItem@@@@QAEXH@Z
// FUNCTION: SHH 0x10357680 ?Allocate@?$TArray@UTBreakableInclusionItem@@@@CAPAUTBreakableInclusionItem@@H@Z
// FUNCTION: SHH 0x10355da0 ??_G?$TArray@UTBreakableInclusionItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10356290 ??1?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAE@XZ
// FUNCTION: SHH 0x10356310 ?GetTypeInfo@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10356340 ?IsTypeOf@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x103563c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103563f0 ?GetTypeName@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEPBDXZ
// FUNCTION: SHH 0x10356410 ?NewProperty@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x103564f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAXQAXF@Z
// FUNCTION: SHH 0x10356520 ?GetValue@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAUTBreakableInclusionItem@@QAXF@Z
// FUNCTION: SHH 0x103565c0 ?SetValue@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEXPAXABQAUTBreakableInclusionItem@@F@Z
// FUNCTION: SHH 0x103566e0 ?SerializeList@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXAAUTArchive@@PAX1@Z
// FUNCTION: SHH 0x10356830 ?SerializeItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10356890 ?ConstrainItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x103568d0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10356980 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
// FUNCTION: SHH 0x10356a60 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
// FUNCTION: SHH 0x10356aa0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
// FUNCTION: SHH 0x10356ae0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
// FUNCTION: SHH 0x10356b40 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10356bc0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x10356c70 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTBreakableInclusionItem@@@@QAX@Z
// FUNCTION: SHH 0x10356cd0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTBreakableInclusionItem@@QAXF@Z
// FUNCTION: SHH 0x10356d90 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x10357290 ??$rtti_cast@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@@@YAPAU?$TProperty_GroupList@UTBreakableInclusionItem@@@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10356e10 ??_E?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10356e90 ?SetLength@?$TArray@UTBreakableInclusionItem@@@@QAEXHABUTBreakableInclusionItem@@@Z
// FUNCTION: SHH 0x10357000 ?Add@?$TArray@UTBreakableInclusionItem@@@@QAEHABUTBreakableInclusionItem@@@Z
// FUNCTION: SHH 0x10355610 ?GetTypeInfo@IBreakable@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10355640 ?IsTypeOf@IBreakable@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x103556e0 ?GetParentTypeInfo@IBreakable@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10355710 ?GetTypeName@IBreakable@@UAEPBDXZ
// FUNCTION: SHH 0x10355730 ?IsEditorType@IBreakable@@UBE_NXZ
// FUNCTION: SHH 0x103578b0 ?CreateInstance@?$TScriptDefTemplate@UIBreakable@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10357a30 ?GetTypeInfo@?$TScriptDefTemplate@UIBreakable@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10357a60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIBreakable@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x103576d0 ??$UninitializedCopy@PAUTBreakableInclusionItem@@PAU1@@opt@@YAXPAUTBreakableInclusionItem@@00@Z
// FUNCTION: SHH 0x103577b0 ??$MoveOpt@PAUTBreakableInclusionItem@@PAU1@@detail@opt@@YAXPAUTBreakableInclusionItem@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10355d30 ??$rtti_cast@UTProjectileManager@@@@YAPAUTProjectileManager@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10355f70 ??$Prop_AddGrpList__@UTBreakableInclusionItem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTBreakableInclusionItem@@@@FG0H@Z // Bytes match; the referent at +0xca is a __FILE__ string (c:\slayer\pc\srccore\gcore\gobje...) that the unit's path spelling must reproduce.
