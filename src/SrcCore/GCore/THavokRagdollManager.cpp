#include "RenderAPI.h"
#include "THavokRagdollManager.h"
#include "../GHavokPhysics/HavokRagdoll.h"
#include "StdString.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"
#include "../GHavokPhysics/HavokMapper.h"
#include "../../Slayer/Tools/HavokTools/HavokSerialization.h"
#include "../GHavokPhysics/HavokRigidBodyApi.h"
#include "HavokAnimationAPI.h"
#include "GObjects/IObject.h"
#include "../../Slayer/Tools/HavokTools/BoneGroupFileNames.h"










// Starts without a ragdoll. Load() creates one if the mesh has the data for it.
THavokRagdollManager::THavokRagdollManager() : m_pRagdoll(0), m_pMapping(0) // FUNCTION: SHH 0x10894280
{
	m_dFrozenBoneNames.Clear();


}
// Deletes the ragdoll and its bone mapping.
THavokRagdollManager::~THavokRagdollManager() // FUNCTION: SHH 0x108942f0
{
	delete GetRagdoll();
	delete GetMapper();

	m_pRagdoll = 0;
	m_pMapping = 0;
}
// Updates the ragdoll, if there is one. This has no effect while the ragdoll is inactive.
void THavokRagdollManager::Tick(float elapsed, const TMatrix4& modelToWld) // FUNCTION: SHH 0x108943c0
{
	if (m_pRagdoll)
		m_pRagdoll->Tick(elapsed, modelToWld);
}

// Creates the ragdoll from the mesh's collision data and maps its bones to the character's skeleton. Without
// ragdoll data in the mesh, neither is created.
void THavokRagdollManager::Load(const physics::TMeshCollisionData* pCollisionFileData, hkaSkeleton* pHkSkelChar) // FUNCTION: SHH 0x108943f0
{
	LoadRagdoll(pCollisionFileData);
	LoadRagdollMapping(pHkSkelChar);
}
// Creates the ragdoll as a copy of the one in the collision data, if there is one. Always returns true.
bool THavokRagdollManager::LoadRagdoll(const physics::TMeshCollisionData* pCollisionFileData) // FUNCTION: SHH 0x10894420
{


	if (pCollisionFileData->m_ragdollInstance)
	{
		hkaRagdollInstance* pInst = pCollisionFileData->m_ragdollInstance->clone(0);
		m_pRagdoll = new physics::TRagdoll(pInst);
	}



	return true;
}
// Creates the mapping between skeleton and ragdoll bones, if there is a ragdoll. Always returns true.
bool THavokRagdollManager::LoadRagdollMapping(hkaSkeleton* pHkSkelChar) // FUNCTION: SHH 0x108944d0
{

	if (m_pRagdoll)
	{
		m_pMapping = new physics::TRagdollMapper(pHkSkelChar, const_cast<hkaSkeleton*>(m_pRagdoll->m_RagdollInstance->m_skeleton));
	}

	return true;
}
// Returns the offset from the owner to an active ragdoll's first mapped bone after the root, or else zero.
TVector THavokRagdollManager::GetRenderOffset() // FUNCTION: SHH 0x10894570
{
	if (m_pRagdoll && m_pMapping && m_pRagdoll->m_hvkSkel && m_pRagdoll->GetActive())
	{

		unsigned int ragBone = (unsigned int)-1;
		for (unsigned int i = 1; ragBone == (unsigned int)-1 && i < (unsigned int)m_pRagdoll->m_hvkSkel->GetNumBones(); ++i)
		{
			ragBone = m_pMapping->MapSkelBoneToRagdollBone(i);
		}


		if (ragBone != (unsigned int)-1)
		{

			return m_pRagdoll->GetPositionOfRagdollBone(ragBone) - m_pRagdoll->GetOwner()->Mtx_GetWorld().rl;
		}
	}
	return TVector::ZERO;
}
// Fixes a ragdoll bone in place, so that physics can't move it. Always returns false, even on success.
bool THavokRagdollManager::FreezeTranslationOfRagdollBone(const TIDString& boneName) // FUNCTION: SHH 0x108946b0
{
	if (GetRagdoll())
	{
		return GetRagdoll()->FreezeTranslationOfRagdollBone(boneName);
	}
	return false;
}

// Moves a frozen ragdoll bone to a new position and rotation. bUpdateAllRigidBodies is ignored.
void THavokRagdollManager::SetTranslationOfFrozenRagdollBone(const TIDString& boneName, const TMatrix4& modelToWorld, bool bUpdateAllRigidBodies) // FUNCTION: SHH 0x108946f0
{
	if (GetRagdoll())
		GetRagdoll()->SetTranslationOfFrozenRagdollBone(boneName, modelToWorld);
}


// Lets physics move a frozen ragdoll bone again. Always returns false, even if the bone was found and released.
bool THavokRagdollManager::UnfreezeTranslationOfRagdollBone(const TIDString& boneName) // FUNCTION: SHH 0x10894730
{
	if (GetRagdoll())
	{
		return GetRagdoll()->UnfreezeTranslationOfRagdollBone(boneName);
	}
	return false;
}

// Lists the names of all ragdoll bones. There must be a ragdoll.
void THavokRagdollManager::GetRagdollBoneNames(TArray<TIDString>& ragdollBoneNames) // FUNCTION: SHH 0x10894770
{
	ragdollBoneNames.Clear();
	for (int i = 0, numberOfBones = GetRagdoll()->GetNumRagdollBones(); i < numberOfBones; ++i)
	{
		ragdollBoneNames.Add(TIDString(GetRagdoll()->GetRagdollBoneName(i)));
	}
}
// Returns true only if there is no ragdoll. Contrary to the name, a ragdoll at rest gives false.
bool THavokRagdollManager::NoRagdollOrAtRest() const // FUNCTION: SHH 0x10894820
{
	// Retail tests for absence again before it considers the ragdoll's activity (R36).
	return !HasRagdoll() && (!HasRagdoll() || !m_pRagdoll->GetActive());
}

// FUNCTION: SHH 0x10894a00 ??C?$TResource@UTHavokSkeletonData@HavokAnimationAPI@@@@QBEPBUTHavokSkeletonData@HavokAnimationAPI@@XZ
