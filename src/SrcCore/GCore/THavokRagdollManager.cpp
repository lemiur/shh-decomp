#include "THavokRagdollManager.h"
#include "../GHavokPhysics/HavokRagdoll.h"
#include "StdString.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"
#include "../GHavokPhysics/HavokMapper.h"

















THavokRagdollManager::THavokRagdollManager() : m_pRagdoll(0), m_pMapping(0) // FUNCTION: SHH 0x10894280
{
	m_dFrozenBoneNames.Clear();


}

THavokRagdollManager::~THavokRagdollManager() // FUNCTION: SHH 0x108942f0
{
	delete GetRagdoll();
	delete GetMapper();

	m_pRagdoll = 0;
	m_pMapping = 0;
}

void THavokRagdollManager::Tick(float elapsed, const TMatrix4& modelToWld) // FUNCTION: SHH 0x108943c0
{
	if (m_pRagdoll)
		m_pRagdoll->Tick(elapsed, modelToWld);
}



void THavokRagdollManager::Load(const physics::TMeshCollisionData* pCollisionFileData, hkaSkeleton* pHkSkelChar) // FUNCTION: SHH 0x108943f0
{
	LoadRagdoll(pCollisionFileData);
	LoadRagdollMapping(pHkSkelChar);
}

bool THavokRagdollManager::LoadRagdoll(const physics::TMeshCollisionData* pCollisionFileData) // STUB: SHH 0x10894420 // Needs Havok ragdoll creation and ownership.
{
	// Needs Havok ragdoll creation and ownership.
	return false;








}

bool THavokRagdollManager::LoadRagdollMapping(hkaSkeleton* pHkSkelChar) // STUB: SHH 0x108944d0 // Needs the Havok skeleton mapping resource.
{
	// Needs the Havok skeleton mapping resource.
	return false;




}

TVector THavokRagdollManager::GetRenderOffset() // STUB: SHH 0x10894570 // Needs the ragdoll root-pose extraction.
{
	// Needs the ragdoll root-pose extraction.
	return TVector();













}

bool THavokRagdollManager::FreezeTranslationOfRagdollBone(const TIDString& boneName) // FUNCTION: SHH 0x108946b0
{
	if (GetRagdoll())
	{
		return GetRagdoll()->FreezeTranslationOfRagdollBone(boneName);
	}
	return false;
}


void THavokRagdollManager::SetTranslationOfFrozenRagdollBone(const TIDString& boneName, const TMatrix4& modelToWorld, bool bUpdateAllRigidBodies) // FUNCTION: SHH 0x108946f0
{
	if (GetRagdoll())
		GetRagdoll()->SetTranslationOfFrozenRagdollBone(boneName, modelToWorld);
}



bool THavokRagdollManager::UnfreezeTranslationOfRagdollBone(const TIDString& boneName) // FUNCTION: SHH 0x10894730
{
	if (GetRagdoll())
	{
		return GetRagdoll()->UnfreezeTranslationOfRagdollBone(boneName);
	}
	return false;
}


void THavokRagdollManager::GetRagdollBoneNames(TArray<TIDString>& ragdollBoneNames) // STUB: SHH 0x10894770 // Needs the Havok resource/mapping or bone-pose API.
{





}

bool THavokRagdollManager::NoRagdollOrAtRest() const // FUNCTION: SHH 0x10894820
{
	// Retail tests for absence again before it considers the ragdoll's activity (R36).
	return !HasRagdoll() && (!HasRagdoll() || !m_pRagdoll->GetActive());
}

// STUB: SHH 0x10894a00 (no PDB evidence: ??C?$TResource@UTHavokSkeletonData@HavokAnimationAPI@@@@QBEPBUTHavokSkeletonData@HavokAnimationAPI@@XZ) // Needs the Havok resource/mapping or bone-pose API.
