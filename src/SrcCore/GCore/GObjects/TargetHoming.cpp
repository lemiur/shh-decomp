#include "TargetHoming.h"
#include "StdMathMatrix.h"
#include "StdMathTransform.h"
#include "GO.h"
#include "ICharacter.h"
#include "CharScriptImplement.h"
#include "GCharGrappling.h"
#include "StdAssert.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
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
}
TTargetHomer::TTargetHomer(ICharacter* pCharacter) // FUNCTION: SHH 0x106ec560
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
// Returns the target's matrix, moved to a character's homing bone or aim point, or else by the offset.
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
// Starts homing in on the given target. m_lastPriority is never set, so the priority check is not reliable.
void TTargetHomer::LockOnTarget(const THoming& homing) // FUNCTION: SHH 0x106ec810
{
	ASSERTMSG(homing.m_homeTime < 5.0f, "Dangerous homing time.");

	if (homing.priority < m_lastPriority && IsHoming())
		return;

	if (homing.idTarget == 0)
		return;

	m_idTarget = homing.idTarget;





	ASSERTMSG(m_idTarget != m_pMe->GetID(), "Attempting to home on self!");
	ASSERTMSG(TGO::GetObject(m_idTarget) != NULL, "Attempting to lock on to an invalid object!");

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
// Works out the way to go and the angle to turn. Gives up if the target is gone or immune to homing.
void TTargetHomer::Initialize(float rotationOffset) // FUNCTION: SHH 0x106ecbc0
{
	IObject* pObj = TGO::GetObject(m_idTarget, false);
	if (pObj)
	{
		ICharacter* pChar = rtti_cast<ICharacter>(pObj);
		if (pChar && pChar->m_antiHoming >= 1.0)
		{
			UnlockTarget();
		}
		else
		{
			TVector targetPos = GetTargetMatrix(pObj).rl;
			TVector vDiff = targetPos - m_pMe->Mtx_GetWorld().rl;
			vDiff.y = 0.0f;
			m_moveDist = vDiff.Length() - m_distance;
			m_prevMoveDist = m_moveDist;
			m_moveDir = vDiff.Normal();
			m_lastTargetPos = targetPos;

			TVector curFacing = m_pMe->Mtx_GetWorld().rz;
			TVector destFacing = m_moveDir;
			m_startAngle = NormalizeAngle(MATan(curFacing.x, curFacing.z));
			m_rotationOffset = NormalizeAngle(rotationOffset);
			m_endAngle = NormalizeAngle(MATan(destFacing.x, destFacing.z) + rotationOffset);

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
	}
	else
	{
		UnlockTarget();
	}







}
// Moves and turns the character one step, with gravity and velocity suspended and scripted movement cleared.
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
// Eases a fraction from 0 to 1 in and out, so that the homing starts and ends smoothly.
inline float TTargetHomer::SmoothScale(float scale)
{
	float sq = scale * scale;
	return sq * 3.0 - sq * 2.0 * scale;
}
// Moves and turns the character toward its target. A grapple or a lost, ghosted or immune target ends it.
void TTargetHomer::Tick(float elapsed) // FUNCTION: SHH 0x106ed350
{
	if (m_pMe->pScriptData->m_grappleManager->IsGrappling())
		UnlockTarget();

	if (IsHoming())
	{
		IObject* pObject = TGO::GetObject(m_idTarget, false);

		if (pObject && !pObject->Ghosted())
		{
			float percentCut = 1.0f;
			ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
			if (pCharacter)
			{
				if (pCharacter->m_antiHoming >= 1.0)
				{
					UnlockTarget();
					return;
				}
				else
				{
					percentCut -= pCharacter->m_antiHoming;
				}
			}

			const TMatrix4& matrix = m_pMe->Mtx_GetWorld();
			TMatrix4 targetMatrix = GetTargetMatrix(pObject);

			m_movePrevElapsed = m_moveElapsed;
			m_moveElapsed += elapsed;
			if (m_moveElapsed > m_moveDuration)
				m_moveElapsed = m_moveDuration;

			m_rotatePrevElapsed = m_rotateElapsed;
			m_rotateElapsed += elapsed;
			if (m_rotateElapsed > m_rotateDuration)
				m_rotateElapsed = m_rotateDuration;

			TRotation finalRot;
			if (m_rotationRemaining)
			{
				float scale = SmoothScale(m_rotateElapsed * (1.0 / m_rotateDuration));
				float prevScale = SmoothScale(m_rotatePrevElapsed * (1.0 / m_rotateDuration));

				TVector deltaVector = targetMatrix.rl - matrix.rl;
				float endDelta = MATan(deltaVector.x, deltaVector.z) + m_rotationOffset - m_endAngle;

				float angleDelta = NormalizeAngle((m_endAngle - m_startAngle) + endDelta);
				float finalAngle = m_startAngle + angleDelta * scale;
				float prevFinalAngle = m_startAngle + angleDelta * prevScale;

				finalRot.Set(TAxisAngle(matrix.ry, finalAngle - prevFinalAngle));
			}

			TVector finalMove(0.0f, 0.0f, 0.0f);
			if (m_distance >= 0.0)
			{
				float scale = SmoothScale(m_moveElapsed * (1.0 / m_moveDuration));
				float prevScale = SmoothScale(m_movePrevElapsed * (1.0 / m_moveDuration));

				m_prevMoveDist = m_moveDist;
				TVector targetDelta = targetMatrix.rl - m_lastTargetPos;
				m_moveDist += targetDelta ^ m_moveDir;

				float moveDelta = m_moveDist * scale;
				float prevMoveDelta = m_prevMoveDist * prevScale;

				m_lastTargetPos = targetMatrix.rl;
				finalMove = m_moveDir * (moveDelta - prevMoveDelta);
			}

			ApplyMovement(finalMove, matrix.rz, finalRot);
		}
		else
		{
			m_moveDuration = 0.0f;
			m_rotateDuration = 0.0f;
		}
	}
}

