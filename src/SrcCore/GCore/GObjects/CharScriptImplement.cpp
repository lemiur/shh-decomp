#include "StdDynArray.hpp"
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#include "StdSequenceOptimizers.hpp"
struct TReactionTable;
struct TAttackTable;
struct TDodgeTable;
struct TAIBranch;
struct TCapsuleRef;
#include "ICharacter.h"
#include "ICharacterCapsules.h"
#include "GCharGrappling.h"
#include "ICameraControl.h"
#include "IPickup.h"
#include "InstanceManager.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "ChunkSystem.h"
#include "../../GMesh/GMMeshSpec.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.h"
#include "StdAssert.h"
#include "../GOPhysics.h"
TCharScriptData* TCharScriptData::pScriptDataList = 0; // GLOBAL: SHH 0x11a9d1c8
#include "ChunkSystemHelpers.h"





















TCapsuleRef::TCapsuleRef(ICharacter* pCharacter, const TIDString& name) // FUNCTION: SHH 0x10588930
{
	m_pCapsule = Find(pCharacter, name);
	if (m_pCapsule)
		m_index = m_pCapsule->index;
}

TCapsuleRef::TCapsuleRef(ICharacter* pCharacter, const TCapsuleRef& copy) // FUNCTION: SHH 0x10588970
{
	m_pCapsule = Find(pCharacter, pCharacter->pCapsules->m_dList[copy.m_index].pCreatedFrom->m_name);
	if (m_pCapsule)
		m_index = m_pCapsule->index;
}

TCapsuleRef::TCapsuleRef(TRegisterCapsule* pCapsule) // FUNCTION: SHH 0x105889e0
{
	m_pCapsule = pCapsule;
	if (m_pCapsule)
		m_index = m_pCapsule->index;
}
TRegisterCapsule* TCapsuleRef::Find(ICharacter* pCharacter, const TIDString& name) // FUNCTION: SHH 0x10588a10
{
	return pCharacter->FindCapsule(name);
}

TCharScript_Navigation::TRule_WallNav* TCharScript_Navigation::Search_WallNav(float distance, const TVector& _velocity, const TVector& normal, const char* category, float height) // FUNCTION: SHH 0x10588a30
{
	TVector velocity = _velocity;

	velocity.y = 0.0f; float cosAngle = -(normal ^ velocity.Normal());

	for (int i = 0; i < dRule_WallNav.Length(); ++i)
	{
		TRule_WallNav* pRule = dRule_WallNav[i];
		bool bCategoryMatch = !category || !*category || TString(category) == pRule->category;
		if (bCategoryMatch && pRule->cosAngleOfIncidence < cosAngle &&
			pRule->maxDistance > distance &&
			pRule->minDistance < distance &&
			pRule->minHeight < height)
			return pRule;
	}
	return 0;
}

TRule_PickupRule* TCharScript_Navigation::GetPickupRule(TTypeInfoPrim typeInfo) // FUNCTION: SHH 0x10588c50
{
	for (int i = 0; i < dPickupRules.Length(); ++i)
	{
		if (dPickupRules[i].m_typeInfo == typeInfo)
			return &dPickupRules[i];
	}

	return 0;
}

TRule_PickupRule* TCharScript_Navigation::GetPickupRule(IPickup* pPickup) // FUNCTION: SHH 0x10588cc0
{
	for (int i = 0; i < dPickupRules.Length(); ++i)
	{
		for (TScriptDef* pScriptDef = pPickup->GetScriptDef(); pScriptDef; pScriptDef = pScriptDef->m_pScriptDefParent)
		{
			if (pScriptDef->GetTypeInfo() == dPickupRules[i].m_typeInfo)
				return &dPickupRules[i];
		}
	}

	return 0;
}



void TCharScript_Navigation::Tick(float elapsed, ICharacter* pCharacter) // FUNCTION: SHH 0x10588d70
{
	if (fScriptSpeed != 0.0f && vScriptDir.LengthSquared() > 0.01f)
	{
		const TMatrix4& mtx = pCharacter->Mtx_GetWorld();


		const TMatrix3* pMtx = mtx.Get_Matrix3();
		TVector vTargetDir = vScriptDir;
		vTargetDir.y = 0.0f;
		vTargetDir.Normalize();
		TVector vDesired; vDesired = vTargetDir;




		TVector vCurDir = pMtx->rz;
		vCurDir.y = 0.0f;
		vCurDir.Normalize();


		TVector vCross = vDesired % vCurDir;

		float fDot = vDesired ^ vCurDir;
		float fAngle = MACos(fDot);

		if (vCross.y < 0.0f)

			fAngle *= -1.0f;

		fAngle += fScriptOffset;


		while (fAngle < -3.14159265358979323846f)

			fAngle += 6.28318530717958647692f;


		while (fAngle > 3.14159265358979323846f)

			fAngle -= 6.28318530717958647692f;
		if (iScriptDir < 0)
		{
			if (fAngle > 0.0f)

				fAngle -= 6.28318530717958647692f;
		}
		else if (iScriptDir > 0)
		{
			if (fAngle < 0.0f)
				fAngle += 6.28318530717958647692f;
		}

		float fMaxTurn = fScriptSpeed * elapsed;
		bool bDone = false;
		float fTurn;
		if (MAbs(fMaxTurn) > MAbs(fAngle))
		{
			fTurn = fAngle;
			bDone = true;
		}
		else
		{
			fTurn = fAngle > 0.0f ? fMaxTurn : -fMaxTurn;
		}


		physics::sim::SetPostVelocityDelta(pCharacter, TRotation(TVector(0.0f, 1.0f, 0.0f), fTurn * 57.29578f));
		fScriptSpeed = 0.0f;

		if (bDone)
			vScriptDir.Set(0.0f, 0.0f, 0.0f);
	}
}






TCharScript_LocalHealth::TCharScript_LocalHealth() // FUNCTION: SHH 0x10589220
{
	m_pEventHandler = 0;
	m_dHPGroups.Reset();
	m_pCurrentGroup = 0;
}



TCharScript_LocalHealth::HPGroup::HPGroup() : m_HitPoints(0.0f), m_InitHitPoints(0.0f), m_partState(PART_DESTROYED) // FUNCTION: SHH 0x10589290
{
}

void TCharScript_LocalHealth::HPGroup::ResetToInitalState() // FUNCTION: SHH 0x10589310
{
	m_HitPoints = m_InitHitPoints;
	m_partState = m_HitPoints <= 0.0f ? PART_DESTROYED : PART_ACTIVE;
}



TCharScript_LocalHealth::TCharScript_LocalHealth(ICharacter* pRefChar, const TCharScript_LocalHealth& copy) : m_pEventHandler(0) // FUNCTION: SHH 0x10589360
{

	for (int i = 0; i < copy.m_dHPGroups.Length(); ++i)
	{
		HPGroup* pGroup = copy.m_dHPGroups[i];


		DefineGroup(pGroup->m_GroupName, pGroup->m_InitHitPoints);


		for (int j = 0; j < pGroup->m_dHPGroup.Length(); ++j)
		{
			if (pGroup->m_dHPGroup[j].GetCapsuleIndex() >= 0)
			{

				m_pCurrentGroup->m_dHPGroup.Add(TCapsuleRef(pRefChar, pGroup->m_dHPGroup[j]));
			}
		}
	}
}

TCharScript_LocalHealth::~TCharScript_LocalHealth() // FUNCTION: SHH 0x10589490
{
	ClearAndDelete(m_dHPGroups);
	delete m_pEventHandler;
	m_pEventHandler = 0;
}


bool TCharScript_LocalHealth::AddToGroup(const TCapsuleRef& capsule, const TIDString& pGroupName) // FUNCTION: SHH 0x10589530
{
	HPGroup* pGroup = FindGroup(pGroupName);
	if (pGroup)
	{
		pGroup->m_dHPGroup.Add(capsule);
		return true;
	}
	else
	{
		Warning(WARNING_Programming, TString("Attempting to add to HitPoints Group( %s ) but the group does not exist", pGroupName.ToCharPtr()));
		return false;
	}
}
bool TCharScript_LocalHealth::SetGroupHitPoints(const TIDString& pGroupName, float newHitPoints) // FUNCTION: SHH 0x10589630
{
	HPGroup* pGroup = FindGroup(pGroupName);
	if (pGroup)
	{
		pGroup->m_InitHitPoints = pGroup->m_HitPoints = newHitPoints;
		return true;
	}
	else
	{
		Warning(WARNING_Programming, TString("Attempting to set the HitPoints for a HitPoint Group which does not exist.  GroupName=%s", pGroupName.ToCharPtr()));
		return false;
	}
}
bool TCharScript_LocalHealth::DefineGroup(const TIDString& pGroupName, float hitPoints) // FUNCTION: SHH 0x10589740
{


	HPGroup* newGroup = new HPGroup;
	newGroup->m_GroupName = pGroupName;

	newGroup->m_InitHitPoints = newGroup->m_HitPoints = hitPoints; newGroup->m_partState = hitPoints <= 0.0f ? HPGroup::PART_DESTROYED : HPGroup::PART_ACTIVE;
	m_dHPGroups.Add(newGroup);

	m_pCurrentGroup = newGroup; return true;
}
float TCharScript_LocalHealth::GetHitPoints(const TIDString& pGroupName) // FUNCTION: SHH 0x10589830
{
	HPGroup* pGroup = FindGroup(pGroupName);
	if (pGroup)
		return pGroup->m_HitPoints;
	else
		return 0.0f;
}



bool TCharScript_LocalHealth::UpdateGroupHitPoints(const TIDString& pGroupName, float hpDelta) // FUNCTION: SHH 0x10589860
{
	HPGroup* pGroup = FindGroup(pGroupName);

	if (pGroup)
	{

		pGroup->m_HitPoints += hpDelta;
		static TIDString id = TIDStringLiteral("INTERNAL_MODIFICATION"); NotifyEventHandler(pGroup->m_GroupName, id);
		return true;
	}
	else
	{
		Warning(WARNING_Scripting, TString("Attempting to modify a HitPoint Group that does not exist.  GroupName =%s", pGroupName.ToCharPtr()));
		return false;
	}
}
bool TCharScript_LocalHealth::UpdateHitPoints(const TIDString& BoneName, float HPDelta) // FUNCTION: SHH 0x105899d0
{

	for (int i = 0; i < m_dHPGroups.Length(); ++i)
	{

		for (int j = 0; j < m_dHPGroups[i]->m_dHPGroup.Length(); ++j)
		{

			TRegisterCapsule* pCapsule = m_dHPGroups[i]->m_dHPGroup[j].GetCapsule();
			const scripting::TCollisionDef* pCollisionDef = pCapsule ? pCapsule->m_scriptDef : 0;
			if (pCollisionDef && pCollisionDef->m_name == BoneName)
			{

				m_dHPGroups[i]->m_HitPoints += HPDelta;


				NotifyEventHandler(m_dHPGroups[i]->m_GroupName, BoneName);
				return true;
			}
		}
	}


	return false;
}


void TCharScript_LocalHealth::NotifyEventHandler(const TIDString& groupName, const TIDString& boneName) // FUNCTION: SHH 0x10589b20
{
	HPGroup* pGroup = FindGroup(groupName);
	if (m_pEventHandler && pGroup->m_partState != HPGroup::PART_DESTROYED)
	{
		if (pGroup->m_HitPoints > 0.0)
			m_pEventHandler->Event_GroupHitPointModified(groupName, boneName);
		else if (pGroup->m_partState != HPGroup::PART_BLOCKED)
		{
			m_pEventHandler->Event_GroupDestroyed(groupName, boneName);
			if (pGroup->m_partState != HPGroup::PART_BLOCKED)
				pGroup->m_partState = HPGroup::PART_DESTROYED;
		}
	}
}








bool TCharScript_LocalHealth::BlockPartDestruction(const TIDString& groupName) // FUNCTION: SHH 0x10589bc0
{
	HPGroup* pGroup = FindGroup(groupName);
	if (pGroup)
	{
		switch (pGroup->m_partState)
		{
		case HPGroup::PART_ACTIVE:
			pGroup->m_partState = HPGroup::PART_BLOCKED;
			return true;
		case HPGroup::PART_BLOCKED:
			return true;
		}
	}
	return false;
}

bool TCharScript_LocalHealth::UnblockPartDestruction(const TIDString& groupName) // FUNCTION: SHH 0x10589c10
{
	HPGroup* pGroup = FindGroup(groupName);
	if (pGroup)
	{
		switch (pGroup->m_partState)
		{
		case HPGroup::PART_ACTIVE:
			return true;




		case HPGroup::PART_BLOCKED:
			pGroup->m_partState = HPGroup::PART_ACTIVE;

			if (pGroup->m_HitPoints <= 0.0f)
			{ static TIDString id = TIDStringLiteral("INTERNAL_MODIFICATION"); NotifyEventHandler(groupName, id); }


			return true;
		}
	}

	return false;
}

TCharScript_LocalHealth::HPGroup* TCharScript_LocalHealth::FindGroup(const TIDString& pGroupName) // FUNCTION: SHH 0x10589cf0
{
	for (int i = 0; i < m_dHPGroups.Length(); ++i)
	{
		if (m_dHPGroups[i]->m_GroupName == pGroupName)
			return m_dHPGroups.At(i);
	}
	return 0;
}


bool TCharScript_LocalHealth::RemoveGroup(const TIDString& pGroupName) // FUNCTION: SHH 0x10589d70
{
	for (int i = 0; i < m_dHPGroups.Length(); ++i)
	{
		if (m_dHPGroups[i]->m_GroupName == pGroupName)
		{
			m_dHPGroups.Remove(i);
			return true;
		}
	}
	return false;
}












TCharScript_Render::TBoneCreator::TBoneCreator() : m_bUseGinFile(false), m_boneId(-1), m_effectID(0), m_randomScale(0.0f), m_meshHandle(-1), m_chunkGravity(1.5f) // FUNCTION: SHH 0x10589df0
{
}



TCharScript_Render::TCharScript_Render() : m_chunksAssignedName(NULL), m_pCurrent(NULL) // FUNCTION: SHH 0x10589e90
{
	m_dGroup.Reset();
	m_dBoneCreator.Reset();
}

TCharScript_Render::TCharScript_Render(ICharacter* pCharRef, const TCharScript_Render& copy) // FUNCTION: SHH 0x10589f50
{

	SetChunksFilename(pCharRef, copy.m_chunksAssignedName);
	for (int i = 0; i < copy.m_dGroup.Length(); ++i)
	{
		TGroup* pGroup = copy.m_dGroup[i];


		DefMaterialGroup(pGroup->m_name);


		for (int j = 0; j < pGroup->m_dMaterialName.Length(); ++j)
			AddMaterialToGroup(pGroup->m_dMaterialName[j]);


		for (int k = 0; k < pGroup->m_dBones.Length(); ++k)
		{
			if (pGroup->m_dBones[k].GetCapsuleIndex() >= 0)
				AddBoneToGroup(TCapsuleRef(pCharRef, pGroup->m_dBones[k]));
		}


		int nBodyParts = pGroup->m_dBodyParts.Length();
		m_dBoneCreator.SetAllocLength(m_dBoneCreator.Length() + nBodyParts);
		for (int m = 0; m < nBodyParts; ++m)
		{

			int index = pGroup->m_dBodyParts[m];
			const TBoneCreator& boneCreator = copy.m_dBoneCreator[index];






			int newIndex = AddBodyPartName(pCharRef, boneCreator.m_nameOfMesh, boneCreator.m_nameOfBone, boneCreator.m_effectID, false);
			AddBodyPartToGroup(newIndex);


			m_dBoneCreator[newIndex] = boneCreator;
		}
	}
}
TCharScript_Render::~TCharScript_Render() // FUNCTION: SHH 0x1058a200
{
	ClearAndDelete(m_dGroup);
}

void TCharScript_Render::DefMaterialGroup(const TIDString& pName) // FUNCTION: SHH 0x1058a270
{
	TGroup* pGroup = FindGroup(pName);
	if (!pGroup)
	{
		pGroup = new TGroup;
		pGroup->m_name = pName;
		m_dGroup.Add(pGroup);
	}
	m_pCurrent = pGroup;
}

bool TCharScript_Render::AddMaterialToGroup(const char* pMaterial) // FUNCTION: SHH 0x1058a330
{
	if (!m_pCurrent)
		return false;
	m_pCurrent->m_dMaterialName.Add(pMaterial);
	return true;
}
bool TCharScript_Render::SetChunksFilename(ICharacter* pCharacter, const char* pName) // FUNCTION: SHH 0x1058a360
{
	m_chunksAssignedName = pName;
	m_chunksFilename.SetPath(pCharacter->m_meshSpec.m_file.GetPath());
	m_chunksFilename.SetFile(pCharacter->m_meshSpec.m_file.GetFile(REMOVE_EXT));
	m_chunksFilename.SetFile(pName);
	return true;
}









int TCharScript_Render::AddBodyPartName(ICharacter* pCharacter, const TIDString& meshname, const TIDString& nameOfBone, int effectId, bool bPrecache) // FUNCTION: SHH 0x1058a3c0
{

	if (!StrLen(m_chunksFilename.GetFile(REMOVE_EXT)))
	{
		Warning(WARNING_Scripting, TString("No chunks file name specified (mesh name %s): Use the ScriptAPI call 'Mesh_BodyPartFile'", meshname));
		return -1;
	}

	TBoneCreator aCreator;
	aCreator.m_nameOfBone = nameOfBone;
	aCreator.m_nameOfMesh = meshname;

	aCreator.m_effectID = effectId;

	pCharacter->GetBoneIndex(nameOfBone, aCreator.m_boneId);



	TGMMeshSpec aMeshSpec;
	aMeshSpec.m_file.SetPath(m_chunksFilename);
	aMeshSpec.m_file.SetFile(m_chunksFilename);






	aMeshSpec.m_baseMeshName = meshname;

	if (bPrecache)
		if ((aCreator.m_meshHandle = ChunkSystem::IChunkSystemManager::Instance()->CacheChunkMesh(0, aMeshSpec, -1, false)) == -1)
			return -1;

	return m_dBoneCreator.Add(aCreator);
}


bool TCharScript_Render::AddBodyPartToGroup(int index) // FUNCTION: SHH 0x1058a650
{
	if (!m_pCurrent)
		return false;

	if (index < 0 || index > m_dBoneCreator.Length())
		return false;

	m_pCurrent->m_dBodyParts.Add(index);
	return true;
}

bool TCharScript_Render::HideMaterialGroup(const TIDString& pGroupName, ICharacter* pCharacter, const TVector& vChSVelocity, float fRotSpeed, float fRandomize, int nEffectID) // STUB: SHH 0x1058a6a0 // Exact once TMatrix3::operator*(const TVector&) is inline in StdMathMatrix.h (it is only in PC/StdMathMatrix_pc.hpp, whose inline Matrix3Transform retail does not expand here).
{
	TCharScript_Render::TGroup* pGroup = FindGroup(pGroupName);
	if (!pGroup) return false;


	DisableMaterialGroup(pGroupName, pCharacter);


	for (int i = 0; i < pGroup->m_dBodyParts.Length(); i++)
	{

		TVector vWSVelocity = *pCharacter->Mtx_GetWorld().Get_Matrix3() * ((TGO::RandNormal() * fRandomize + vChSVelocity.Normal() * (1.0 - fRandomize)).Normal() * vChSVelocity.Length());


		TRotation rotation;


		rotation.angle = TGO::Rand(1.0f) * fRotSpeed;
		rotation.axis = *pCharacter->Mtx_GetWorld().Get_Matrix3() * TGO::RandNormal();


		TCharScript_Render::TBoneCreator& creator = m_dBoneCreator[pGroup->m_dBodyParts[i]];

		ChunkSystem::TSpawningChunk chunk = ChunkSystem::IChunkSystemManager::Instance()->ChunkSpawnBegin();

		chunk.Inst()->m_velocity = vWSVelocity;
		chunk.Inst()->m_angularVelocity = rotation.axis * (rotation.angle * 0.017453292f);
		ChunkSystem::THelpers::AlignChunkToBone(chunk.Inst(), pCharacter, creator.m_nameOfBone);
		chunk.Inst()->AssignMesh(creator.m_meshHandle);
		ChunkSystem::IChunkSystemManager::Instance()->ChunkSpawnEnd(chunk);
	}
	return true;
}
bool TCharScript_Render::EnableMaterialGroup(const TIDString& pGroupName, ICharacter* pCharacter) // FUNCTION: SHH 0x1058ad40
{
	return SetMaterialGroupState(pGroupName, pCharacter, true);
}

bool TCharScript_Render::DisableMaterialGroup(const TIDString& pGroupName, ICharacter* pCharacter) // FUNCTION: SHH 0x1058ad60
{
	return SetMaterialGroupState(pGroupName, pCharacter, false);
}

bool TCharScript_Render::SetMaterialGroupState(const TIDString& pGroupName, ICharacter* pCharacter, bool bActive) // FUNCTION: SHH 0x1058ad80
{
	TGroup* pGroup = FindGroup(pGroupName);
	if (!pGroup)
		return false;



	for (int i = 0; i < pGroup->m_dMaterialName.Length(); ++i)
	{
		if (!pCharacter->m_pMesh->m_pModel->SetMaterialVisibility(TIDString(pGroup->m_dMaterialName[i]), bActive))
		{
			Warning(WARNING_EnvironmentalArt, TString("Material '%s' not found in '%s'.", pGroup->m_dMaterialName[i], pCharacter->m_instanceName.ToCharPtr()));
		}
	}


	for (int j = 0; j < pGroup->m_dBones.Length(); ++j)
	{
		if (!bActive)
			pCharacter->pCapsules->Cap_DisablePermanent(pGroup->m_dBones[j].GetCapsule());
		else
			pCharacter->pCapsules->Cap_EnablePermanent(pGroup->m_dBones[j].GetCapsule());
	}
	return true;
}

TCharScript_Render::TGroup* TCharScript_Render::FindGroup(const TIDString& pName) // FUNCTION: SHH 0x1058afb0
{
	for (int i = 0; i < m_dGroup.Length(); ++i)
	{
		if (m_dGroup[i]->m_name == pName)
			return m_dGroup[i];
	}
	return 0;
}
bool TCharScript_Render::AddBoneToGroup(const TCapsuleRef& capsule) // FUNCTION: SHH 0x1058b030
{
	m_pCurrent->m_dBones.Add(capsule);
	return true;
}





void TCharScriptData::PreAITick(float elapsed) // FUNCTION: SHH 0x1058b060
{
	if (elapsed <= 0.0)
		return;

	Activate();
	m_pTargetFinder->Tick(elapsed);
	m_pTargetHomer->Tick(elapsed);
	m_grappleManager->Tick();
}





void TCharScriptData::PostAITick(float elapsed) // FUNCTION: SHH 0x1058b0d0
{
	if (elapsed <= 0.0)
		return;
	nav.Tick(elapsed, pCharacter);
}



bool TCharScriptData::IsActive() // FUNCTION: SHH 0x1058b110
{
	return true;
}


void TCharScriptData::Activate() // FUNCTION: SHH 0x1058b120
{
	omniMatrix = *TGO::Interface_MasterCamera()->GetCachedCameraMatrix().Get_Matrix3();

	Matrix3Inverse(&inverse_omniMatrix, &omniMatrix);

	charMatrix = *reinterpret_cast<const TMatrix3*>(pMatrix);

	Matrix3Inverse(&inverse_charMatrix, &charMatrix);
}


void TCharScriptData::Activation_Push(const char* pSource) // FUNCTION: SHH 0x1058b1a0
{
}

void TCharScriptData::Activation_Pop() // FUNCTION: SHH 0x1058b1b0
{
}


void TCharScriptData::ConvertCharToGlob(const TVector& charSpace, TVector& globSpace) // FUNCTION: SHH 0x1058b1c0
{
	Matrix3Transform(&globSpace, &charMatrix, &charSpace);
}

void TCharScriptData::ConvertGlobToChar(const TVector& globSpace, TVector& charSpace) // FUNCTION: SHH 0x1058b1f0
{
	Matrix3Transform(&charSpace, &inverse_charMatrix, &globSpace);
}

void TCharScriptData::ConvertCtrlToGlob(const TVector& ctrlSpace, TVector& globSpace) // FUNCTION: SHH 0x1058b220
{
	Matrix3Transform(&globSpace, &omniMatrix, &ctrlSpace);
}

void TCharScriptData::ConvertGlobToCtrl(const TVector& globSpace, TVector& ctrlSpace) // FUNCTION: SHH 0x1058b250
{
	Matrix3Transform(&ctrlSpace, &inverse_omniMatrix, &globSpace);
}

void TCharScriptData::ConvertCharToCtrl(const TVector& charSpace, TVector& ctrlSpace) // FUNCTION: SHH 0x1058b280
{
	TVector globSpace;
	ConvertCharToGlob(charSpace, globSpace);
	ConvertGlobToCtrl(globSpace, ctrlSpace);
}

TCharScriptData::TCharScriptData(ICharacter* pCharacter) // FUNCTION: SHH 0x1058b2c0
	: m_bUsingCharacterRelativeControls(true)
{
	lCommandLockCount = 0;
	flags = 24;
	this->pCharacter = pCharacter;
	pMatrix = &pCharacter->Mtx_GetWorld();
	pState = 0;
	hitWallAngle = 0.0f;
	pCapsules = 0;
	pPrev = 0;
	pNext = pScriptDataList;
	if (pScriptDataList)
		pScriptDataList->pPrev = this;
	pScriptDataList = this;
	m_bForceStateSwitch = false;
	m_pTargetFinder = 0;
	m_pInteractRecord = 0;
	m_grappleManager = 0;
	m_pLocalHealthManager = 0;
	m_pGroupMeshRender = 0;
	lastHitWallLocation.Set(0.0f, 0.0f, 0.0f);
	lastHitWallFacing.Set(0.0f, 1.0f, 0.0f);
	FinishInit();
}











TCharScriptData::~TCharScriptData() // FUNCTION: SHH 0x1058b4b0
{
	if (pPrev)
		pPrev->pNext = pNext;
	else {
		ASSERT(pScriptDataList == this);
		pScriptDataList = pNext;
	}
	if (pNext)
		pNext->pPrev = pPrev;
	delete m_pTargetHomer;
	delete m_pTargetFinder;
	delete m_grappleManager;
	delete m_pLocalHealthManager;
	delete m_pGroupMeshRender;
}

void TCharScriptData::FinishInit() // FUNCTION: SHH 0x1058b770
{
	m_pTargetFinder = new TTargetFinder(pCharacter);
	m_pTargetHomer = new TTargetHomer(pCharacter);
	m_grappleManager = new TGrappleManager(pCharacter);
	m_pInteractRecord = 0;
}

// FUNCTION: SHH 0x1058c670 ??0TCharScript_Physical@@QAE@XZ
// FUNCTION: SHH 0x1058c780 ??0TCharScript_Navigation@@QAE@XZ
// FUNCTION: SHH 0x1058c960 ??1TCharScript_Navigation@@UAE@XZ
// FUNCTION: SHH 0x1058cb20 ??_GTCharScript_Navigation@@UAEPAXI@Z
// FUNCTION: SHH 0x1058cb70 ??0TCharScript_Interact@@QAE@XZ
// FUNCTION: SHH 0x1058cc00 ??1TCharScript_Interact@@QAE@XZ
// FUNCTION: SHH 0x1058cc80 ??_GTCharScriptData@@UAEPAXI@Z
// FUNCTION: SHH 0x1058ccc0 ??1TCharScript_Physical@@QAE@XZ
// FUNCTION: SHH 0x1058cce0 ??1TTargetFinder@@QAE@XZ

// FUNCTION: SHH 0x1058f000 ??0?$TArray@PAUTReactionTable@@@@QAE@XZ
// FUNCTION: SHH 0x1058f080 ??0?$TArray@PAUTAttackTable@@@@QAE@XZ
// FUNCTION: SHH 0x1058f100 ??0?$TArray@PAUTDodgeTable@@@@QAE@XZ
// FUNCTION: SHH 0x105905d0 ??0?$TArray@PAUTAIBranch@@@@QAE@XZ
// FUNCTION: SHH 0x10590650 ??1?$TArray@PAUTAIBranch@@@@UAE@XZ
// FUNCTION: SHH 0x10590740 ?OnHeapSwitch@?$TArray@PAUTAIBranch@@@@UAEXXZ
// FUNCTION: SHH 0x10590780 ?OnHeapReset@?$TArray@PAUTAIBranch@@@@UAEXXZ
// FUNCTION: SHH 0x10590e80 ??_E?$TArray@PAUTAIBranch@@@@UAEPAXI@Z

template TArray<TReactionTable*>::TArray();
template TArray<TAttackTable*>::TArray();
template TArray<TDodgeTable*>::TArray();
template TArray<TAIBranch*>::TArray();
template TArray<TAIBranch*>::~TArray();
template void TArray<TAIBranch*>::OnHeapSwitch();
template void TArray<TAIBranch*>::OnHeapReset();
// FUNCTION: SHH 0x1058f180 ??0?$TArray@UTCapsuleRef@@@@QAE@XZ
template TArray<TCapsuleRef>::TArray();
// FUNCTION: SHH 0x1058f200 ??1?$TArray@UTCapsuleRef@@@@UAE@XZ
template TArray<TCapsuleRef>::~TArray();
// FUNCTION: SHH 0x1058f310 ?OnHeapSwitch@?$TArray@UTCapsuleRef@@@@UAEXXZ
template void TArray<TCapsuleRef>::OnHeapSwitch();
// FUNCTION: SHH 0x1058f350 ?OnHeapReset@?$TArray@UTCapsuleRef@@@@UAEXXZ
template void TArray<TCapsuleRef>::OnHeapReset();
// FUNCTION: SHH 0x1058f430 ?Add@?$TArray@UTCapsuleRef@@@@QAEHABUTCapsuleRef@@@Z
template int TArray<TCapsuleRef>::Add(TCapsuleRef const&);
// FUNCTION: SHH 0x105917e0 ?At@?$TArray@UTCapsuleRef@@@@QAEAAUTCapsuleRef@@H@Z
template TCapsuleRef& TArray<TCapsuleRef>::At(int);
// FUNCTION: SHH 0x105918d0 ?Expand@?$TArray@UTCapsuleRef@@@@AAEXH@Z
template void TArray<TCapsuleRef>::Expand(int);
// FUNCTION: SHH 0x10591970 ?MoveToNewBuffer@?$TArray@UTCapsuleRef@@@@AAEXXZ
template void TArray<TCapsuleRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x105927e0 ?SetAllocLength@?$TArray@UTCapsuleRef@@@@QAEXH@Z
template void TArray<TCapsuleRef>::SetAllocLength(int);
// FUNCTION: SHH 0x10592a10 ?Allocate@?$TArray@UTCapsuleRef@@@@CAPAUTCapsuleRef@@H@Z
template TCapsuleRef* TArray<TCapsuleRef>::Allocate(int);
// FUNCTION: SHH 0x10592e60 ?Erase@?$TArray@UTCapsuleRef@@@@QAEXPAUTCapsuleRef@@0@Z
template void TArray<TCapsuleRef>::Erase(TCapsuleRef*, TCapsuleRef*);
// FUNCTION: SHH 0x10590d80 ??_G?$TArray@UTCapsuleRef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1058cd70 ??1?$TArray@UTGTargetProspect@@@@UAE@XZ
template TArray<TGTargetProspect>::~TArray();
// FUNCTION: SHH 0x1058ce80 ?OnHeapSwitch@?$TArray@UTGTargetProspect@@@@UAEXXZ
template void TArray<TGTargetProspect>::OnHeapSwitch();
// FUNCTION: SHH 0x1058cec0 ?OnHeapReset@?$TArray@UTGTargetProspect@@@@UAEXXZ
template void TArray<TGTargetProspect>::OnHeapReset();
// FUNCTION: SHH 0x1058d730 ??0?$TArray@UTRule_LayerRule@@@@QAE@XZ
template TArray<TRule_LayerRule>::TArray();
// FUNCTION: SHH 0x1058d7b0 ??1?$TArray@UTRule_LayerRule@@@@UAE@XZ
template TArray<TRule_LayerRule>::~TArray();
// FUNCTION: SHH 0x1058d8b0 ?OnHeapSwitch@?$TArray@UTRule_LayerRule@@@@UAEXXZ
template void TArray<TRule_LayerRule>::OnHeapSwitch();
// FUNCTION: SHH 0x1058d8f0 ?OnHeapReset@?$TArray@UTRule_LayerRule@@@@UAEXXZ
template void TArray<TRule_LayerRule>::OnHeapReset();
// FUNCTION: SHH 0x10591490 ??$Destroy@PAUTRule_LayerRule@@@opt@@YAXPAUTRule_LayerRule@@0@Z
template void opt::Destroy<TRule_LayerRule*>(TRule_LayerRule*, TRule_LayerRule*);
// FUNCTION: SHH 0x10591500 ??1?$TArray@UTRule_LayerRuleData@@@@UAE@XZ
template TArray<TRule_LayerRuleData>::~TArray();
// FUNCTION: SHH 0x10591610 ?OnHeapSwitch@?$TArray@UTRule_LayerRuleData@@@@UAEXXZ
template void TArray<TRule_LayerRuleData>::OnHeapSwitch();
// FUNCTION: SHH 0x10591650 ?OnHeapReset@?$TArray@UTRule_LayerRuleData@@@@UAEXXZ
template void TArray<TRule_LayerRuleData>::OnHeapReset();
// FUNCTION: SHH 0x10590a40 ??_G?$TArray@UTGTargetProspect@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590b40 ??_G?$TArray@UTRule_LayerRule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10591730 ??_E?$TArray@UTRule_LayerRuleData@@@@UAEPAXI@Z


struct TRule_PickupRule;
struct TGCharInteraction;

// FUNCTION: SHH 0x1058cfa0 ??0?$TArray@UTRule_PickupRule@@@@QAE@XZ
template TArray<TRule_PickupRule>::TArray();
// FUNCTION: SHH 0x1058d020 ??1?$TArray@UTRule_PickupRule@@@@UAE@XZ
template TArray<TRule_PickupRule>::~TArray();
// FUNCTION: SHH 0x1058d120 ?OnHeapSwitch@?$TArray@UTRule_PickupRule@@@@UAEXXZ
template void TArray<TRule_PickupRule>::OnHeapSwitch();
// FUNCTION: SHH 0x1058d160 ?OnHeapReset@?$TArray@UTRule_PickupRule@@@@UAEXXZ
template void TArray<TRule_PickupRule>::OnHeapReset();
// FUNCTION: SHH 0x1058d230 ??0?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@QAE@XZ
template TArray<TCharScript_Navigation::TRule_WallNav*>::TArray();
// FUNCTION: SHH 0x1058d2b0 ??1?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@UAE@XZ
template TArray<TCharScript_Navigation::TRule_WallNav*>::~TArray();
// FUNCTION: SHH 0x1058d3a0 ?OnHeapSwitch@?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_WallNav*>::OnHeapSwitch();
// FUNCTION: SHH 0x1058d3e0 ?OnHeapReset@?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_WallNav*>::OnHeapReset();
// FUNCTION: SHH 0x1058d4a0 ??0?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAE@XZ
template TArray<TCharScript_Navigation::TRule_WallSplat>::TArray();
// FUNCTION: SHH 0x1058d520 ??1?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@UAE@XZ
template TArray<TCharScript_Navigation::TRule_WallSplat>::~TArray();
// FUNCTION: SHH 0x1058d620 ?OnHeapSwitch@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_WallSplat>::OnHeapSwitch();
// FUNCTION: SHH 0x1058d660 ?OnHeapReset@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_WallSplat>::OnHeapReset();
// FUNCTION: SHH 0x1058d9c0 ??0?$TArray@UTRule_PickupDropRule@TCharScript_Navigation@@@@QAE@XZ
template TArray<TCharScript_Navigation::TRule_PickupDropRule>::TArray();
// FUNCTION: SHH 0x1058da40 ??1?$TArray@UTRule_PickupDropRule@TCharScript_Navigation@@@@UAE@XZ
template TArray<TCharScript_Navigation::TRule_PickupDropRule>::~TArray();
// FUNCTION: SHH 0x1058db50 ?OnHeapSwitch@?$TArray@UTRule_PickupDropRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_PickupDropRule>::OnHeapSwitch();
// FUNCTION: SHH 0x1058db90 ?OnHeapReset@?$TArray@UTRule_PickupDropRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_PickupDropRule>::OnHeapReset();
// FUNCTION: SHH 0x1058dc70 ??0?$TArray@UTRule_CarryRule@TCharScript_Navigation@@@@QAE@XZ
template TArray<TCharScript_Navigation::TRule_CarryRule>::TArray();
// FUNCTION: SHH 0x1058dcf0 ??1?$TArray@UTRule_CarryRule@TCharScript_Navigation@@@@UAE@XZ
template TArray<TCharScript_Navigation::TRule_CarryRule>::~TArray();
// FUNCTION: SHH 0x1058de00 ?OnHeapSwitch@?$TArray@UTRule_CarryRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_CarryRule>::OnHeapSwitch();
// FUNCTION: SHH 0x1058de40 ?OnHeapReset@?$TArray@UTRule_CarryRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_CarryRule>::OnHeapReset();
// FUNCTION: SHH 0x1058df20 ??0?$TArray@UTRule_Magnet@@@@QAE@XZ
template TArray<TRule_Magnet>::TArray();
// FUNCTION: SHH 0x1058dfa0 ??1?$TArray@UTRule_Magnet@@@@UAE@XZ
template TArray<TRule_Magnet>::~TArray();
// FUNCTION: SHH 0x1058e0b0 ?OnHeapSwitch@?$TArray@UTRule_Magnet@@@@UAEXXZ
template void TArray<TRule_Magnet>::OnHeapSwitch();
// FUNCTION: SHH 0x1058e0f0 ?OnHeapReset@?$TArray@UTRule_Magnet@@@@UAEXXZ
template void TArray<TRule_Magnet>::OnHeapReset();
// FUNCTION: SHH 0x1058e1d0 ??0?$TArray@UTRule_PutAwayTakeOutRule@TCharScript_Navigation@@@@QAE@XZ
template TArray<TCharScript_Navigation::TRule_PutAwayTakeOutRule>::TArray();
// FUNCTION: SHH 0x1058e250 ??1?$TArray@UTRule_PutAwayTakeOutRule@TCharScript_Navigation@@@@UAE@XZ
template TArray<TCharScript_Navigation::TRule_PutAwayTakeOutRule>::~TArray();
// FUNCTION: SHH 0x1058e360 ?OnHeapSwitch@?$TArray@UTRule_PutAwayTakeOutRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_PutAwayTakeOutRule>::OnHeapSwitch();
// FUNCTION: SHH 0x1058e3a0 ?OnHeapReset@?$TArray@UTRule_PutAwayTakeOutRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_PutAwayTakeOutRule>::OnHeapReset();
// FUNCTION: SHH 0x1058e480 ??0?$TArray@UTRule_WeaponLayerRule@TCharScript_Navigation@@@@QAE@XZ
template TArray<TCharScript_Navigation::TRule_WeaponLayerRule>::TArray();
// FUNCTION: SHH 0x1058e500 ??1?$TArray@UTRule_WeaponLayerRule@TCharScript_Navigation@@@@UAE@XZ
template TArray<TCharScript_Navigation::TRule_WeaponLayerRule>::~TArray();
// FUNCTION: SHH 0x1058e610 ?OnHeapSwitch@?$TArray@UTRule_WeaponLayerRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_WeaponLayerRule>::OnHeapSwitch();
// FUNCTION: SHH 0x1058e650 ?OnHeapReset@?$TArray@UTRule_WeaponLayerRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_WeaponLayerRule>::OnHeapReset();
// FUNCTION: SHH 0x1058e730 ??0?$TArray@UTRule_ReloadRule@TCharScript_Navigation@@@@QAE@XZ
template TArray<TCharScript_Navigation::TRule_ReloadRule>::TArray();
// FUNCTION: SHH 0x1058e7b0 ??1?$TArray@UTRule_ReloadRule@TCharScript_Navigation@@@@UAE@XZ
template TArray<TCharScript_Navigation::TRule_ReloadRule>::~TArray();
// FUNCTION: SHH 0x1058e8c0 ?OnHeapSwitch@?$TArray@UTRule_ReloadRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_ReloadRule>::OnHeapSwitch();
// FUNCTION: SHH 0x1058e900 ?OnHeapReset@?$TArray@UTRule_ReloadRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_ReloadRule>::OnHeapReset();
// FUNCTION: SHH 0x1058e9e0 ??0?$TArray@UTRule_IdleRule@TCharScript_Navigation@@@@QAE@XZ
template TArray<TCharScript_Navigation::TRule_IdleRule>::TArray();
// FUNCTION: SHH 0x1058ea60 ??1?$TArray@UTRule_IdleRule@TCharScript_Navigation@@@@UAE@XZ
template TArray<TCharScript_Navigation::TRule_IdleRule>::~TArray();
// FUNCTION: SHH 0x1058eb70 ?OnHeapSwitch@?$TArray@UTRule_IdleRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_IdleRule>::OnHeapSwitch();
// FUNCTION: SHH 0x1058ebb0 ?OnHeapReset@?$TArray@UTRule_IdleRule@TCharScript_Navigation@@@@UAEXXZ
template void TArray<TCharScript_Navigation::TRule_IdleRule>::OnHeapReset();
// FUNCTION: SHH 0x1058ec90 ??0?$TArray@UTGCharInteraction@@@@QAE@XZ
template TArray<TGCharInteraction>::TArray();
// FUNCTION: SHH 0x1058ed10 ??1?$TArray@UTGCharInteraction@@@@UAE@XZ
template TArray<TGCharInteraction>::~TArray();
// FUNCTION: SHH 0x1058ee10 ?OnHeapSwitch@?$TArray@UTGCharInteraction@@@@UAEXXZ
template void TArray<TGCharInteraction>::OnHeapSwitch();
// FUNCTION: SHH 0x1058ee50 ?OnHeapReset@?$TArray@UTGCharInteraction@@@@UAEXXZ
template void TArray<TGCharInteraction>::OnHeapReset();
// FUNCTION: SHH 0x1058ef20 ??$ClearAndDelete@U?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@@@YAXAAU?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@@Z
template void ClearAndDelete<TArray<TCharScript_Navigation::TRule_WallNav*> >(TArray<TCharScript_Navigation::TRule_WallNav*>&);
// FUNCTION: SHH 0x1058f590 ??0?$TArray@PAUTGroup@TCharScript_Render@@@@QAE@XZ
template TArray<TCharScript_Render::TGroup*>::TArray();
// FUNCTION: SHH 0x1058f610 ??1?$TArray@PAUTGroup@TCharScript_Render@@@@UAE@XZ
template TArray<TCharScript_Render::TGroup*>::~TArray();
// FUNCTION: SHH 0x1058f700 ?Reset@?$TArray@PAUTGroup@TCharScript_Render@@@@QAEXXZ
template void TArray<TCharScript_Render::TGroup*>::Reset();
// FUNCTION: SHH 0x1058f7b0 ?OnHeapSwitch@?$TArray@PAUTGroup@TCharScript_Render@@@@UAEXXZ
template void TArray<TCharScript_Render::TGroup*>::OnHeapSwitch();
// FUNCTION: SHH 0x1058f7f0 ?OnHeapReset@?$TArray@PAUTGroup@TCharScript_Render@@@@UAEXXZ
template void TArray<TCharScript_Render::TGroup*>::OnHeapReset();
// FUNCTION: SHH 0x1058f8b0 ?Add@?$TArray@PAUTGroup@TCharScript_Render@@@@QAEHABQAUTGroup@TCharScript_Render@@@Z
template int TArray<TCharScript_Render::TGroup*>::Add(TCharScript_Render::TGroup* const&);
// FUNCTION: SHH 0x1058fa10 ??0?$TArray@UTBoneCreator@TCharScript_Render@@@@QAE@XZ
template TArray<TCharScript_Render::TBoneCreator>::TArray();
// FUNCTION: SHH 0x1058fa90 ??1?$TArray@UTBoneCreator@TCharScript_Render@@@@UAE@XZ
template TArray<TCharScript_Render::TBoneCreator>::~TArray();
// FUNCTION: SHH 0x1058fb90 ?Reset@?$TArray@UTBoneCreator@TCharScript_Render@@@@QAEXXZ
template void TArray<TCharScript_Render::TBoneCreator>::Reset();
// FUNCTION: SHH 0x1058fc50 ?OnHeapSwitch@?$TArray@UTBoneCreator@TCharScript_Render@@@@UAEXXZ
template void TArray<TCharScript_Render::TBoneCreator>::OnHeapSwitch();
// FUNCTION: SHH 0x1058fc90 ?OnHeapReset@?$TArray@UTBoneCreator@TCharScript_Render@@@@UAEXXZ
template void TArray<TCharScript_Render::TBoneCreator>::OnHeapReset();
// FUNCTION: SHH 0x1058fd60 ?Add@?$TArray@UTBoneCreator@TCharScript_Render@@@@QAEHABUTBoneCreator@TCharScript_Render@@@Z
template int TArray<TCharScript_Render::TBoneCreator>::Add(TCharScript_Render::TBoneCreator const&);
// FUNCTION: SHH 0x1058ff10 ?SetAllocLength@?$TArray@UTBoneCreator@TCharScript_Render@@@@QAEXH@Z
template void TArray<TCharScript_Render::TBoneCreator>::SetAllocLength(int);
// FUNCTION: SHH 0x105900e0 ??0?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAE@XZ
template TArray<TCharScript_LocalHealth::HPGroup*>::TArray();
// FUNCTION: SHH 0x10590160 ??1?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@UAE@XZ
template TArray<TCharScript_LocalHealth::HPGroup*>::~TArray();
// FUNCTION: SHH 0x10590250 ?Reset@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAEXXZ
template void TArray<TCharScript_LocalHealth::HPGroup*>::Reset();
// FUNCTION: SHH 0x10590300 ?OnHeapSwitch@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@UAEXXZ
template void TArray<TCharScript_LocalHealth::HPGroup*>::OnHeapSwitch();
// FUNCTION: SHH 0x10590340 ?OnHeapReset@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@UAEXXZ
template void TArray<TCharScript_LocalHealth::HPGroup*>::OnHeapReset();
// FUNCTION: SHH 0x10590400 ?Add@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAEHABQAUHPGroup@TCharScript_LocalHealth@@@Z
template int TArray<TCharScript_LocalHealth::HPGroup*>::Add(TCharScript_LocalHealth::HPGroup* const&);
// FUNCTION: SHH 0x10590560 ?Remove@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAE_NH@Z
template bool TArray<TCharScript_LocalHealth::HPGroup*>::Remove(int);
// FUNCTION: SHH 0x10590840 ??$ClearAndDelete@U?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@@@YAXAAU?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@@Z
template void ClearAndDelete<TArray<TCharScript_LocalHealth::HPGroup*> >(TArray<TCharScript_LocalHealth::HPGroup*>&);
// FUNCTION: SHH 0x10590960 ??$ClearAndDelete@U?$TArray@PAUTGroup@TCharScript_Render@@@@@@YAXAAU?$TArray@PAUTGroup@TCharScript_Render@@@@@Z
template void ClearAndDelete<TArray<TCharScript_Render::TGroup*> >(TArray<TCharScript_Render::TGroup*>&);
// FUNCTION: SHH 0x10590f50 ?At@?$TArray@UTRule_PickupRule@@@@QAEAAUTRule_PickupRule@@H@Z
template TRule_PickupRule& TArray<TRule_PickupRule>::At(int);
// FUNCTION: SHH 0x10591040 ??$Destroy@PAUTRule_PickupRule@@@opt@@YAXPAUTRule_PickupRule@@0@Z
template void opt::Destroy<TRule_PickupRule*>(TRule_PickupRule*, TRule_PickupRule*);
// FUNCTION: SHH 0x105910b0 ??1?$TArray@UTIKRule@@@@UAE@XZ
template TArray<TIKRule>::~TArray();
// FUNCTION: SHH 0x105911c0 ?OnHeapSwitch@?$TArray@UTIKRule@@@@UAEXXZ
template void TArray<TIKRule>::OnHeapSwitch();
// FUNCTION: SHH 0x10591200 ?OnHeapReset@?$TArray@UTIKRule@@@@UAEXXZ
template void TArray<TIKRule>::OnHeapReset();
// FUNCTION: SHH 0x10591320 ?Clear@?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@QAEXXZ
template void TArray<TCharScript_Navigation::TRule_WallNav*>::Clear();
// FUNCTION: SHH 0x105913a0 ?At@?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@QAEAAPAUTRule_WallNav@TCharScript_Navigation@@H@Z
template TCharScript_Navigation::TRule_WallNav*& TArray<TCharScript_Navigation::TRule_WallNav*>::At(int);
// FUNCTION: SHH 0x10591770 ??$Destroy@PAUTGCharInteraction@@@opt@@YAXPAUTGCharInteraction@@0@Z
template void opt::Destroy<TGCharInteraction*>(TGCharInteraction*, TGCharInteraction*);
// FUNCTION: SHH 0x10591a50 ?Clear@?$TArray@PAUTGroup@TCharScript_Render@@@@QAEXXZ
template void TArray<TCharScript_Render::TGroup*>::Clear();
// FUNCTION: SHH 0x10591ad0 ?At@?$TArray@PAUTGroup@TCharScript_Render@@@@QAEAAPAUTGroup@TCharScript_Render@@H@Z
template TCharScript_Render::TGroup*& TArray<TCharScript_Render::TGroup*>::At(int);
// FUNCTION: SHH 0x10591bc0 ?At@?$TArray@PAUTGroup@TCharScript_Render@@@@QBEABQAUTGroup@TCharScript_Render@@H@Z
template TCharScript_Render::TGroup* const& TArray<TCharScript_Render::TGroup*>::At(int)const ;
// FUNCTION: SHH 0x10591cb0 ?Expand@?$TArray@PAUTGroup@TCharScript_Render@@@@AAEXH@Z
template void TArray<TCharScript_Render::TGroup*>::Expand(int);
// FUNCTION: SHH 0x10591d50 ?MoveToNewBuffer@?$TArray@PAUTGroup@TCharScript_Render@@@@AAEXXZ
template void TArray<TCharScript_Render::TGroup*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10591e00 ?At@?$TArray@UTBoneCreator@TCharScript_Render@@@@QAEAAUTBoneCreator@TCharScript_Render@@H@Z
template TCharScript_Render::TBoneCreator& TArray<TCharScript_Render::TBoneCreator>::At(int);
// FUNCTION: SHH 0x10591ef0 ?At@?$TArray@UTBoneCreator@TCharScript_Render@@@@QBEABUTBoneCreator@TCharScript_Render@@H@Z
template TCharScript_Render::TBoneCreator const& TArray<TCharScript_Render::TBoneCreator>::At(int)const ;
// FUNCTION: SHH 0x10591fe0 ?Erase@?$TArray@UTBoneCreator@TCharScript_Render@@@@QAEXPAUTBoneCreator@TCharScript_Render@@0@Z
template void TArray<TCharScript_Render::TBoneCreator>::Erase(TCharScript_Render::TBoneCreator*, TCharScript_Render::TBoneCreator*);
// FUNCTION: SHH 0x105920d0 ?Expand@?$TArray@UTBoneCreator@TCharScript_Render@@@@AAEXH@Z
template void TArray<TCharScript_Render::TBoneCreator>::Expand(int);
// FUNCTION: SHH 0x10592170 ?Allocate@?$TArray@UTBoneCreator@TCharScript_Render@@@@CAPAUTBoneCreator@TCharScript_Render@@H@Z
template TCharScript_Render::TBoneCreator* TArray<TCharScript_Render::TBoneCreator>::Allocate(int);
// FUNCTION: SHH 0x105921c0 ?MoveToNewBuffer@?$TArray@UTBoneCreator@TCharScript_Render@@@@AAEXXZ
template void TArray<TCharScript_Render::TBoneCreator>::MoveToNewBuffer();
// FUNCTION: SHH 0x105922a0 ??$Destroy@PAUTBoneCreator@TCharScript_Render@@@opt@@YAXPAUTBoneCreator@TCharScript_Render@@0@Z
template void opt::Destroy<TCharScript_Render::TBoneCreator*>(TCharScript_Render::TBoneCreator*, TCharScript_Render::TBoneCreator*);
// FUNCTION: SHH 0x10592440 ?Clear@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAEXXZ
template void TArray<TCharScript_LocalHealth::HPGroup*>::Clear();
// FUNCTION: SHH 0x105924c0 ?At@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QBEABQAUHPGroup@TCharScript_LocalHealth@@H@Z
template TCharScript_LocalHealth::HPGroup* const& TArray<TCharScript_LocalHealth::HPGroup*>::At(int)const ;
// FUNCTION: SHH 0x105925b0 ?Erase@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAEXPAPAUHPGroup@TCharScript_LocalHealth@@0@Z
template void TArray<TCharScript_LocalHealth::HPGroup*>::Erase(TCharScript_LocalHealth::HPGroup**, TCharScript_LocalHealth::HPGroup**);
// FUNCTION: SHH 0x10592690 ?Expand@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@AAEXH@Z
template void TArray<TCharScript_LocalHealth::HPGroup*>::Expand(int);
// FUNCTION: SHH 0x10592730 ?MoveToNewBuffer@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@AAEXXZ
template void TArray<TCharScript_LocalHealth::HPGroup*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10592a60 ?SetAllocLength@?$TArray@PAUTGroup@TCharScript_Render@@@@QAEXH@Z
template void TArray<TCharScript_Render::TGroup*>::SetAllocLength(int);
// FUNCTION: SHH 0x10592c10 ?Allocate@?$TArray@PAUTGroup@TCharScript_Render@@@@CAPAPAUTGroup@TCharScript_Render@@H@Z
template TCharScript_Render::TGroup** TArray<TCharScript_Render::TGroup*>::Allocate(int);
// FUNCTION: SHH 0x10592c60 ?SetAllocLength@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAEXH@Z
template void TArray<TCharScript_LocalHealth::HPGroup*>::SetAllocLength(int);
// FUNCTION: SHH 0x10592e10 ?Allocate@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@CAPAPAUHPGroup@TCharScript_LocalHealth@@H@Z
template TCharScript_LocalHealth::HPGroup** TArray<TCharScript_LocalHealth::HPGroup*>::Allocate(int);
// FUNCTION: SHH 0x10592f60 ?Erase@?$TArray@PAUTGroup@TCharScript_Render@@@@QAEXPAPAUTGroup@TCharScript_Render@@0@Z
template void TArray<TCharScript_Render::TGroup*>::Erase(TCharScript_Render::TGroup**, TCharScript_Render::TGroup**);
// FUNCTION: SHH 0x10590a80 ??_G?$TArray@UTRule_PickupRule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590ac0 ??_G?$TArray@PAUTRule_WallNav@TCharScript_Navigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590b00 ??_E?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590b80 ??_G?$TArray@UTRule_PickupDropRule@TCharScript_Navigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590bc0 ??_E?$TArray@UTRule_CarryRule@TCharScript_Navigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590c00 ??_E?$TArray@UTRule_Magnet@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590c40 ??_G?$TArray@UTRule_PutAwayTakeOutRule@TCharScript_Navigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590c80 ??_G?$TArray@UTRule_WeaponLayerRule@TCharScript_Navigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590cc0 ??_E?$TArray@UTRule_ReloadRule@TCharScript_Navigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590d00 ??_E?$TArray@UTRule_IdleRule@TCharScript_Navigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590d40 ??_E?$TArray@UTGCharInteraction@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590dc0 ??_G?$TArray@PAUTGroup@TCharScript_Render@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590e00 ??_E?$TArray@UTBoneCreator@TCharScript_Render@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10590e40 ??_E?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105912e0 ??_E?$TArray@UTIKRule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1058c580 ??0TGroup@TCharScript_Render@@QAE@XZ
// FUNCTION: SHH 0x1058c4e0 ??4TBoneCreator@TCharScript_Render@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x1058c610 ??1TBoneCreator@TCharScript_Render@@QAE@XZ
// FUNCTION: SHH 0x10590ec0 ??1TGroup@TCharScript_Render@@QAE@XZ
// FUNCTION: SHH 0x10592350 ??$Move@PAUTBoneCreator@TCharScript_Render@@PAU12@@opt@@YAXPAUTBoneCreator@TCharScript_Render@@00@Z
// FUNCTION: SHH 0x1058c4a0 ??_ETCharScript_LocalHealth@@UAEPAXI@Z
