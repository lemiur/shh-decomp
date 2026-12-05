#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "BreakProperties.h"
#include "ChunkMeshTemplate.h"
#include "StdSequenceOptimizers.hpp"
#include "IObject.h"
using namespace ChunkSystem;
#include "InstanceManager.h"
#include "StdSimple.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
// include: c:\slayer\PC
#include "ChunkSystem.h"
#include "TInstRenderData.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "GO.h"









TBreakChunkTrait::TBreakChunkTrait() // FUNCTION: SHH 0x104fc820
	: m_distributeInVolume(false) {}


TBreakChunkTrait::~TBreakChunkTrait() // FUNCTION: SHH 0x104fc8b0
{
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].Cleanup();
	}
}


void TBreakChunkTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104fc970 // Verify property group formatting and the mesh list instantiation.
{	pScriptDef->Prop_AddGrpList_("Mesh Templates", m_meshTemplates, 8, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddGrp_("Physics", m_physicsProps, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddBool("Distribute Throughout Volume", m_distributeInVolume, 2);
}


void TBreakChunkTrait::AddMeshTemplate(const TString& chunkFile) // FUNCTION: SHH 0x104fca50 // Verify mesh-spec assignment and temporary destruction.
{	TChunkMeshTemplate toAdd;
	TGMMeshSpec spec;
	spec.m_file.Set(chunkFile);
	toAdd.SetMeshSpec(spec);
	m_meshTemplates.Add(toAdd);
}


void TBreakChunkTrait::PreCache() // STUB: SHH 0x104fcb20 // TFileName stack alignment [ebp-0x50] vs retail [ebp-0x4e] (187/187, 98.9%).
{
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].PreCache();
		TFileName fileName(m_meshTemplates[i].GetMeshSpec().m_file.GetFile(REMOVE_EXT), LOWERCASE);
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_MODEL, 0);
	}
}


bool TBreakChunkTrait::Init(IObject* pParent) // FUNCTION: SHH 0x104fcbe0
{
	if (!TBreakTrait::Init(pParent))
		return false;

	bool success = false;
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].SetSegment(pParent->m_assignedToStreamGroup);
		success |= m_meshTemplates[i].Init();
	}

	return success;
}


void TBreakChunkTrait::Cleanup() // FUNCTION: SHH 0x104fcc80
{
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].Cleanup();
	}
}

void TBreakChunkTrait::Break(const TGDamage& damage) // STUB: SHH 0x104fccd0 // 4-byte frame diff (sub esp 0x38 vs 0x3c; 419/419, 98.3%).
{	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		TChunkMeshTemplate& meshTemplate = m_meshTemplates[i];
		for (int j = 0, numMeshes = meshTemplate.GetNumMeshes(); j < numMeshes; ++j)
		{
			TSpawningChunk chunk = IChunkSystemManager::Instance()->ChunkSpawnBegin();
			chunk.Inst()->m_commonProps = &m_physicsProps;
			chunk.Inst()->m_position = m_pParent->Mtx_GetWorld().rl;
			chunk.Inst()->m_orientation.Set(m_pParent->Mtx_GetWorld());
			chunk.Inst()->m_velocity.Zero();
			meshTemplate.SetupChunk(chunk.Inst(), j, damage.pObject);
			TChunk* c = chunk.Inst();
			IChunkSystemManager::Instance()->ChunkSpawnEnd(chunk);
			c->GetPhysicsRep()->ApplyLinearImpulse(damage.vImpactVelocity);
		}
	}
}


void TBreakChunkTrait::TakeDamage(const TGDamage& damage) // FUNCTION: SHH 0x104fce80
{
}

TMultiStageBreakChunkTrait::TMultiStageBreakChunkTrait() // FUNCTION: SHH 0x104fce90
	: m_applyOutwardVelocity(false), m_impactVelocityScalar(1.0f), m_startingChunkHealth(50.0f) {}


TMultiStageBreakChunkTrait::~TMultiStageBreakChunkTrait() // FUNCTION: SHH 0x104fcf50
{
}


void TMultiStageBreakChunkTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104fcff0 // Verify property group formatting and the mesh list instantiation.
{	pScriptDef->Prop_AddBool("Apply Outward Velocity?", m_applyOutwardVelocity, 0);
	pScriptDef->Prop_AddFlt("Impact Velocity Scalar", m_impactVelocityScalar, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddFlt("Chunk Health", m_startingChunkHealth, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddGrpList_("Mesh Templates", m_meshTemplates, 8, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddGrp_("Physics", m_physicsProps, 0, __FILE__, __LINE__);
}


void TMultiStageBreakChunkTrait::PreCache() // STUB: SHH 0x104fd130 // TFileName stack alignment [ebp-0x50] vs retail [ebp-0x4e] (187/187, 98.9%).
{
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].PreCache();
		TFileName fileName(m_meshTemplates[i].GetMeshSpec().m_file.GetFile(REMOVE_EXT), LOWERCASE);
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_MODEL, 0);
	}
}


bool TMultiStageBreakChunkTrait::Init(IObject* pParent) // STUB: SHH 0x104fd1f0 // 4-byte frame diff (sub esp 0x54 vs 0x58; 640/640, 95.5%).
{
	if (!TBreakTrait::Init(pParent))
		return false;

	bool success = false;
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		TChunkMeshTemplate& meshTemplate = m_meshTemplates[i];
		meshTemplate.GetChunkProps().m_chunkFlags |= 0x20;
		if (m_meshTemplates[i].Init())
		{
			success |= true;
			for (int j = 0, numMeshes = meshTemplate.GetNumMeshes(); j < numMeshes; ++j)
			{
				TSpawningChunk chunk = IChunkSystemManager::Instance()->ChunkSpawnBegin();
				chunk.Inst()->m_commonProps = &m_physicsProps;
				chunk.Inst()->m_position = m_pParent->Mtx_GetWorld().rl;
				chunk.Inst()->m_orientation.Set(m_pParent->Mtx_GetWorld());
				chunk.Inst()->m_velocity.Zero();
				meshTemplate.SetupChunk(chunk.Inst(), j, 0);
				TChunk* c = chunk.Inst();
				IChunkSystemManager::Instance()->ChunkSpawnEnd(chunk);
				c->m_owner = pParent;
				m_chunks.Add(c);
			}
		}
	}

	if (!m_chunks.IsEmpty())
	{
		m_chunkHealths.Reserve(m_chunks.Length());
		for (int i = 0; i < m_chunks.Length(); ++i)
		{
			m_chunkHealths.Add(m_startingChunkHealth);
		}
	}

	return success;
}


void TMultiStageBreakChunkTrait::Break(const TGDamage& damage) // FUNCTION: SHH 0x104fd470
{
}





void TMultiStageBreakChunkTrait::TakeDamage(const TGDamage& damage) // STUB: SHH 0x104fd480 // StdMathVector.h TVector::Normal() inlines here instead of retail out-of-line call.
{	if (damage.m_physicsRep)
	{
		for (int i = 0; i < m_chunks.Length(); ++i)
		{
			if (damage.m_physicsRep == m_chunks[i]->GetPhysicsRep())
			{
				m_chunkHealths[i] -= damage.damage;
				if (m_chunkHealths[i] <= 0.0)
				{
					m_chunks[i]->Freeze(false);
					m_chunks[i]->GetPhysicsRep()->SetMotionType(physics::TRigidBodyProps::Dynamic);
					if (m_applyOutwardVelocity)
					{
						TVector outward = damage.vImpactPoint - TVector(m_pParent->Mtx_GetWorld().rl);
						outward.y = 0.0f;
						outward = outward.Normal() * TGO::RandInRange(300.0f, 600.0f);
						m_chunks[i]->GetPhysicsRep()->ApplyLinearImpulse(outward);
					}
					else
					{
						m_chunks[i]->GetPhysicsRep()->ApplyPointImpulse(damage.vImpactVelocity, damage.vImpactPoint);
					}
				}
			}
		}
	}
}


void TMultiStageBreakChunkTrait::SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x104fd750
{	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		TGMMeshSpec& meshSpec = m_meshTemplates[i].GetMeshSpec();
		if (meshSpec.m_file.GetFile(REMOVE_EXT))
		{
			TInstRenderDataMesh* pRenderData = new TInstRenderDataMesh(meshSpec.m_file.GetPath(), meshSpec.m_file.GetFile(REMOVE_EXT), false, 0);
			if (!meshSpec.m_baseMeshName.IsEmpty())
				pRenderData->subName = meshSpec.m_baseMeshName;
			renderList.Add(pRenderData);
		}
	}
}


float TMultiStageBreakChunkTrait::GetTotalHealthPercent() const // FUNCTION: SHH 0x104fd910
{
	float maxHealth = static_cast<float>(m_chunks.Length()) * m_startingChunkHealth;
	float health = 0.0f;
	const float* chunkHealth;

	for (chunkHealth = m_chunkHealths.Begin(); chunkHealth != m_chunkHealths.End(); ++chunkHealth)
	{
		health += *chunkHealth;
	}

	return (health / maxHealth) * 100.0;
}








TBreakController::TBreakController() // FUNCTION: SHH 0x104fd9c0
	: m_broken(false), m_triggerDamage(0.0f), m_damageThreshold(0.0f)
{ SetTrait(TBreakTrait::TYPE_None); }


TBreakController::~TBreakController() // FUNCTION: SHH 0x104fda40
{
	Cleanup();
	SetTrait(static_cast<TBreakTrait::TType>(-1));
}

void TBreakController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104fda90
{	pScriptDef->Prop_Controller_Begin_("Break Type?", reinterpret_cast<TControllerInterface<int, void>&>(*this), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");

	TBreakChunkTrait tBreakChunkTrait;
	pScriptDef->Prop_Controller_Add_("Chunks", tBreakChunkTrait, __FILE__, __LINE__);

	TMultiStageBreakChunkTrait tMultiStageBreakChunkTrait;
	pScriptDef->Prop_Controller_Add_("MultiStage Mesh", tMultiStageBreakChunkTrait, __FILE__, __LINE__);

	pScriptDef->Prop_Controller_End();
	pScriptDef->Prop_AddFlt("Trigger Damage", m_triggerDamage, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddFlt("Damage Threshold", m_damageThreshold, 0, 0.0f, 1e38f);
}


void TBreakController::PreCache() // FUNCTION: SHH 0x104fdc00
{
	if (GetData()) { GetData()->PreCache(); }
}


void TBreakController::Cleanup() // FUNCTION: SHH 0x104fdc40
{
	if (GetData()) { GetData()->Cleanup(); }
}


bool TBreakController::Init(IObject* pParent) // FUNCTION: SHH 0x104fdc80 // Verify the controller accessor and conditional result.
{
	if (GetData()) return GetData()->Init(pParent);
	return false;
}



bool TBreakController::Break(const TGDamage& damage) // FUNCTION: SHH 0x104fdcd0
{
	TBreakTrait* pTrait = GetData(); if (pTrait && !m_broken)
	{
		pTrait->Break(damage);
		m_broken = true;
		return true;
	}

	return false;
}

void TBreakController::TakeDamage(const TGDamage& damage) // FUNCTION: SHH 0x104fdd20
{
	TBreakTrait* pTrait = GetData();
	if (pTrait && !m_broken) { pTrait->TakeDamage(damage); }
}




TGDamage TBreakController::CreateBreakDamage(IObject* parent, IObject* instigator) const // FUNCTION: SHH 0x104fdd60
{
	TGDamage damage;
	damage.pObject = parent;
	damage.damage = m_triggerDamage;
	damage.pObjectAttacker = instigator;
	damage.vImpactPoint = parent->Mtx_GetWorld().rl;
	damage.vImpactVelocity.Zero();
	return damage;
}

void TBreakController::SetTrait(TBreakTrait::TType trait) // STUB: SHH 0x104fde00 // TControllerItemInterface::Destructor inline local slot order (287/287, 94.4%).
{
	switch (m_nTrait)
	{
	case TBreakTrait::TYPE_None: m_pData = 0; break;
	case TBreakTrait::TYPE_Chunk: TBreakChunkTrait::Destructor(GetData()); m_pData = 0; break;
	case TBreakTrait::TYPE_MultiStageChunk: TMultiStageBreakChunkTrait::Destructor(GetData()); m_pData = 0; break;
	default: m_pData = 0; break;
	}
	m_nTrait = trait;
	switch (m_nTrait)
	{
	case TBreakTrait::TYPE_None: m_pData = 0; break;
	case TBreakTrait::TYPE_Chunk: m_pData = TBreakChunkTrait::Constructor(); break;
	case TBreakTrait::TYPE_MultiStageChunk: m_pData = TMultiStageBreakChunkTrait::Constructor(); break;
	default: m_pData = 0; break;
	}
}


void TBreakController::SlayEd_QueryDrawInfo(IMesh* mesh, TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x104fdf20
{
	TBreakTrait* pTrait = GetData();
	if (pTrait) { pTrait->SlayEd_QueryDrawInfo(mesh, renderList); }
}

// FUNCTION: SHH 0x104fe6f0 ??_ETBreakTrait@ChunkSystem@@UAEPAXI@Z
// FUNCTION: SHH 0x104fe850 ??_GTBreakChunkTrait@ChunkSystem@@UAEPAXI@Z
// FUNCTION: SHH 0x104fe890 ??1TSharedPhysicsProperties@ChunkSystem@@QAE@XZ
// FUNCTION: SHH 0x104fe9c0 ??_ETMultiStageBreakChunkTrait@ChunkSystem@@UAEPAXI@Z

// FUNCTION: SHH 0x104fecc0 ??0?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAE@XZ
template TArray<ChunkSystem::TChunkMeshTemplate>::TArray();
// FUNCTION: SHH 0x104fed40 ??1?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAE@XZ
template TArray<ChunkSystem::TChunkMeshTemplate>::~TArray();
// FUNCTION: SHH 0x104fee40 ?OnHeapSwitch@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TChunkMeshTemplate>::OnHeapSwitch();
// FUNCTION: SHH 0x104fee80 ?OnHeapReset@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TChunkMeshTemplate>::OnHeapReset();
// FUNCTION: SHH 0x104ff240 ?At@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEAAUTChunkMeshTemplate@ChunkSystem@@H@Z
template ChunkSystem::TChunkMeshTemplate& TArray<ChunkSystem::TChunkMeshTemplate>::At(int);
// FUNCTION: SHH 0x104ff340 ?Expand@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@AAEXH@Z
template void TArray<ChunkSystem::TChunkMeshTemplate>::Expand(int);
// FUNCTION: SHH 0x104ff460 ??$Destroy@PAUTChunkMeshTemplate@ChunkSystem@@@opt@@YAXPAUTChunkMeshTemplate@ChunkSystem@@0@Z
template void opt::Destroy<ChunkSystem::TChunkMeshTemplate*>(ChunkSystem::TChunkMeshTemplate*, ChunkSystem::TChunkMeshTemplate*);
// FUNCTION: SHH 0x104ff7e0 ??1?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAE@XZ
template TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::~TProperty_GroupList();
// FUNCTION: SHH 0x104ff800 ?GetTypeInfo@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetTypeInfo()const ;
// FUNCTION: SHH 0x104ff830 ?IsTypeOf@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x104ff8b0 ?GetParentTypeInfo@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x104ff8e0 ?GetTypeName@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEPBDXZ
template char const* TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetTypeName();
// FUNCTION: SHH 0x104ff900 ?NewProperty@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::NewProperty()const ;
// FUNCTION: SHH 0x104ff9e0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x104ffa10 ?GetValue@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAUTChunkMeshTemplate@ChunkSystem@@QAXF@Z
template ChunkSystem::TChunkMeshTemplate* TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x104ffbe0 ?SerializeList@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x104ffd40 ?SerializeItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104ffda0 ?ConstrainItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXPAXF@Z
template void TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x104ffde0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::NewProperty()const ;
// FUNCTION: SHH 0x104ffe90 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x104fff80 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x104fffc0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10500000 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10500060 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105000e0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::Constrain(void*, short);
// FUNCTION: SHH 0x105002b0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10500500 ?Remove@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAE_NH@Z
template bool TArray<ChunkSystem::TChunkMeshTemplate>::Remove(int);
// FUNCTION: SHH 0x10500570 ?SetAllocLength@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEXH@Z
template void TArray<ChunkSystem::TChunkMeshTemplate>::SetAllocLength(int);
// FUNCTION: SHH 0x105006f0 ?Allocate@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@CAPAUTChunkMeshTemplate@ChunkSystem@@H@Z
template ChunkSystem::TChunkMeshTemplate* TArray<ChunkSystem::TChunkMeshTemplate>::Allocate(int);
// FUNCTION: SHH 0x10500a10 ??$rtti_cast@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@@@YAPAU?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>* rtti_cast<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate> >(TRTTI*);

// FUNCTION: SHH 0x104ff1c0 ??_E?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ffab0 ?SetValue@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEXPAXABQAUTChunkMeshTemplate@ChunkSystem@@F@Z
template void TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::SetValue(void*, ChunkSystem::TChunkMeshTemplate* const&, short);

// FUNCTION: SHH 0x104ff3e0 ?MoveToNewBuffer@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@AAEXXZ
template void TArray<ChunkSystem::TChunkMeshTemplate>::MoveToNewBuffer();
// FUNCTION: SHH 0x105003b0 ?SetLength@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEXHABUTChunkMeshTemplate@ChunkSystem@@@Z
template void TArray<ChunkSystem::TChunkMeshTemplate>::SetLength(int, ChunkSystem::TChunkMeshTemplate const&);

// FUNCTION: SHH 0x10500330 ??_G?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104fecb0 ??1?$TControllerInterface@W4TType@TBreakTrait@ChunkSystem@@U23@@@QAE@XZ
template TControllerInterface<ChunkSystem::TBreakTrait::TType, ChunkSystem::TBreakTrait>::~TControllerInterface();
// STUB: SHH 0x104fef50 ?Add@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEHABUTChunkMeshTemplate@ChunkSystem@@@Z // Verify the shared template with this element type.
template int TArray<ChunkSystem::TChunkMeshTemplate>::Add(ChunkSystem::TChunkMeshTemplate const&);
// FUNCTION: SHH 0x104ff4c0 ??$Prop_AddGrpList__@UTChunkMeshTemplate@ChunkSystem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@FG0H@Z // Verify the chunk mesh group-list instantiation.
// STUB: SHH 0x10500190 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAX@Z // Verify the shared template with this element type.
template TArray<ChunkSystem::TChunkMeshTemplate>& TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::GetList(void* const)const ;
// STUB: SHH 0x105001f0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTChunkMeshTemplate@ChunkSystem@@QAXF@Z // Verify the shared template with this element type.
template ChunkSystem::TChunkMeshTemplate& TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10500370 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // Verify the group-list deleting destructor.
// FUNCTION: SHH 0x10500810 ??$Prop_Controller_Add__@UTBreakChunkTrait@ChunkSystem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTBreakChunkTrait@ChunkSystem@@P6APAXXZP6AXPAX@Z0H@Z // Verify the chunk controller instantiation.
// FUNCTION: SHH 0x10500910 ??$Prop_Controller_Add__@UTMultiStageBreakChunkTrait@ChunkSystem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTMultiStageBreakChunkTrait@ChunkSystem@@P6APAXXZP6AXPAX@Z0H@Z // Verify the multi-stage controller instantiation.
// STUB: SHH 0x10500a80 ?Erase@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEXPAUTChunkMeshTemplate@ChunkSystem@@0@Z // Verify the shared template with this element type.
template void TArray<ChunkSystem::TChunkMeshTemplate>::Erase(ChunkSystem::TChunkMeshTemplate*, ChunkSystem::TChunkMeshTemplate*);

// FUNCTION: SHH 0x104feaf0 ?Constructor@?$TControllerItemInterface@UTBreakChunkTrait@ChunkSystem@@@@SAPAUTBreakChunkTrait@ChunkSystem@@XZ
template ChunkSystem::TBreakChunkTrait* TControllerItemInterface<ChunkSystem::TBreakChunkTrait>::Constructor();
// FUNCTION: SHH 0x104feb80 ?Destructor@?$TControllerItemInterface@UTBreakChunkTrait@ChunkSystem@@@@SAXPAX@Z
template void TControllerItemInterface<ChunkSystem::TBreakChunkTrait>::Destructor(void*);
// FUNCTION: SHH 0x104febd0 ?Constructor@?$TControllerItemInterface@UTMultiStageBreakChunkTrait@ChunkSystem@@@@SAPAUTMultiStageBreakChunkTrait@ChunkSystem@@XZ
template ChunkSystem::TMultiStageBreakChunkTrait* TControllerItemInterface<ChunkSystem::TMultiStageBreakChunkTrait>::Constructor();
// FUNCTION: SHH 0x104fec60 ?Destructor@?$TControllerItemInterface@UTMultiStageBreakChunkTrait@ChunkSystem@@@@SAXPAX@Z
template void TControllerItemInterface<ChunkSystem::TMultiStageBreakChunkTrait>::Destructor(void*);
// FUNCTION: SHH 0x104ff200 ?PropConstructor@?$TControllerItemInterface@UTBreakChunkTrait@ChunkSystem@@@@SAPAXXZ
template void* TControllerItemInterface<ChunkSystem::TBreakChunkTrait>::PropConstructor();
// FUNCTION: SHH 0x104ff220 ?PropConstructor@?$TControllerItemInterface@UTMultiStageBreakChunkTrait@ChunkSystem@@@@SAPAXXZ
template void* TControllerItemInterface<ChunkSystem::TMultiStageBreakChunkTrait>::PropConstructor();

// FUNCTION: SHH 0x104fea00 ??0TGDamage@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10500740 ??$UninitializedCopy@PAUTChunkMeshTemplate@ChunkSystem@@PAU12@@opt@@YAXPAUTChunkMeshTemplate@ChunkSystem@@00@Z
