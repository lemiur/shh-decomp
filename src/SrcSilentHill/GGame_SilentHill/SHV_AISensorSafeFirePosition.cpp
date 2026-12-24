#include "SHV_AISensorSafeFirePosition.h"
#include "AI.h"
#include "GO.h"
#include "SHV_AIDatabaseSHV.h"
#include "../../SrcCore/GCore/AITools.h"
#include "../../SrcCore/GCore/AIActionAttack.h"
#include "ICharacter.h"
#include "StdCollision.h"
#include "StdMathMatrix.h"
#include "VariableOperationNames.h"
#undef GetObject














// Leaves the members unset. The first update decides whether there is a position.
TAISensorSafeFirePosition::TAISensorSafeFirePosition() // FUNCTION: SHH 0x10e00200
{

}
// Has nothing to release beyond the base sensor.
TAISensorSafeFirePosition::~TAISensorSafeFirePosition() // FUNCTION: SHH 0x10e00220
{

}
// Adds nothing to the setup of the base sensor.
void TAISensorSafeFirePosition::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10e00240
{
	Parent::InitSensor(eSensorType, pAI);
}
// Marks the safe firing position as unusable. The coordinates themselves are kept.
void TAISensorSafeFirePosition::ResetPosition() // FUNCTION: SHH 0x10e00260
{
	m_bPositionValid = false;
}
// Looks in six directions for a spot to sidestep to from which the AI can still safely shoot its target.
bool TAISensorSafeFirePosition::UpdateSensor() // FUNCTION: SHH 0x10e00280
{
	if (!m_pAI->GetBrain()->Get_TargetObject() ||
		!m_pAI->GetBrain()->Get_TargetVisibleRecently() ||
		m_pAI->GetBrain()->Get_TargetType() != TARGET_Character)
	{
		m_bPositionValid = false;
		return false;
	}

	float fDistance = TGO::RandInRange(
		static_cast<TAIDB_ConstantsRecordSHV*>(TAIDatabaseMgr::GetInstance()->GetConstantsRecord())->m_fDodgeStrafeDistanceMin,
		static_cast<TAIDB_ConstantsRecordSHV*>(TAIDatabaseMgr::GetInstance()->GetConstantsRecord())->m_fDodgeStrafeDistanceMax);

	static const TVector Directions[6] =
	{
		TVector(-1.0f, 0.0f, 0.0f),
		TVector(1.0f, 0.0f, 0.0f),
		TVector(0.5f, 0.0f, 0.5f),
		TVector(-0.5f, 0.0f, 0.5f),
		TVector(0.5f, 0.0f, -0.5f),
		TVector(-0.5f, 0.0f, -0.5f),
	};

	static const unsigned short Orders[3][6] =
	{
		{ 0, 1, 4, 5, 2, 3 },
		{ 1, 2, 4, 3, 5, 0 },
		{ 2, 5, 3, 4, 1, 0 },
	};

	unsigned int iOrder = TGO::RandInt(2);
	const unsigned short* pOrder = Orders[iOrder];

	TVector vDest;
	for (unsigned int iDir = 0; iDir < 6; ++iDir)
	{
		TVector vDir = Directions[pOrder[iDir]].Normal();
		if (IsGoodMovement(m_pAI, vDir, fDistance, vDest))
		{
			m_pAI->GetBrain()->Set_SelectAction(true);
			m_vSafeFirePosition = vDest;
			m_bPositionValid = true;
			return true;
		}
	}

	m_bPositionValid = false;
	return true;


















}
// Returns true and the spot if the AI may go there, can walk to it, and has a clear and safe shot from it.
bool TAISensorSafeFirePosition::IsGoodMovement(TAI* pAI, const TVector& vMoveDir, const float fDist, TVector& vGoodDest) // FUNCTION: SHH 0x10e00560
{
	TVector vToTarget = pAI->GetBrain()->Get_TargetPosition() - pAI->GetPosition();
	TVector vRight = (vToTarget % TVector::UNITY).Normal();

	TMatrix4 mChar = pAI->m_pCharacter->Mtx_GetWorld();
	TMatrix4 mCharInverse;
	Matrix4Inverse(&mCharInverse, &mChar);

	TVector vMoveDirLocal;
	Matrix3Transform(&vMoveDirLocal, mChar.Get_Matrix3(), &vMoveDir);

	TVector vDestPos = mChar.rl + vMoveDirLocal * fDist;
	TVector vNewEyePos = mChar.rl + vMoveDirLocal * (pAI->m_pCharacter->GetPrimaryBoundRadius() + fDist);
	TVector vCharacterEyeDelta = TGO::GetEyeLocation(pAI->m_pCharacter) - pAI->GetPosition();
	vNewEyePos += vCharacterEyeDelta;

	TCollision coll;
	IObject* pHitObject = 0;

	if (TAITools::CanMoveTo(m_pAI, vNewEyePos, 6.0f))
	{
		IObject* pTarget = TGO::GetObject(m_pAI->GetBrain()->Get_TargetObject(), false);
		if (pTarget)
		{
			if (TAITools::TargetVisibleFrom(m_pAI, &vNewEyePos, 0, 0, 0))
			{
				if (TAIActionAttack::SafeToAttack(pAI, &vNewEyePos))
				{
					if (pAI->IsWalkable(vNewEyePos, 0, true, 0.0f))
					{
						vGoodDest = vDestPos;
						return true;
					}
				}
			}
		}
	}

	return false;

















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e00960 ??_ETAISensorSafeFirePosition@@UAEPAXI@Z
