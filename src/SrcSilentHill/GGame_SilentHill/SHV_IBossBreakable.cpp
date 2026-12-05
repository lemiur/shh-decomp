#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "../../SrcCore/GCore/GObjects/BreakProperties.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "SHV_IBossBreakable.h"
#include "../../SrcCore/GCore/GObjects/TargetFinder.h"
#include "StdTimer.h"
#include "InstanceManager.h"
#include "../../SrcCore/GHavokPhysics/HavokCollisionSystem.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "StdMemory.h"
#include "StdMathBound.h"
#include "StdAssert.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
// include: c:\slayer\PC



INSTANCE_IMPLEMENT(IBossBreakable, IDynamicMesh) // FUNCTION: SHH 0x10e22ea0 // FUNCTION: SHH 0x10e22eb0 // FUNCTION: SHH 0x10e22ec0 // FUNCTION: SHH 0x10e22ed0 // FUNCTION: SHH 0x10e22ee0







IBossBreakable::IBossBreakable() // FUNCTION: SHH 0x10e22f20
	: m_offsetToCenter(0.0f, 0.0f, 0.0f), m_pDestroyedMesh(0), m_triggerWhenHit(0), m_useDestroyedMesh(true), m_dead(false), m_destroyedCollisionInit(false), m_damageThreshold(0.0f), m_childBreakableIndex(-1), m_pBoss(0)
{
	mesh.m_file.SetPath("");

	m_myClass = PHYSICS_CLASS_SCENE;
}


IBossBreakable::~IBossBreakable() // FUNCTION: SHH 0x10e230a0
{

}


void IBossBreakable::Object_Remove() // FUNCTION: SHH 0x10e231b0
{
	for (int i = 0; i < m_dChildMeshes.Length(); i++)
	{
		delete m_dChildMeshes[i];
	}

	if (m_pDestroyedMesh != m_pMesh)
	{
		delete m_pDestroyedMesh;
		m_pDestroyedMesh = 0;
	}

	IMesh::Object_Remove();
}














































































































void IBossBreakable::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e23e90
{
	TScopeTimer scopeTimer(__FILE__, __LINE__, "IBossBreakableTick");

	if (m_destroyedCollisionInit)
	{
		delete m_physicsRep;
		m_physicsRep = 0;

		InitBounds();
		GetPhysics()->EnableAllCollision(true);
		m_destroyedCollisionInit = false;
	}

	IDynamicMesh::Tick(params);
	SetVelocity(TVector(0.0f, 0.0f, 0.0f));
}



void IBossBreakable::Prop_Serialize() // FUNCTION: SHH 0x10e24000
{
	IDynamicMesh::Prop_Serialize();

	GetClassScriptDef()->Prop_AddFlt("Damage Threshold", m_damageThreshold, 0, 0.0f, 1.0e38f);
	GetClassScriptDef()->Prop_AddMesh("Destroyed Mesh", "", m_destroyedMeshSpec, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When Take Damage", m_triggerWhenHit, 0);

	GetClassScriptDef()->Prop_AddInstPtr("Boss Character", m_pBoss, 0);
	GetClassScriptDef()->Prop_AddMeshList("Child Breakable Meshes", "", m_dChildBreakableMeshes, 6, 0);
	GetClassScriptDef()->Prop_AddGrpList_("Child Boss Breakable Chunks", m_dChildBreakables, 6, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddInstPtrList("Trigger When Broken", m_dTriggerWhenDestroyed, 6, 0);
}

























void IBossBreakable::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x10e242a0
{
	if (m_dead)
	{
		params.m_allowDeath = false;
		return;
	}


	IStandard->base.pIF->pRes->BeginStreamGroup(IObject::GetStreamGroupIndexForObject(this));

	IMesh::Event_Die(params);

	GetPhysics()->EnableAllCollision(false);

	m_dead = true;

	if (m_useDestroyedMesh)
	{
		if (m_pDestroyedMesh)
		{


			m_pMesh = m_pDestroyedMesh;
			params.m_allowDeath = false;
			m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), TVector::ZERO);
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
			m_destroyedCollisionInit = true;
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
	IStandard->base.pIF->pRes->EndStreamGroup();
}













































































































void IBossBreakable::GetAsTarget(TGTargetProspect& prospect, const IObject* triggerer, const TGTargeterTransform& transform) const // FUNCTION: SHH 0x10e24d60
{
	IMesh::GetAsTarget(prospect, triggerer, transform);
	prospect.type = 8;
}





void IBossBreakable::RegisterStreamingMesh() // STUB: SHH 0x10e24d90 // Retail stores the GetResource wrapper result without a return temporary; ours keeps one.
{



	TResource_Base* pResource = 0;
	TFileName fileName;
	mesh.GetResourceLockName(fileName);


	pResource = IStandard->base.pIF->Res()->GetResource(TFileName(fileName.GetFile(REMOVE_EXT)), RESOURCETYPE_MODEL);








	if (pResource && (pResource->m_flags & 0x20))
	{

		IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pResource, this, 0, StreamingCallbackLoad, IMesh::StreamingCallbackActivate, IMesh::StreamingCallbackDeactivate, IMesh::StreamingCallbackUnload);
	}
	int groupIndex = IObject::GetStreamGroupIndexForObject(this);
	if (groupIndex != -1)
		IStandard->base.pIF->pStreamMgr->RegisterStreamingCallback(StreamGroupLoadCallback, this);
}
void IBossBreakable::StreamGroupLoadCallback(int groupIndex, void* pData) // FUNCTION: SHH 0x10e24f30
{


	IBossBreakable* pBreakable = static_cast<IBossBreakable*>(pData);
	int myGroupIndex = IObject::GetStreamGroupIndexForObject(pBreakable);


	if (myGroupIndex != groupIndex)
		return;

	Mem_PushCategory("Break_BossCallback", MEMORYGROUP_PROGRAMMING);
	IStandard->base.pIF->pRes->BeginStreamGroup(groupIndex);
	if (pBreakable->m_pDestroyedMesh)
		pBreakable->m_pDestroyedMesh->Load(pBreakable->m_destroyedMeshSpec);
	for (int i = 0; i < pBreakable->m_dChildBreakableMeshes.Length(); i++)
	{
		ASSERT(StrLen(pBreakable->m_dChildBreakableMeshes[i].m_file.GetFilePath()));

		pBreakable->m_dChildMeshes[i]->Load(pBreakable->m_dChildBreakableMeshes[i]);
	}


	pBreakable->m_breakController.Init(pBreakable);


	for (int j = 0; j < pBreakable->m_dChildBreakables.Length(); j++)
	{
		pBreakable->m_dChildBreakables.At(j).Init(pBreakable);
	}


	IStandard->base.pIF->pRes->EndStreamGroup();
	Mem_PopCategory("Break_BossCallback");
}


void IBossBreakable::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x10e250f0
{


	IBossBreakable* pBreakable = static_cast<IBossBreakable*>(pThisInstance);

	IMesh::StreamingCallbackLoad(pMasterResource, pThisInstance, pData);


	Mem_PushCategory("Stream_BossLoad", MEMORYGROUP_PROGRAMMING);



	if (pBreakable->m_pMesh->m_pModel->GetNumMeshes())
	{
		TBoundBox box;
		pBreakable->m_pMesh->GetLocalBounds(pBreakable->m_pMesh->m_baseMesh, box);
		pBreakable->m_offsetToCenter = box.GetCenter();
	}
	Mem_PopCategory("Stream_BossLoad");
}













// FUNCTION: SHH 0x10e25c00 ??0?$TArray@UTGMMeshSpec@@@@QAE@XZ
// FUNCTION: SHH 0x10e25c80 ??1?$TArray@UTGMMeshSpec@@@@UAE@XZ
// FUNCTION: SHH 0x10e25d80 ?OnHeapSwitch@?$TArray@UTGMMeshSpec@@@@UAEXXZ
// FUNCTION: SHH 0x10e25dc0 ?OnHeapReset@?$TArray@UTGMMeshSpec@@@@UAEXXZ
// FUNCTION: SHH 0x10e26120 ??_G?$TArray@UTGMMeshSpec@@@@UAEPAXI@Z

template TArray<TGMMeshSpec>::TArray();
template TArray<TGMMeshSpec>::~TArray();
template void TArray<TGMMeshSpec>::OnHeapSwitch();
template void TArray<TGMMeshSpec>::OnHeapReset();

namespace ChunkSystem { struct TBreakController; }
struct TArchive;
struct TProperty;
struct TRTTI;
// FUNCTION: SHH 0x10e25e90 ??0?$TArray@UTBreakController@ChunkSystem@@@@QAE@XZ
template TArray<ChunkSystem::TBreakController>::TArray();
// FUNCTION: SHH 0x10e25f10 ??1?$TArray@UTBreakController@ChunkSystem@@@@UAE@XZ
template TArray<ChunkSystem::TBreakController>::~TArray();
// FUNCTION: SHH 0x10e26010 ?OnHeapSwitch@?$TArray@UTBreakController@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TBreakController>::OnHeapSwitch();
// FUNCTION: SHH 0x10e26050 ?OnHeapReset@?$TArray@UTBreakController@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TBreakController>::OnHeapReset();
// FUNCTION: SHH 0x10e261a0 ?At@?$TArray@UTBreakController@ChunkSystem@@@@QAEAAUTBreakController@ChunkSystem@@H@Z
template ChunkSystem::TBreakController& TArray<ChunkSystem::TBreakController>::At(int);
// FUNCTION: SHH 0x10e26290 ??$Destroy@PAUTBreakController@ChunkSystem@@@opt@@YAXPAUTBreakController@ChunkSystem@@0@Z
template void opt::Destroy<ChunkSystem::TBreakController*>(ChunkSystem::TBreakController*, ChunkSystem::TBreakController*);
// FUNCTION: SHH 0x10e26610 ??1?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UAE@XZ
template TProperty_GroupList<ChunkSystem::TBreakController>::~TProperty_GroupList();
// FUNCTION: SHH 0x10e26630 ?GetTypeInfo@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ChunkSystem::TBreakController>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10e26660 ?IsTypeOf@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ChunkSystem::TBreakController>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10e266e0 ?GetParentTypeInfo@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ChunkSystem::TBreakController>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10e26710 ?GetTypeName@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UAEPBDXZ
template char const* TProperty_GroupList<ChunkSystem::TBreakController>::GetTypeName();
// FUNCTION: SHH 0x10e26730 ?NewProperty@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ChunkSystem::TBreakController>::NewProperty()const ;
// FUNCTION: SHH 0x10e26810 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ChunkSystem::TBreakController>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10e26840 ?GetValue@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBEPAUTBreakController@ChunkSystem@@QAXF@Z
template ChunkSystem::TBreakController* TProperty_GroupList<ChunkSystem::TBreakController>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10e268e0 ?SetValue@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UAEXPAXABQAUTBreakController@ChunkSystem@@F@Z
template void TProperty_GroupList<ChunkSystem::TBreakController>::SetValue(void*, ChunkSystem::TBreakController* const&, short);
// FUNCTION: SHH 0x10e269e0 ?SerializeList@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ChunkSystem::TBreakController>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10e26b10 ?SerializeItem@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ChunkSystem::TBreakController>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e26b70 ?ConstrainItem@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@MAEXPAXF@Z
template void TProperty_GroupList<ChunkSystem::TBreakController>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10e26bb0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::NewProperty()const ;
// FUNCTION: SHH 0x10e26c60 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10e26d20 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10e26d60 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10e26da0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10e26e00 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e26e80 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::Constrain(void*, short);
// FUNCTION: SHH 0x10e26f30 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTBreakController@ChunkSystem@@@@QAX@Z
template TArray<ChunkSystem::TBreakController>& TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10e26f90 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTBreakController@ChunkSystem@@QAXF@Z
template ChunkSystem::TBreakController& TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10e27050 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10e27150 ?SetLength@?$TArray@UTBreakController@ChunkSystem@@@@QAEXHABUTBreakController@ChunkSystem@@@Z
template void TArray<ChunkSystem::TBreakController>::SetLength(int, ChunkSystem::TBreakController const&);
// FUNCTION: SHH 0x10e27280 ?Add@?$TArray@UTBreakController@ChunkSystem@@@@QAEHABUTBreakController@ChunkSystem@@@Z
template int TArray<ChunkSystem::TBreakController>::Add(ChunkSystem::TBreakController const&);
// FUNCTION: SHH 0x10e27460 ?Remove@?$TArray@UTBreakController@ChunkSystem@@@@QAE_NH@Z
template bool TArray<ChunkSystem::TBreakController>::Remove(int);
// FUNCTION: SHH 0x10e274d0 ??$rtti_cast@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@@@YAPAU?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ChunkSystem::TBreakController>* rtti_cast<TProperty_GroupList<ChunkSystem::TBreakController> >(TRTTI*);
// FUNCTION: SHH 0x10e27540 ?Erase@?$TArray@UTBreakController@ChunkSystem@@@@QAEXPAUTBreakController@ChunkSystem@@0@Z
template void TArray<ChunkSystem::TBreakController>::Erase(ChunkSystem::TBreakController*, ChunkSystem::TBreakController*);
// FUNCTION: SHH 0x10e27640 ?Expand@?$TArray@UTBreakController@ChunkSystem@@@@AAEXH@Z
template void TArray<ChunkSystem::TBreakController>::Expand(int);
// FUNCTION: SHH 0x10e276e0 ?MoveToNewBuffer@?$TArray@UTBreakController@ChunkSystem@@@@AAEXXZ
template void TArray<ChunkSystem::TBreakController>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e277d0 ?SetAllocLength@?$TArray@UTBreakController@ChunkSystem@@@@QAEXH@Z
template void TArray<ChunkSystem::TBreakController>::SetAllocLength(int);
// FUNCTION: SHH 0x10e279b0 ?Allocate@?$TArray@UTBreakController@ChunkSystem@@@@CAPAUTBreakController@ChunkSystem@@H@Z
template ChunkSystem::TBreakController* TArray<ChunkSystem::TBreakController>::Allocate(int);
// FUNCTION: SHH 0x10e26160 ??_E?$TArray@UTBreakController@ChunkSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e270d0 ??_G?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e25bc0 ??_GIBossBreakable@@UAEPAXI@Z
// FUNCTION: SHH 0x10e27ac0 ?CreateInstance@?$TScriptDefTemplate@UIBossBreakable@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e27c40 ?GetTypeInfo@?$TScriptDefTemplate@UIBossBreakable@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e27c70 ?CreateDefaultInstance@?$TScriptDefTemplate@UIBossBreakable@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e27e10 ??_G?$TScriptDefTemplate@UIBossBreakable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e262f0 ??$Prop_AddGrpList__@UTBreakController@ChunkSystem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTBreakController@ChunkSystem@@@@FG0H@Z
// FUNCTION: SHH 0x10e27110 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e27a00 ??$Move@PAUTBreakController@ChunkSystem@@PAU12@@opt@@YAXPAUTBreakController@ChunkSystem@@00@Z
