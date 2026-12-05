#include "StdDynArray.hpp"
#include "IMesh.h"
#include "MeshProperties.h"
#include "StdRTTI.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "StdSimple.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/StdGlobal/EGlobalPhysicsClasses.h"
#include "../THavokRagdollManager.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"

#include "TargetFinder.h"
#include "IProjectileManager.h"
#include "IStreamedCinematicManager.h"
#include "../../GScriptCore/ProjectileMacro.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"

INSTANCE_IMPLEMENT(IMesh, IEntity) // FUNCTION: SHH 0x104185c0 // FUNCTION: SHH 0x104185d0 // FUNCTION: SHH 0x104185e0 // FUNCTION: SHH 0x104185f0 // FUNCTION: SHH 0x10418600

void IMesh::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10419070
{
	if (TGO::RunningEngine())
	{
		m_MyClassName.Set(GetCollisionFilterMapName(m_myClass));
	}
	else if (m_MyClassName.IsEmpty())
	{
		m_MyClassName.Set(GetCollisionFilterMapName(m_myClass));
	}

	IObject::SerializeProperties(aArchive);
}

void IMesh::InitBounds() // FUNCTION: SHH 0x10419400
{
	if (m_bHasCollision)
	{
		if (!m_pMesh->GetRagdollMgr() || !m_pMesh->GetRagdollMgr()->GetRagdoll())
		{
			InitBounds(this, m_pMesh, m_myClass, 3, false, m_AutoGenerateBounds);
		}
	}
}

bool IMesh::UsesPropertyType(mesh::TPropertiesBaseContainer* container) const // FUNCTION: SHH 0x1041a0c0
{
	return StrICmp(container->GetTypeName(), "TPropertiesBaseContainer") == 0;
}

mesh::TPropertiesBaseContainer* IMesh::ConstructContainer(const char* name) // FUNCTION: SHH 0x1041a0f0
{
	if (StrICmp(name, "TPropertiesBaseContainer") == 0)
		return new mesh::TPropertiesBaseContainer;
	return 0;
}

IMesh::~IMesh() // FUNCTION: SHH 0x1041a180
{
	if (IStandard->base.pIF->pStreamMgr)
	{
		IStandard->base.pIF->pStreamMgr->RemoveInstanceCallbacks(this);
	}
	DeleteMeshes();
	delete m_pMesh;
	m_pMesh = 0;
	delete[] m_pInitFailMessage;
	m_pInitFailMessage = 0;
}

TGMMesh* IMesh::Mesh() // FUNCTION: SHH 0x1041a340
{
	return m_pMesh;
}

bool IMesh::IsMeshNamed(const char* pName) // FUNCTION: SHH 0x1041a360 // Awaiting byte verification of the boolean return branches.
{
	if (StrICmp(mesh.m_file.GetFile(REMOVE_EXT), pName) == 0)
		return true;
	return false;
}

void IMesh::Event_Delete() // FUNCTION: SHH 0x1041a3a0
{
	if (IStandard->base.pIF->pStreamMgr)
	{
		IStandard->base.pIF->pStreamMgr->RemoveInstanceCallbacks(this);
	}
	IObject::Event_Delete();
}

void IMesh::Object_Remove() // FUNCTION: SHH 0x1041a3e0
{
	if (IStandard->base.pIF->pStreamMgr)
	{
		IStandard->base.pIF->pStreamMgr->RemoveInstanceCallbacks(this);
	}
	IObject::Object_Remove();
	if (IStandard->base.pIF->pStaticParams->dumpData && m_pMesh)
	{
		if (!PlayingCinematic())
		{
			delete m_pMesh;
		}
		else
		{
			IStreamedCinematicManager::AddDeletableMesh(m_pMesh);
		}
		m_pMesh = 0;
	}
}

void IMesh::InitProperties() // FUNCTION: SHH 0x1041a4b0
{
	if (!m_overrideMeshProperties)
	{
		SetMeshProperties(m_meshPropertiesIndex - 1);
	}
}

float IMesh::GetInitialHealth() // FUNCTION: SHH 0x1041a4f0
{
	return m_health.max;
}

void IMesh::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1041a510
{
	TMatrix4 temp(input);
	TMatrix4 scaleMat(true);
	TVector offset = temp.rl;

	temp.rl = TVector::ZERO;
	temp = scaleMat * temp;
	temp.rl = offset;

	IObject::Mtx_SetWorld(temp, bUpdateRigidBodies);
}

void IMesh::PostLoadMesh() // FUNCTION: SHH 0x1041aae0
{
}

void IMesh::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // FUNCTION: SHH 0x1041aaf0
{
	IObject::GetAsTarget(aProspect, pTriggerer, aTransform);

	if (m_breakController.Breakable() && m_bAllowBreak)
	{
		aProspect.type |= GTARGETTYPE_BREAKABLE;
	}
}

void IMesh::SlayEd_Init() // FUNCTION: SHH 0x1041ab50
{
	static_cast<IMeshVariationManager*>(IMeshVariationManager::GetSingleton())->GetVariationNamesForMesh(this, m_dVariationNames);
	if (m_dVariationNames.Length())
	{
		if (m_idsVariationName.IsEmpty() || !m_dVariationNames.Contains(m_idsVariationName))
		{
			m_idsVariationName = TIDStringLiteral("Default");
		}
	}
	else
	{
		m_idsVariationName = TIDStringLiteral("Default");
	}
}

void IMesh::PreCache() // FUNCTION: SHH 0x1041ac90
{
	IStandard->base.pIF->pRes->PreCache(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);

	TFileName attachmentXMLFile(mesh.m_file.GetFile(REMOVE_EXT), LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_BINARY_GAT))
	{
		IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_BINARY_GAT, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_GAT))
	{
		IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_GAT, 0);
	}

	if (IStandard->base.pIF->pRes->QueryResourceExists(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL))
	{
		IStandard->base.pIF->pRes->PreCache(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL, 0);
	}

	m_breakController.PreCache();
}

void IMesh::SetVisible(bool Enable) // FUNCTION: SHH 0x1041b7c0
{
	if (!m_meshLinks.Length())
	{
		if (m_pMesh && m_pMesh->m_pModel.IsResourceValid())
			m_pMesh->m_pModel->SetVisible(Enable);
	}
	else if (Enable)
	{
		for (int i = 0; i < m_meshLinks.Length(); ++i)
			m_meshLinks[i].m_ref->ClearGhostingStateFlag();
	}
	else
	{
		for (int i = 0; i < m_meshLinks.Length(); ++i)
			m_meshLinks[i].m_ref->SetGhostingStateFlag();
	}
}

void IMesh::Ghost() // FUNCTION: SHH 0x1041b920
{
	IObject::Ghost();
	SetVisible(false);
}

void IMesh::UnGhost() // FUNCTION: SHH 0x1041b940
{
	IObject::UnGhost();
	SetVisible(true);

	if (m_pMesh)
	{
		m_pMesh->Update_Base(Mtx_GetWorld(), TGO::GetElapsedTimeThisFrame(), Render_GetScale(), m_vRndBoundOffset);
	}
}

void IMesh::DeleteMeshes() // FUNCTION: SHH 0x1041c820 // Awaiting comparison of the reverse traversal and render-mesh deletion call.
{
	for (int i = m_meshLinks.Length() - 1; i >= 0; --i)
	{
		TSubMeshLink& link = m_meshLinks[i];
		link.m_ref->MarkForDeletion();
		m_meshLinks.Remove(i);
	}
}

void IMesh::UpdateMeshes() // FUNCTION: SHH 0x1041c890
{
	for (int i = 0; i < m_meshLinks.Length(); ++i)
	{
		IMesh::TSubMeshLink& link = m_meshLinks[i];

		if (link.m_physicsRep)
		{
			TMatrix4 world;
			link.m_physicsRep->CreateWorldTransform(world);
			link.m_ref->SetWorldTransform(world, TVector::ZERO);
		}
		else
		{
			link.m_ref->SetWorldTransform(Mtx_GetWorld(), TVector::ZERO);
		}
	}
}

void IMesh::SetMeshProperties(int index) // FUNCTION: SHH 0x1041c940
{
	m_props = mesh::TPropertiesBase();

	if (index >= 0)
	{
		const mesh::TPropertiesBaseContainer* pContainer = rtti_cast<const mesh::TPropertiesBaseContainer>(m_meshProperties.m_propList[index]);

		if (pContainer)
		{
			m_props = pContainer->m_props;
		}
	}
}

void IMesh::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // FUNCTION: SHH 0x1041cba0
{
	IObject::XML_Serialize(t);
}

bool IMesh::SlayEd_GetFlipState(bool& bFlipX, bool& bFlipY, bool& bFlipZ) // FUNCTION: SHH 0x1041ccd0
{
	return true;
}

void IMesh::SlayEd_SetFlipState(bool bFlipX, bool bFlipY, bool bFlipZ) // FUNCTION: SHH 0x1041cce0
{
}

bool IMesh::SlayEd_InitPhysics() // FUNCTION: SHH 0x1041ccf0
{
	if (!m_pMesh)
	{
		m_pMesh = new TGMMesh;
		m_pMesh->SlayEd_Load(mesh);
	}
	return true;
}

bool IMesh::SlayEd_DeInitPhysics() // FUNCTION: SHH 0x1041cda0
{
	if (m_physicsRep)
	{
		GetPhysics()->EnableAllCollision(false);
		delete m_physicsRep;
		m_physicsRep = 0;

		if (m_pMesh)
		{
			delete m_pMesh;
			m_pMesh = 0;
		}
		return true;
	}
	return false;
}

int IMesh::FindMeshPropertiesIndex() // FUNCTION: SHH 0x1041ca00
{
	TString meshName(mesh.m_file.GetFilePath(KEEP_EXT));
	for (int i = m_meshProperties.m_propList.Length() - 1; i >= 0; --i)
	{
		if (UsesPropertyType(m_meshProperties.m_propList[i]) && !m_meshProperties.m_propList[i]->m_props.m_path.IsEmpty())
		{
			TString propName(m_meshProperties.m_propList[i]->m_props.m_path);
			propName.Path_GetName();
			if (StrICmp(*meshName, *propName) == 0)
			{
				return i + 1;
			}
		}
	}
	return 0;
}

TRGBA IMesh::Render_QueryDebugColor() const // FUNCTION: SHH 0x1041d550
{
	return TRGBA(0.3f, 0.25f, 0.75f, 1.0f);
}

TRGB IMesh::QueryWireColor() const // FUNCTION: SHH 0x1041d5a0
{
	return TRGB(0.8f, 0.8f, 0.8f);
}

void IMesh::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1041db50
{
	if (m_bAllowBreak && m_breakController.Breakable() && params.m_pDamage->damage >= m_breakController.GetDamageThreshold())
	{
		params.m_healthAfter->current += m_breakController.GetDamageThreshold();

		if (params.m_healthAfter->current > 0.0f)
		{
			params.m_healthAfter->isDead = false;
			params.m_bDestroyObject = false;
		}
	}
	else
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
	}
}

void IMesh::Event_CineStart(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1041dc50
{
	IObject::Event_CineStart(pCine);
	if (m_UseHiResShadows && m_pMesh && m_pMesh->m_pModel.IsPtrValid())
	{
		m_pMesh->m_pModel->EnableHiResSunLighting();
	}
}

void IMesh::Event_CineEnd() // FUNCTION: SHH 0x1041dcf0
{
	IObject::Event_CineEnd();
	if (m_UseHiResShadows && m_pMesh && m_pMesh->m_pModel.IsPtrValid())
	{
		m_pMesh->m_pModel->DisableHiResSunLighting();
	}
}

void IMesh::Event_ActivatedByPhysics() // FUNCTION: SHH 0x1041dd90
{
	if (m_pCinematics || (Hier_GetParent() && Hier_GetParent()->m_bTransformCinematics))
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}
}

void IMesh::Event_DeactivatedByPhysics() // FUNCTION: SHH 0x1041de00
{
	if (m_pCinematics || (Hier_GetParent() && Hier_GetParent()->m_pCinematics))
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}

void IMesh::Event_ChunkDamage(ChunkSystem::TChunk* chunk, TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1041de70
{
	if (params.m_pDamage)
		m_breakController.TakeDamage(*params.m_pDamage);
}

void IMesh::HandleExplosion() // FUNCTION: SHH 0x1041e140
{
	if (m_eExplosion != -1)
	{
		SpawnExplosion(m_eExplosion);
	}
}

bool IMesh::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x1041e180
{
	return IObject::Cine_IsEventTypeSupported(nType) || nType == 0x3ef;
}

void IMesh::SpawnExplosion(unsigned int eExplosion) // FUNCTION: SHH 0x1041e1c0
{
	if (TProjectileManager::GetInstance())
	{
		TProjectileManager::GetInstance()->Spawn(eExplosion, this, TProjectileInfo(0.0f, 0.0f, 0.0f, 0), this, TProjectileInfo(0.0f, 0.0f, 0.0f, 0), 1, 0, 0);
	}
}

// FUNCTION: SHH 0x104221b0 ?GetTypeInfo@IMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104221e0 ?GetParentTypeInfo@IMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10422210 ?GetTypeName@IMesh@@UAEPBDXZ
// FUNCTION: SHH 0x10422230 ?IsEditorType@IMesh@@UBE_NXZ
bool IMesh::Breakable() // FUNCTION: SHH 0x1041e2f0
{
	return m_breakController.Breakable() && m_bAllowBreak;
}

void IMesh::Trigger() // FUNCTION: SHH 0x1041e340
{
	if (m_breakController.Breakable())
	{
		TGDamage damage = m_breakController.CreateBreakDamage(this, 0);
		TGO::Object_Damage(this, damage);
	}
	else
	{
		IObject::Trigger();
	}
}

namespace physics
{
namespace helpers
{
float CalculateMeshMass(TGMMesh* pMesh) // FUNCTION: SHH 0x1041ed80
{
	TBoundSphere sphere;
	pMesh->m_pModel->GetLocalBoundSphere(pMesh->m_baseMesh, sphere);
	return (sphere.m_radius * 2.0f / 12.0 * 10.0) * 0.45f;
}

TVector CalculateCenterOfMass(TGMMesh* pMesh) // FUNCTION: SHH 0x1041ee50
{
	// Original fetches the bounding box into a local and never uses it.
	TBoundBox tempBox;
	pMesh->m_pModel->GetLocalBoundBox(pMesh->m_baseMesh, tempBox);
	TBoundSphere sphere;
	pMesh->m_pModel->GetLocalBoundSphere(pMesh->m_baseMesh, sphere);
	return sphere.GetCenter();
}
}
}

// FUNCTION: SHH 0x10422240 ??_GIMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10429390 ??_G?$TScriptDefTemplate@UIMesh@@@@UAEPAXI@Z

struct TGMMesh;

// FUNCTION: SHH 0x10422ee0 ?Add@?$TArray@PAUTGMMesh@@@@QAEHABQAUTGMMesh@@@Z
template int TArray<TGMMesh*>::Add(TGMMesh* const&);
// FUNCTION: SHH 0x10424990 ?Expand@?$TArray@PAUTGMMesh@@@@AAEXH@Z
template void TArray<TGMMesh*>::Expand(int);
// FUNCTION: SHH 0x10424a30 ?MoveToNewBuffer@?$TArray@PAUTGMMesh@@@@AAEXXZ
template void TArray<TGMMesh*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10425a30 ?SetAllocLength@?$TArray@PAUTGMMesh@@@@QAEXH@Z
template void TArray<TGMMesh*>::SetAllocLength(int);
// FUNCTION: SHH 0x10425be0 ?Allocate@?$TArray@PAUTGMMesh@@@@CAPAPAUTGMMesh@@H@Z
template TGMMesh** TArray<TGMMesh*>::Allocate(int);
// FUNCTION: SHH 0x10428290 ?Erase@?$TArray@PAUTGMMesh@@@@QAEXPAPAUTGMMesh@@0@Z
template void TArray<TGMMesh*>::Erase(TGMMesh**, TGMMesh**);
// FUNCTION: SHH 0x10429040 ?CreateInstance@?$TScriptDefTemplate@UIMesh@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMesh>::CreateInstance();
// FUNCTION: SHH 0x104291c0 ?GetTypeInfo@?$TScriptDefTemplate@UIMesh@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IMesh>::GetTypeInfo();
// FUNCTION: SHH 0x104291f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMesh@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMesh>::CreateDefaultInstance();
// FUNCTION: SHH 0x104293e0 ??0?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAE@XZ
template TArray<mesh::TPropertiesBaseContainer*>::TArray();
// FUNCTION: SHH 0x10429460 ?OnHeapSwitch@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEXXZ
template void TArray<mesh::TPropertiesBaseContainer*>::OnHeapSwitch();
// FUNCTION: SHH 0x104294a0 ?OnHeapReset@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEXXZ
template void TArray<mesh::TPropertiesBaseContainer*>::OnHeapReset();
// FUNCTION: SHH 0x104295a0 ??1?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAE@XZ
template TArray<mesh::TPropertiesBaseContainer*>::~TArray();

// FUNCTION: SHH 0x10429560 ??_G?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10422a60 ??0?$TArray@UTSubMeshLink@IMesh@@@@QAE@XZ
template TArray<IMesh::TSubMeshLink>::TArray();
// FUNCTION: SHH 0x10422ae0 ??1?$TArray@UTSubMeshLink@IMesh@@@@UAE@XZ
template TArray<IMesh::TSubMeshLink>::~TArray();
// FUNCTION: SHH 0x10422bf0 ?OnHeapSwitch@?$TArray@UTSubMeshLink@IMesh@@@@UAEXXZ
template void TArray<IMesh::TSubMeshLink>::OnHeapSwitch();
// FUNCTION: SHH 0x10422c30 ?OnHeapReset@?$TArray@UTSubMeshLink@IMesh@@@@UAEXXZ
template void TArray<IMesh::TSubMeshLink>::OnHeapReset();
// FUNCTION: SHH 0x10422d10 ?Add@?$TArray@UTSubMeshLink@IMesh@@@@QAEHABUTSubMeshLink@IMesh@@@Z
template int TArray<IMesh::TSubMeshLink>::Add(IMesh::TSubMeshLink const&);
// FUNCTION: SHH 0x10422e70 ?Remove@?$TArray@UTSubMeshLink@IMesh@@@@QAE_NH@Z
template bool TArray<IMesh::TSubMeshLink>::Remove(int);
// FUNCTION: SHH 0x10424620 ?At@?$TArray@UTSubMeshLink@IMesh@@@@QAEAAUTSubMeshLink@IMesh@@H@Z
template IMesh::TSubMeshLink& TArray<IMesh::TSubMeshLink>::At(int);
// FUNCTION: SHH 0x10424710 ?Erase@?$TArray@UTSubMeshLink@IMesh@@@@QAEXPAUTSubMeshLink@IMesh@@0@Z
template void TArray<IMesh::TSubMeshLink>::Erase(IMesh::TSubMeshLink*, IMesh::TSubMeshLink*);
// FUNCTION: SHH 0x10424810 ?Expand@?$TArray@UTSubMeshLink@IMesh@@@@AAEXH@Z
template void TArray<IMesh::TSubMeshLink>::Expand(int);
// FUNCTION: SHH 0x104248b0 ?MoveToNewBuffer@?$TArray@UTSubMeshLink@IMesh@@@@AAEXXZ
template void TArray<IMesh::TSubMeshLink>::MoveToNewBuffer();
// FUNCTION: SHH 0x104257b0 ?SetAllocLength@?$TArray@UTSubMeshLink@IMesh@@@@QAEXH@Z
template void TArray<IMesh::TSubMeshLink>::SetAllocLength(int);
// FUNCTION: SHH 0x104259e0 ?Allocate@?$TArray@UTSubMeshLink@IMesh@@@@CAPAUTSubMeshLink@IMesh@@H@Z
template IMesh::TSubMeshLink* TArray<IMesh::TSubMeshLink>::Allocate(int);

// FUNCTION: SHH 0x104240a0 ??_E?$TArray@UTSubMeshLink@IMesh@@@@UAEPAXI@Z

INSTANCE_IMPLEMENT(IMeshVariationManager, IObject) // FUNCTION: SHH 0x1041efb0 // FUNCTION: SHH 0x1041efc0 // FUNCTION: SHH 0x1041efd0 // FUNCTION: SHH 0x1041efe0 // FUNCTION: SHH 0x1041eff0

IMeshVariationManager::IMeshVariationManager() // FUNCTION: SHH 0x1041f030
{
	m_bInited = false;
	managerFlags |= MANAGERFLAG_SINGLETON;
	managerFlags |= MANAGERFLAG_UNK800;
}

IMeshVariationManager::~IMeshVariationManager() // FUNCTION: SHH 0x1041f0c0
{
}

bool IMeshVariationManager::Init() // FUNCTION: SHH 0x1041f120
{
	if (!m_bInited && !InitXML())
	{
		return false;
	}
	return IObject::Init();
}

void IMeshVariationManager::PreCache() // FUNCTION: SHH 0x1041f160
{
	TFileName finalFile("gameinfo\\FinalMeshVariation.xmb", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(finalFile, RESOURCETYPE_BINARY_XML, 0);
		if (!IStandard->base.pIF->pStaticParams->genBinaryXML && !IStandard->base.pIF->pStaticParams->forceGenBinaryXML)
		{
			return;
		}
	}

	IStandard->base.pIF->pRes->PreCache("MeshVariations.xml", RESOURCETYPE_XML, 0);

	TArray<TFileName> dSearch;
	TFileName PathFilename("gameinfo\\MeshVariations\\*.*", LOWERCASE);
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
	{
		for (int i = 0; i < dSearch.Length(); ++i)
		{
			IStandard->base.pIF->pRes->PreCache(dSearch[i], RESOURCETYPE_XML, 0);
		}
	}
}

void IMeshVariationManager::SlayEd_SetVariation(IMesh* pIMesh, TInstRenderDataMesh* pMesh, TIDString variationName) // FUNCTION: SHH 0x1041fa50
{
}

static const TIDString s_idsDefaultVariation("Default");

void IMeshVariationManager::GetVariationNamesForMesh(IMesh* pIMesh, TArray<TIDString>& dVariationNames) // FUNCTION: SHH 0x1041ff50
{
	if (!m_bInited && !InitXML())
		return;
	if (!pIMesh)
		return;

	TIDString name = TIDStringLiteral(pIMesh->mesh.m_file.GetFile(REMOVE_EXT));
	dVariationNames.Clear();

	for (unsigned int i = 0, max = m_XML.m_dMesh.Length(); i < max; ++i)
	{
		TXML::TMesh& meshEntry = m_XML.m_dMesh[i];
		if (meshEntry.m_idsMeshName == name)
		{
			for (unsigned int j = 0, vcount = meshEntry.m_dVariation.Length(); j < vcount; ++j)
			{
				dVariationNames.Add(meshEntry.m_dVariation[j].m_idsVariationName);
			}
			return;
		}
	}

	dVariationNames.Add(s_idsDefaultVariation);
}

void IMesh::Teleport(const TMatrix4& mWorld) // FUNCTION: SHH 0x10420110
{
	Mtx_SetWorld(mWorld, true);
}

// FUNCTION: SHH 0x10422680 ?GetTypeInfo@IMeshVariationManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104226b0 ?IsTypeOf@IMeshVariationManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10422730 ?GetParentTypeInfo@IMeshVariationManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10422760 ?GetTypeName@IMeshVariationManager@@UAEPBDXZ
// FUNCTION: SHH 0x10422780 ?IsEditorType@IMeshVariationManager@@UBE_NXZ
// FUNCTION: SHH 0x10422790 ??_EIMeshVariationManager@@UAEPAXI@Z

// FUNCTION: SHH 0x104227d0 ??0?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAE@XZ
template TArray<IMeshVariationManager::TXML::TMesh>::TArray();
// FUNCTION: SHH 0x10422850 ??1?$TArray@UTMesh@TXML@IMeshVariationManager@@@@UAE@XZ
template TArray<IMeshVariationManager::TXML::TMesh>::~TArray();
// FUNCTION: SHH 0x10422950 ?OnHeapSwitch@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@UAEXXZ
template void TArray<IMeshVariationManager::TXML::TMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x10422990 ?OnHeapReset@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@UAEXXZ
template void TArray<IMeshVariationManager::TXML::TMesh>::OnHeapReset();
// FUNCTION: SHH 0x10423040 ??$rtti_cast@$$CBUTPropertiesBaseContainer@mesh@@@@YAPBUTPropertiesBaseContainer@mesh@@PAUTRTTI@@@Z
template mesh::TPropertiesBaseContainer const* rtti_cast<mesh::TPropertiesBaseContainer const >(TRTTI*);
// FUNCTION: SHH 0x104240e0 ?At@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEAAUTVariation@TMesh@TXML@IMeshVariationManager@@H@Z
template IMeshVariationManager::TXML::TMesh::TVariation& TArray<IMeshVariationManager::TXML::TMesh::TVariation>::At(int);
// FUNCTION: SHH 0x104241d0 ?At@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEAAUTMesh@TXML@IMeshVariationManager@@H@Z
template IMeshVariationManager::TXML::TMesh& TArray<IMeshVariationManager::TXML::TMesh>::At(int);
// FUNCTION: SHH 0x104242c0 ??$Destroy@PAUTMesh@TXML@IMeshVariationManager@@@opt@@YAXPAUTMesh@TXML@IMeshVariationManager@@0@Z
template void opt::Destroy<IMeshVariationManager::TXML::TMesh*>(IMeshVariationManager::TXML::TMesh*, IMeshVariationManager::TXML::TMesh*);
// FUNCTION: SHH 0x10424370 ??1?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@UAE@XZ
template TArray<IMeshVariationManager::TXML::TMesh::TVariation>::~TArray();
// FUNCTION: SHH 0x10424470 ?OnHeapSwitch@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@UAEXXZ
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::OnHeapSwitch();
// FUNCTION: SHH 0x104244b0 ?OnHeapReset@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@UAEXXZ
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::OnHeapReset();
// FUNCTION: SHH 0x104245c0 ??$Destroy@PAUTVariation@TMesh@TXML@IMeshVariationManager@@@opt@@YAXPAUTVariation@TMesh@TXML@IMeshVariationManager@@0@Z
template void opt::Destroy<IMeshVariationManager::TXML::TMesh::TVariation*>(IMeshVariationManager::TXML::TMesh::TVariation*, IMeshVariationManager::TXML::TMesh::TVariation*);
// FUNCTION: SHH 0x104256d0 ??4?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEAAU0@ABU0@@Z
template TArray<IMeshVariationManager::TXML::TMesh>& TArray<IMeshVariationManager::TXML::TMesh>::operator=(TArray<IMeshVariationManager::TXML::TMesh> const&);
// FUNCTION: SHH 0x10426290 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<IMeshVariationManager::TXML::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh>&, int);
// STUB: SHH 0x10426690 ?XML_Serialize@TVariation@TMesh@TXML@IMeshVariationManager@@QAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10426720 ??$XML_ElementList@UTVariation@TMesh@TXML@IMeshVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<IMeshVariationManager::TXML::TMesh::TVariation>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh::TVariation>&, int);
// FUNCTION: SHH 0x104268f0 ??$XML_ElementList@UTVariation@TMesh@TXML@IMeshVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IMeshVariationManager::TXML::TMesh::TVariation>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh::TVariation>&, int);
// FUNCTION: SHH 0x10426a50 ??$XML_ElementList@UTVariation@TMesh@TXML@IMeshVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<IMeshVariationManager::TXML::TMesh::TVariation>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh::TVariation>&, int);
// FUNCTION: SHH 0x10426c40 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<IMeshVariationManager::TXML::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh>&, int);
// FUNCTION: SHH 0x10426dd0 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<IMeshVariationManager::TXML::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh>&, int);
// FUNCTION: SHH 0x10426ff0 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<IMeshVariationManager::TXML::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh>&, int);
// FUNCTION: SHH 0x104270c0 ??0TVariation@TMesh@TXML@IMeshVariationManager@@QAE@XZ
// FUNCTION: SHH 0x10427150 ??1TMesh@TXML@IMeshVariationManager@@QAE@XZ
// FUNCTION: SHH 0x104271b0 ??0?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAE@XZ
template TArray<IMeshVariationManager::TXML::TMesh::TVariation>::TArray();
// FUNCTION: SHH 0x10427230 ?SetLength@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXHABUTVariation@TMesh@TXML@IMeshVariationManager@@@Z
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::SetLength(int, IMeshVariationManager::TXML::TMesh::TVariation const&);
// FUNCTION: SHH 0x10427370 ?SetLength@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXHABUTMesh@TXML@IMeshVariationManager@@@Z
template void TArray<IMeshVariationManager::TXML::TMesh>::SetLength(int, IMeshVariationManager::TXML::TMesh const&);
// FUNCTION: SHH 0x104274f0 ??0TVariation@TMesh@TXML@IMeshVariationManager@@QAE@ABU0123@@Z
// FUNCTION: SHH 0x104275b0 ??0?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAE@ABU0@@Z
template TArray<IMeshVariationManager::TXML::TMesh::TVariation>::TArray(TArray<IMeshVariationManager::TXML::TMesh::TVariation> const&);
// FUNCTION: SHH 0x10427680 ?Add@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEHABUTVariation@TMesh@TXML@IMeshVariationManager@@@Z
template int TArray<IMeshVariationManager::TXML::TMesh::TVariation>::Add(IMeshVariationManager::TXML::TMesh::TVariation const&);
// FUNCTION: SHH 0x104278d0 ?Erase@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXPAUTVariation@TMesh@TXML@IMeshVariationManager@@0@Z
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::Erase(IMeshVariationManager::TXML::TMesh::TVariation*, IMeshVariationManager::TXML::TMesh::TVariation*);
// FUNCTION: SHH 0x104279c0 ?SetAllocLength@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXH@Z
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::SetAllocLength(int);
// FUNCTION: SHH 0x10427b30 ?Expand@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@AAEXH@Z
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::Expand(int);
// FUNCTION: SHH 0x10427bd0 ?Reset@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXXZ
template void TArray<IMeshVariationManager::TXML::TMesh>::Reset();
// FUNCTION: SHH 0x10427c90 ?Add@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXABU1@@Z
template void TArray<IMeshVariationManager::TXML::TMesh>::Add(TArray<IMeshVariationManager::TXML::TMesh> const&);
// FUNCTION: SHH 0x10427d20 ?Add@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEHABUTMesh@TXML@IMeshVariationManager@@@Z
template int TArray<IMeshVariationManager::TXML::TMesh>::Add(IMeshVariationManager::TXML::TMesh const&);
// FUNCTION: SHH 0x10427f80 ?Erase@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXPAUTMesh@TXML@IMeshVariationManager@@0@Z
template void TArray<IMeshVariationManager::TXML::TMesh>::Erase(IMeshVariationManager::TXML::TMesh*, IMeshVariationManager::TXML::TMesh*);
// FUNCTION: SHH 0x10428080 ?SetAllocLength@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXH@Z
template void TArray<IMeshVariationManager::TXML::TMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x104281f0 ?Expand@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@AAEXH@Z
template void TArray<IMeshVariationManager::TXML::TMesh>::Expand(int);
// FUNCTION: SHH 0x104285e0 ??4TVariation@TMesh@TXML@IMeshVariationManager@@QAEAAU0123@ABU0123@@Z
// FUNCTION: SHH 0x10428650 ??4?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEAAU0@ABU0@@Z
template TArray<IMeshVariationManager::TXML::TMesh::TVariation>& TArray<IMeshVariationManager::TXML::TMesh::TVariation>::operator=(TArray<IMeshVariationManager::TXML::TMesh::TVariation> const&);
// FUNCTION: SHH 0x10428760 ?Add@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXABU1@@Z
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::Add(TArray<IMeshVariationManager::TXML::TMesh::TVariation> const&);
// FUNCTION: SHH 0x104287f0 ?Allocate@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@CAPAUTVariation@TMesh@TXML@IMeshVariationManager@@H@Z
template IMeshVariationManager::TXML::TMesh::TVariation* TArray<IMeshVariationManager::TXML::TMesh::TVariation>::Allocate(int);
// FUNCTION: SHH 0x10428840 ?MoveToNewBuffer@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@AAEXXZ
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::MoveToNewBuffer();
// FUNCTION: SHH 0x104288c0 ??$UninitializedCopy@PAUTVariation@TMesh@TXML@IMeshVariationManager@@PAU1234@@opt@@YAXPAUTVariation@TMesh@TXML@IMeshVariationManager@@00@Z
// FUNCTION: SHH 0x10428980 ?Allocate@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@CAPAUTMesh@TXML@IMeshVariationManager@@H@Z
template IMeshVariationManager::TXML::TMesh* TArray<IMeshVariationManager::TXML::TMesh>::Allocate(int);
// FUNCTION: SHH 0x104289d0 ?MoveToNewBuffer@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@AAEXXZ
template void TArray<IMeshVariationManager::TXML::TMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x10428a50 ??$Add@PBUTMesh@TXML@IMeshVariationManager@@@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXPBUTMesh@TXML@IMeshVariationManager@@0@Z
template void TArray<IMeshVariationManager::TXML::TMesh>::Add<IMeshVariationManager::TXML::TMesh const*>(IMeshVariationManager::TXML::TMesh const*, IMeshVariationManager::TXML::TMesh const*);
// FUNCTION: SHH 0x10428a90 ??$UninitializedCopy@PAUTMesh@TXML@IMeshVariationManager@@PAU123@@opt@@YAXPAUTMesh@TXML@IMeshVariationManager@@00@Z
// FUNCTION: SHH 0x10428d60 ?Reset@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXXZ
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::Reset();
// FUNCTION: SHH 0x10428e20 ??$Add@PBUTVariation@TMesh@TXML@IMeshVariationManager@@@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXPBUTVariation@TMesh@TXML@IMeshVariationManager@@0@Z
template void TArray<IMeshVariationManager::TXML::TMesh::TVariation>::Add<IMeshVariationManager::TXML::TMesh::TVariation const*>(IMeshVariationManager::TXML::TMesh::TVariation const*, IMeshVariationManager::TXML::TMesh::TVariation const*);
// FUNCTION: SHH 0x10428e60 ??$MoveOpt@PAUTVariation@TMesh@TXML@IMeshVariationManager@@PAU1234@@detail@opt@@YAXPAUTVariation@TMesh@TXML@IMeshVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10428f20 ??$MoveOpt@PAUTMesh@TXML@IMeshVariationManager@@PAU123@@detail@opt@@YAXPAUTMesh@TXML@IMeshVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10429690 ?CreateInstance@?$TScriptDefTemplate@UIMeshVariationManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMeshVariationManager>::CreateInstance();
// FUNCTION: SHH 0x10429810 ?GetTypeInfo@?$TScriptDefTemplate@UIMeshVariationManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IMeshVariationManager>::GetTypeInfo();
// FUNCTION: SHH 0x10429840 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMeshVariationManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMeshVariationManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10424060 ??_G?$TArray@UTMesh@TXML@IMeshVariationManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10424580 ??_E?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10425640 ??1TVariation@TMesh@TXML@IMeshVariationManager@@QAE@XZ
// STUB: SHH 0x10428460 ??$Serialize@UTXML@IMeshVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXML@IMeshVariationManager@@AAUTArchive@@@Z // The generated serializer has different frame slots for the XML dispatch.
template void TXMLPropertyTextStreamWriter::Serialize<IMeshVariationManager::TXML>(TXMLPropertyFormatter&, char const*, IMeshVariationManager::TXML&, TArchive&);
// FUNCTION: SHH 0x10423e70 ??$XML_SerializeBinary@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SA_NAAUTXML@IMeshVariationManager@@ABUTFileName@@@Z
#include "XMLDataLoader.hpp"
template bool TXMLDataLoader::XML_SerializeBinary<IMeshVariationManager::TXML>(IMeshVariationManager::TXML&, TFileName const&);
// FUNCTION: SHH 0x10424ae0 ??$Res_DeserializeBinary@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<IMeshVariationManager::TXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10425000 ??$Res_DeserializeText@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<IMeshVariationManager::TXML>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10425530 ??$XML_SerializeBinary@UTXML@IMeshVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXML@IMeshVariationManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<IMeshVariationManager::TXML>(IMeshVariationManager::TXML&, TArchive&);
// FUNCTION: SHH 0x10425c30 ??$XML_DeserializeBinary@UTXML@IMeshVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXML@IMeshVariationManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<IMeshVariationManager::TXML>(IMeshVariationManager::TXML&, TArchive&);
// FUNCTION: SHH 0x10425e90 ??$XML_DeserializeText@UTXML@IMeshVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXML@IMeshVariationManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IMeshVariationManager::TXML>(char const*, IMeshVariationManager::TXML&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10425fc0 ??$Serialize@UTXML@IMeshVariationManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTXML@IMeshVariationManager@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<IMeshVariationManager::TXML>(char const*, IMeshVariationManager::TXML&, TArchive&);
// FUNCTION: SHH 0x10426120 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<IMeshVariationManager::TXML::TMesh>(char const*, TArray<IMeshVariationManager::TXML::TMesh>&, int);
// FUNCTION: SHH 0x10426490 ??$XML_ElementList@UTVariation@TMesh@TXML@IMeshVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<IMeshVariationManager::TXML::TMesh::TVariation>(char const*, TArray<IMeshVariationManager::TXML::TMesh::TVariation>&, int);
// FUNCTION: SHH 0x10428370 ??$XML_DeserializeText@UTXML@IMeshVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXML@IMeshVariationManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IMeshVariationManager::TXML>(char const*, IMeshVariationManager::TXML&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10428b80 ??$Deserialize@UTXML@IMeshVariationManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTXML@IMeshVariationManager@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<IMeshVariationManager::TXML>(char const*, IMeshVariationManager::TXML&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x104230b0 ??$XML_Deserialize@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SA_NPBDAAUTXML@IMeshVariationManager@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<IMeshVariationManager::TXML>(const char*, IMeshVariationManager::TXML&, const TFileName&, bool);
// FUNCTION: SHH 0x10424c80 ??$XML_DeserializeDelegate@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SA_NPBDAAUTXML@IMeshVariationManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<IMeshVariationManager::TXML>(const char*, IMeshVariationManager::TXML&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x104251c0 ??$XML_SerializeBinaryOnlyIfNeeded@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SAXAAUTXML@IMeshVariationManager@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<IMeshVariationManager::TXML>(IMeshVariationManager::TXML&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x104299e0 ??_G?$TScriptDefTemplate@UIMeshVariationManager@@@@UAEPAXI@Z
