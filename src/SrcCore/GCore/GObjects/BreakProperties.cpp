#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include <Slayer\standard\TProperty.h>
#include <Slayer\standard\TPropertySystem.h>
#include "BreakProperties.h"
#include "ChunkMeshTemplate.h"
#include "StdSequenceOptimizers.hpp"
#include "IObject.h"
using namespace ChunkSystem;
#include "InstanceManager.h"
#include "StdSimple.h"
#include "StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
// include: c:\slayer\PC
#include "ChunkSystem.h"
#include "TInstRenderData.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "GO.h"
#include "XMLHeader.h"





// Starts without any chunk meshes.
TBreakChunkTrait::TBreakChunkTrait() // FUNCTION: SHH 0x104fc820
	: m_distributeInVolume(false) {}

// Releases the meshes of all chunk templates.
TBreakChunkTrait::~TBreakChunkTrait() // FUNCTION: SHH 0x104fc8b0
{
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].Cleanup();
	}
}

// Exposes the chunk meshes and their shared physics. The volume option is stored but never used.
void TBreakChunkTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104fc970 // Verify property group formatting and the mesh list instantiation.
{	pScriptDef->Prop_AddGrpList_("Mesh Templates", m_meshTemplates, 8, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddGrp_("Physics", m_physicsProps, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddBool("Distribute Throughout Volume", m_distributeInVolume, 2);
}

// Adds a model file as another set of chunks to break into.
void TBreakChunkTrait::AddMeshTemplate(const TString& chunkFile) // FUNCTION: SHH 0x104fca50 // Verify mesh-spec assignment and temporary destruction.
{	TChunkMeshTemplate toAdd;
	TGMMeshSpec spec;
	spec.m_file.Set(chunkFile);
	toAdd.SetMeshSpec(spec);
	m_meshTemplates.Add(toAdd);
}

// Loads the chunk models and their effects ahead of time.
void TBreakChunkTrait::PreCache() // FUNCTION: SHH 0x104fcb20
{
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].PreCache();

		IStandard->base.pIF->pRes->PreCache(m_meshTemplates[i].GetMeshSpec().m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
	}
}

// Loads the chunk meshes for this object. Returns false if none of them could be loaded.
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

// Releases the meshes of all chunk templates.
void TBreakChunkTrait::Cleanup() // FUNCTION: SHH 0x104fcc80
{
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].Cleanup();
	}
}
// Spawns every chunk at the object's position and pushes them off with the velocity of the impact.
void TBreakChunkTrait::Break(const TGDamage& damage) // FUNCTION: SHH 0x104fccd0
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

// Does nothing: this object only breaks as a whole.
void TBreakChunkTrait::TakeDamage(const TGDamage& damage) // FUNCTION: SHH 0x104fce80
{
}
// Starts with 50 health per chunk and pushes that follow the hit instead of going outward.
TMultiStageBreakChunkTrait::TMultiStageBreakChunkTrait() // FUNCTION: SHH 0x104fce90
	: m_applyOutwardVelocity(false), m_impactVelocityScalar(1.0f), m_startingChunkHealth(50.0f) {}

// Does not release the meshes of the chunk templates, unlike the destructor of TBreakChunkTrait.
TMultiStageBreakChunkTrait::~TMultiStageBreakChunkTrait() // FUNCTION: SHH 0x104fcf50
{
}

// Exposes the chunk health, kind of push, chunk meshes and physics. The impact velocity scalar is never used.
void TMultiStageBreakChunkTrait::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104fcff0 // Verify property group formatting and the mesh list instantiation.
{	pScriptDef->Prop_AddBool("Apply Outward Velocity?", m_applyOutwardVelocity, 0);
	pScriptDef->Prop_AddFlt("Impact Velocity Scalar", m_impactVelocityScalar, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddFlt("Chunk Health", m_startingChunkHealth, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddGrpList_("Mesh Templates", m_meshTemplates, 8, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddGrp_("Physics", m_physicsProps, 0, __FILE__, __LINE__);
}

// Loads the chunk models and their effects ahead of time.
void TMultiStageBreakChunkTrait::PreCache() // FUNCTION: SHH 0x104fd130
{
	for (int i = 0; i < m_meshTemplates.Length(); ++i)
	{
		m_meshTemplates[i].PreCache();

		IStandard->base.pIF->pRes->PreCache(m_meshTemplates[i].GetMeshSpec().m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
	}
}

// Builds the object from frozen chunks with their own health. False if no chunk mesh could be loaded.
bool TMultiStageBreakChunkTrait::Init(IObject* pParent) // FUNCTION: SHH 0x104fd1f0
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

// Does nothing: the chunks come off one by one in TakeDamage().
void TMultiStageBreakChunkTrait::Break(const TGDamage& damage) // FUNCTION: SHH 0x104fd470
{
}



static const float s_outwardForceMin = 300.0f;
static const float s_outwardForceMax = 600.0f;
void TMultiStageBreakChunkTrait::TakeDamage(const TGDamage& damage) // FUNCTION: SHH 0x104fd480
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
						TVector origin = m_pParent->Mtx_GetWorld().rl;
						TVector outward = damage.vImpactPoint - origin;
						outward.y = 0.0f;
						float force = TGO::RandInRange(s_outwardForceMin, s_outwardForceMax);
						outward = outward.Normal() * force;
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

// Returns the health of all chunks together in percent of the full amount. Broken chunks can count below 0.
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







// Starts unbroken, with no break type and no damage thresholds.
TBreakController::TBreakController() // FUNCTION: SHH 0x104fd9c0
	: m_broken(false), m_triggerDamage(0.0f), m_damageThreshold(0.0f)
{ SetTrait(TBreakTrait::TYPE_None); }

// Deletes the break type's data. Only the "Chunks" type releases its chunk meshes first.
TBreakController::~TBreakController() // FUNCTION: SHH 0x104fda40
{
	Cleanup();
	SetTrait(static_cast<TBreakTrait::TType>(-1));
}
// Exposes the choice of break type with its settings, the trigger damage and the damage threshold.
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

// Loads what the break type needs ahead of time. Does nothing without one.
void TBreakController::PreCache() // FUNCTION: SHH 0x104fdc00
{
	if (GetData()) { GetData()->PreCache(); }
}

// Releases the chunk meshes of the "Chunks" type. The "MultiStage Mesh" type keeps its meshes.
void TBreakController::Cleanup() // FUNCTION: SHH 0x104fdc40
{
	if (GetData()) { GetData()->Cleanup(); }
}

// Prepares the break type for this object. Returns false if there is none or it has nothing to show.
bool TBreakController::Init(IObject* pParent) // FUNCTION: SHH 0x104fdc80 // Verify the controller accessor and conditional result.
{
	if (GetData()) return GetData()->Init(pParent);
	return false;
}


// Breaks a "Chunks" object; a "MultiStage Mesh" only stops losing chunks. False if already broken or typeless.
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
// Passes damage on to the break type as long as the object isn't broken.
void TBreakController::TakeDamage(const TGDamage& damage) // FUNCTION: SHH 0x104fdd20
{
	TBreakTrait* pTrait = GetData();
	if (pTrait && !m_broken) { pTrait->TakeDamage(damage); }
}


// Makes up the damage for breaking an object without a real hit, for example when it is triggered. It has the
// "Trigger Damage" amount, sits at the object's position and has no velocity.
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
// Deletes the data of the current break type and creates the default data of the new one.
void TBreakController::SetTrait(TBreakTrait::TType trait) // FUNCTION: SHH 0x104fde00
{
	switch (m_nTrait)
	{
	case TBreakTrait::TYPE_None: m_pData = 0; break;
	case TBreakTrait::TYPE_Chunk: TBreakChunkTrait::Destructor(m_pData); m_pData = 0; break;
	case TBreakTrait::TYPE_MultiStageChunk: TMultiStageBreakChunkTrait::Destructor(m_pData); m_pData = 0; break;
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

// Lets the break type add its meshes to the preview in the editor.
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

// FUNCTION: SHH 0x104fed40 ??1?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAE@XZ

// FUNCTION: SHH 0x104fee40 ?OnHeapSwitch@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEXXZ

// FUNCTION: SHH 0x104fee80 ?OnHeapReset@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEXXZ

// FUNCTION: SHH 0x104ff240 ?At@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEAAUTChunkMeshTemplate@ChunkSystem@@H@Z

// FUNCTION: SHH 0x104ff340 ?Expand@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@AAEXH@Z

// FUNCTION: SHH 0x104ff460 ??$Destroy@PAUTChunkMeshTemplate@ChunkSystem@@@opt@@YAXPAUTChunkMeshTemplate@ChunkSystem@@0@Z

// FUNCTION: SHH 0x104ff7e0 ??1?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAE@XZ

// FUNCTION: SHH 0x104ff800 ?GetTypeInfo@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ff830 ?IsTypeOf@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x104ff8b0 ?GetParentTypeInfo@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ff8e0 ?GetTypeName@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEPBDXZ

// FUNCTION: SHH 0x104ff900 ?NewProperty@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x104ff9e0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x104ffa10 ?GetValue@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAUTChunkMeshTemplate@ChunkSystem@@QAXF@Z

// FUNCTION: SHH 0x104ffbe0 ?SerializeList@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x104ffd40 ?SerializeItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x104ffda0 ?ConstrainItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x104ffde0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x104ffe90 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z

// FUNCTION: SHH 0x104fff80 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z

// FUNCTION: SHH 0x104fffc0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z

// FUNCTION: SHH 0x10500000 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x10500060 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x105000e0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z

// FUNCTION: SHH 0x105002b0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x10500500 ?Remove@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAE_NH@Z

// FUNCTION: SHH 0x10500570 ?SetAllocLength@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEXH@Z

// FUNCTION: SHH 0x105006f0 ?Allocate@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@CAPAUTChunkMeshTemplate@ChunkSystem@@H@Z

// FUNCTION: SHH 0x10500a10 ??$rtti_cast@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@@@YAPAU?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x104ff1c0 ??_E?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ffab0 ?SetValue@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEXPAXABQAUTChunkMeshTemplate@ChunkSystem@@F@Z


// FUNCTION: SHH 0x104ff3e0 ?MoveToNewBuffer@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@AAEXXZ

// FUNCTION: SHH 0x105003b0 ?SetLength@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEXHABUTChunkMeshTemplate@ChunkSystem@@@Z


// FUNCTION: SHH 0x10500330 ??_G?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104fecb0 ??1?$TControllerInterface@W4TType@TBreakTrait@ChunkSystem@@U23@@@QAE@XZ

// FUNCTION: SHH 0x104fef50 ?Add@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEHABUTChunkMeshTemplate@ChunkSystem@@@Z

// FUNCTION: SHH 0x104ff4c0 ??$Prop_AddGrpList__@UTChunkMeshTemplate@ChunkSystem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@FG0H@Z // Verify the chunk mesh group-list instantiation.
// FUNCTION: SHH 0x10500190 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAX@Z

// FUNCTION: SHH 0x105001f0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTChunkMeshTemplate@ChunkSystem@@QAXF@Z

// FUNCTION: SHH 0x10500370 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z // Verify the group-list deleting destructor.
// FUNCTION: SHH 0x10500810 ??$Prop_Controller_Add__@UTBreakChunkTrait@ChunkSystem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTBreakChunkTrait@ChunkSystem@@P6APAXXZP6AXPAX@Z0H@Z // Verify the chunk controller instantiation.
// FUNCTION: SHH 0x10500910 ??$Prop_Controller_Add__@UTMultiStageBreakChunkTrait@ChunkSystem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTMultiStageBreakChunkTrait@ChunkSystem@@P6APAXXZP6AXPAX@Z0H@Z // Verify the multi-stage controller instantiation.
// FUNCTION: SHH 0x10500a80 ?Erase@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEXPAUTChunkMeshTemplate@ChunkSystem@@0@Z // Verify the shared template with this element type.


// FUNCTION: SHH 0x104feaf0 ?Constructor@?$TControllerItemInterface@UTBreakChunkTrait@ChunkSystem@@@@SAPAUTBreakChunkTrait@ChunkSystem@@XZ

// FUNCTION: SHH 0x104feb80 ?Destructor@?$TControllerItemInterface@UTBreakChunkTrait@ChunkSystem@@@@SAXPAX@Z

// FUNCTION: SHH 0x104febd0 ?Constructor@?$TControllerItemInterface@UTMultiStageBreakChunkTrait@ChunkSystem@@@@SAPAUTMultiStageBreakChunkTrait@ChunkSystem@@XZ

// FUNCTION: SHH 0x104fec60 ?Destructor@?$TControllerItemInterface@UTMultiStageBreakChunkTrait@ChunkSystem@@@@SAXPAX@Z

// FUNCTION: SHH 0x104ff200 ?PropConstructor@?$TControllerItemInterface@UTBreakChunkTrait@ChunkSystem@@@@SAPAXXZ

// FUNCTION: SHH 0x104ff220 ?PropConstructor@?$TControllerItemInterface@UTMultiStageBreakChunkTrait@ChunkSystem@@@@SAPAXXZ


// FUNCTION: SHH 0x104fea00 ??0TGDamage@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10500740 ??$UninitializedCopy@PAUTChunkMeshTemplate@ChunkSystem@@PAU12@@opt@@YAXPAUTChunkMeshTemplate@ChunkSystem@@00@Z
// FUNCTION: SHH 0x10500b80 ??$MoveOpt@PAUTChunkMeshTemplate@ChunkSystem@@PAU12@@detail@opt@@YAXPAUTChunkMeshTemplate@ChunkSystem@@00U?$IsPODTag@$0A@@01@@Z
