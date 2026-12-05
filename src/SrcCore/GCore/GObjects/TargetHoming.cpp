#include "TargetHoming.h"
#include "StdMathMatrix.h"
#include "StdMathTransform.h"
#include "GO.h"
#include "ICharacter.h"
#include "CharScriptImplement.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#ifdef GetObject
#undef GetObject
#endif

#define DEGREES_TO_RADIANS (3.14159265358979323846f / 180.0f)

inline float TTargetHomer::NormalizeAngle(float angle)
{
	while (angle > 3.14159265358979323846f)
		angle -= 2.0f * 3.14159265358979323846f;
	while (angle < -3.14159265358979323846f)
		angle += 2.0f * 3.14159265358979323846f;
	return angle;
}TTargetHomer::TTargetHomer(ICharacter* pCharacter) // FUNCTION: SHH 0x106ec560
{
	m_pMe = pCharacter;
	m_idTarget = 0;
	m_homingBone = -1;
	m_rotateDuration = 0.0f;
	m_moveDuration = 0.0f;
	m_moveElapsed = 0.0f;
	m_movePrevElapsed = 0.0f;
	m_rotateElapsed = 0.0f;
	m_rotatePrevElapsed = 0.0f;
	m_distance = 0.0f;
	m_rotationOffset = 0.0f;
	m_rotationRemaining = false;



}

TMatrix4 TTargetHomer::GetTargetMatrix(IObject* pObject) // FUNCTION: SHH 0x106ec620
{
	ICharacter* pChar = rtti_cast<ICharacter>(pObject);
	TMatrix4 m = pObject->Mtx_GetWorld();
	if (pChar)
	{
		if (m_homingBone < 0)
		{
			m.rl = pChar->GetAimAtPosition();
		}
		else
		{
			TMatrix4 boneMat;
			pChar->GetBoneWorldMatrixByIndex(static_cast<short>(m_homingBone), boneMat);
			m.rl = boneMat.rl;
		}
	}
	else if (m_vOffset.IsNonZero())
	{
		m.rl = m * m_vOffset;
	}
	return m;






}

void TTargetHomer::LockOnTarget(const THoming& homing) // STUB: SHH 0x106ec810 // Needs inline IsHoming() in TargetHoming.h and default arg bIncludeDisabled=false on TGO::GetObject in GO.h.
{
	ASSERTMSG(homing.m_homeTime < 5.0f, "Dangerous homing time.");

	if (homing.priority < m_lastPriority && (m_moveElapsed < m_moveDuration || m_rotateElapsed < m_rotateDuration))
		return;

	if (homing.idTarget == 0)
		return;

	m_idTarget = homing.idTarget;






	ASSERTMSG(m_idTarget != m_pMe->GetID(), "Attempting to home on self!");
	ASSERTMSG(TGO::GetObject(m_idTarget, false) != NULL, "Attempting to lock on to an invalid object!");

	m_distance = static_cast<float>(homing.distance);
	m_moveDuration = homing.m_homeTime;
	if (homing.nDegsPerSec > 0)
	{
		m_rotateDuration = static_cast<float>(homing.nDegsPerSec) * DEGREES_TO_RADIANS;
	}
	else
	{
		m_rotateDuration = 0.0f;
	}
	m_rotationRemaining = false;
	m_moveElapsed = 0.0f;
	m_movePrevElapsed = 0.0f;
	m_rotateElapsed = 0.0f;
	m_rotatePrevElapsed = 0.0f;

	m_vOffset.Set(homing.xOffset, 0.0f, homing.zOffset);
	if (m_vOffset.LengthSquared() > 0.0)
	{
		m_distance = 0.0f;
	}
	m_homingBone = homing.boneIndex;
	Initialize(static_cast<float>(homing.nDegsOffset) * DEGREES_TO_RADIANS);







}

void TTargetHomer::Initialize(float rotationOffset) // STUB: SHH 0x106ecbc0 // Blocked on TVector::Normal() inlining (lever #25).
{
	IObject* pObj = TGO::GetObject(m_idTarget, false);
	if (pObj)
	{
		ICharacter* pChar = rtti_cast<ICharacter>(pObj);
		if (pChar && pChar->m_antiHoming >= 1.0)
		{
			UnlockTarget();
			return;
		}

		TVector targetPos = GetTargetMatrix(pObj).rl;
		TVector vDiff = targetPos - m_pMe->Mtx_GetWorld().rl;
		vDiff.y = 0.0f;
		m_moveDist = vDiff.Length() - m_distance;
		m_prevMoveDist = m_moveDist;
		m_moveDir = vDiff.Normal();
		m_lastTargetPos = targetPos;

		TVector curFacing = m_pMe->Mtx_GetWorld().rz;
		TVector destFacing = m_moveDir;
		m_startAngle = NormalizeAngle(MATan(curFacing.z, curFacing.x));
		m_rotationOffset = NormalizeAngle(rotationOffset);
		m_endAngle = NormalizeAngle(MATan(destFacing.z, destFacing.x) + rotationOffset);

		if (m_rotateDuration == 0.0)
		{
			m_rotateDuration = m_moveDuration;
			m_rotationRemaining = (curFacing ^ destFacing) != 0.0f;
		}
		else
		{
			float angle = MACos(curFacing ^ destFacing);
			float duration = angle / m_rotateDuration;
			m_rotateDuration = duration;
			m_rotationRemaining = angle != 0.0;
		}
	}
	else
	{
		UnlockTarget();
	}








}

void TTargetHomer::ApplyMovement(const TVector& movement, const TVector& facing, const TRotation& rotation) // FUNCTION: SHH 0x106ed1b0
{
	const TRotation* pRot = NULL;
	if (rotation.angle != 0.0)
		pRot = &rotation;

	bool bSaveGravity = m_pMe->m_enableGravity;
	m_pMe->m_enableGravity = false;
	TVector saveVelocity = m_pMe->GetVelocity();
	m_pMe->SetVelocityZero();
	TVector adjustedMovement = m_pMe->GameAdjustQueuedMotion(movement, 0.0f);
	TGO::MoveRelative(m_pMe, 0.0f, adjustedMovement, pRot, true);
	m_pMe->SetVelocity(saveVelocity);
	m_pMe->m_enableGravity = bSaveGravity;
	m_pMe->m_intendedFacingDir = facing;
	m_pMe->pScriptData->Activate();
	m_pMe->pScriptData->nav.fScriptSpeed = 0.0f;
	m_pMe->pScriptData->nav.iScriptDir = 0;














}

void TTargetHomer::Tick(float elapsed) // STUB: SHH 0x106ed350 // Needs the homing interpolation and completion checks.
{
	// Needs the homing interpolation and completion checks.




























































































}
// STUB: SHH 0x106ee2c0 ?Set@TRotation@@QAEXABUTAxisAngle@@@Z // The inline rotation helper is emitted by the homing code.
