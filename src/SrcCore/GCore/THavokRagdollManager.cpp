#include "THavokRagdollManager.h"
#include "../GHavokPhysics/HavokRagdoll.h"
#include "StdString.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"


















THavokRagdollManager::THavokRagdollManager() : m_pRagdoll(0), m_pMapping(0) // FUNCTION: SHH 0x10894280
{
	m_dFrozenBoneNames.Clear();


}

THavokRagdollManager::~THavokRagdollManager() // STUB: SHH 0x108942f0 // Needs the Havok resource/mapping or bone-pose API.
{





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

bool THavokRagdollManager::FreezeTranslationOfRagdollBone(const TIDString& boneName) // STUB: SHH 0x108946b0 // Needs the Havok resource/mapping or bone-pose API.
{
	return m_pRagdoll ? m_pRagdoll->FreezeTranslationOfRagdollBone(boneName) : false;



}


void THavokRagdollManager::SetTranslationOfFrozenRagdollBone(const TIDString& boneName, const TMatrix4& modelToWorld, bool bUpdateAllRigidBodies) // STUB: SHH 0x108946f0 // Needs the Havok resource/mapping or bone-pose API.
{
	if (m_pRagdoll)
		m_pRagdoll->SetTranslationOfFrozenRagdollBone(boneName, modelToWorld);
}



bool THavokRagdollManager::UnfreezeTranslationOfRagdollBone(const TIDString& boneName) // STUB: SHH 0x10894730 // Needs the Havok resource/mapping or bone-pose API.
{
	return m_pRagdoll ? m_pRagdoll->UnfreezeTranslationOfRagdollBone(boneName) : false;



}


void THavokRagdollManager::GetRagdollBoneNames(TArray<TIDString>& ragdollBoneNames) // STUB: SHH 0x10894770 // Needs the Havok resource/mapping or bone-pose API.
{





}

bool THavokRagdollManager::NoRagdollOrAtRest() const // STUB: SHH 0x10894820 // Needs the Havok resource/mapping or bone-pose API.
{
	return !m_pRagdoll || (m_pRagdoll && !m_pRagdoll->GetActive());
}

// STUB: SHH 0x10894a00 (no PDB evidence: ??C?$TResource@UTHavokSkeletonData@HavokAnimationAPI@@@@QBEPBUTHavokSkeletonData@HavokAnimationAPI@@XZ) // Needs the Havok resource/mapping or bone-pose API.
