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















void TBreakableInclusionItem::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10352d50 // Verify the property helper and editor type store.
{
	pScriptDef->Prop_AddInstPtr("Linked Object", m_pObject, 0)->SetHelpText("Use this to link to a placed object in the world.");
	pScriptDef->Prop_AddRes("Weapon", ".", "gameinfo\\weapons", ".xml", m_weaponFileName, 0)->SetHelpText("Use this to specify the file name of a certain type of weapon.")->nSlayEdPropType = 3;
}



// STUB: SHH 0x10352dc0 // TBreakableInclusionItem::Compare needs the IWeapon accessor for its resource name.





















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





void IBreakable::PreCache() // STUB: SHH 0x10353310 // The file name is two bytes below its retail stack slot.
{
	Parent::PreCache();
	{
		TFileName fileName(m_destroyedMeshSpec.m_file.GetFile(REMOVE_EXT), LOWERCASE);
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_MODEL, 0);
	}
	m_explosionProps.PreCache(this);
}

bool IBreakable::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x103533a0
{
	Parent::SerializePersistentData(aArchive);
	aArchive << m_dead;
	return aArchive.errorMessage == 0;
}




// STUB: SHH 0x103533e0 // bool IBreakable::Init(). Body reconstruction is open.








































































// STUB: SHH 0x10353a20 // void IBreakable::Tick(const TGTickParams& params). Body reconstruction is open.






















// STUB: SHH 0x10353bc0 // void IBreakable::Prop_Serialize(). Body reconstruction is open.























void IBreakable::Trigger() // FUNCTION: SHH 0x10354020
{
	TGDamage damage = m_breakController.CreateBreakDamage(this, 0);
	TEventParams_Die params;
	params.m_pKilledBy = 0;
	params.m_pDamage = &damage;
	params.m_allowDeath = true;
	Event_Die(params);
}



// STUB: SHH 0x10354080 // void IBreakable::Event_Die(TEventParams_Die& params). Body reconstruction is open.






























































































bool IBreakable::IsObjectInInclusionList(IInstancePtr<IObject> pObject) // FUNCTION: SHH 0x103545d0 // Verify by-value instance pointer copying and cleanup.
{
	for (int i = 0; i < m_dInclusionList.Length(); ++i)
	{
		if (m_dInclusionList[i].Compare(pObject))
			return true;
	}

	return false;
}



// STUB: SHH 0x103546a0 // void IBreakable::Event_TakeDamage(TEventParams_TakeDamage& params). Body reconstruction is open.




































































void IBreakable::GetAsTarget(TGTargetProspect& prospect, const IObject* triggerer, const TGTargeterTransform& transform) const // FUNCTION: SHH 0x10354950 // Verify delegation to the inherited mesh target implementation.
{
	Parent::GetAsTarget(prospect, triggerer, transform);
	prospect.type = GTARGETTYPE_BREAKABLE;
}



// STUB: SHH 0x10354980 // void IBreakable::RegisterStreamingMesh(). Body reconstruction is open.





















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
// STUB: SHH 0x10355870 ??4TExplosionProperties@@QAEAAU0@ABU0@@Z
// STUB: SHH 0x103559d0 ??4GSound@@QAEAAU0@ABU0@@Z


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
