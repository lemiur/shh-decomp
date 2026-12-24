#include "GMAnimMeshAHO.h"
#include "StdAssert.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"
#include "StdTime.h"






































// Starts with positioning off. An AHO (animation helper object) is the reference object that an animation was
// made around. The character is moved so that it stays in the right place relative to it.
TGMAnimMeshAHO::TGMAnimMeshAHO() : m_AHOAnimSlot(0), m_TweenWeight(0.0f), m_AHOTweenTime(0.0f), m_GiveUpTimer(0.0f), m_lastGoodElapsed(0.0f), m_AHOWorldMtx(true), m_bUseAHO(false), m_bUseIdentityWhenNoAHO(false), m_bUpdateOnce(false), m_bAHORefreshed(false), m_bTransformRefreshed(false), m_bSmallTrans(true), m_bSmallRot(true) // FUNCTION: SHH 0x10bfbfd0
{
}
// Nothing to release beyond the members.
TGMAnimMeshAHO::~TGMAnimMeshAHO() // FUNCTION: SHH 0x10bfc140
{
}

// Returns the character's movement for this update. While positioning is on, this is the step that puts the
// character in the right place relative to the AHO; otherwise it is the plain root motion.
void TGMAnimMeshAHO::ComputeAccumulatedMatrixDelta(TQuat& dstRot, TVector& dstTrans, const TMatrix4& charMtx, float dt, float animTranslationOnlyScalingFactor) // FUNCTION: SHH 0x10bfc160
{
	TGMAnimMesh::ComputeAccumulatedMatrixDelta(dstRot, dstTrans, charMtx, dt);

	if (m_bUseAHO)
	{
		UpdateAHOTween(charMtx, dt);

		if (m_bTransformRefreshed)
			UpdateCharacterTarget(charMtx);
		CalcDelta(dstTrans, dstRot, charMtx, dt, animTranslationOnlyScalingFactor);

		m_bAHORefreshed = false;
	}
	else
	{
		m_bSmallRot = true;
		m_bSmallTrans = true;
	}
}

// Computes the move, and the turn around the Y axis, from the character's current place to the place that the
// animation has relative to the AHO. Also notes whether the tween is over. The turn counts as finished when it
// is small or when the give-up timer has run out.
void TGMAnimMeshAHO::CalcDelta(TVector& dstTrans, TQuat& dstRot, const TMatrix4& charMtx, const float dt, float animTranslationOnlyScalingFactor) // FUNCTION: SHH 0x10bfc210
{
	TMatrix4 curAnimDeltaTM;

	if (!m_bUseIdentityWhenNoAHO)
	{
		float curAnimTime = GetSlotState(0).GetPlayState().m_entries[m_AHOAnimSlot].m_time;
		TGMMesh::AnimMatrixDelta(curAnimDeltaTM, 0.0f, curAnimTime, m_AHOAnimHandle, false);
	}
	else
		curAnimDeltaTM.Identity();


	curAnimDeltaTM.rl *= animTranslationOnlyScalingFactor;



	TMatrix4 CharTM_NoAnim = m_CharInAhoSpaceTM * m_AHOWorldMtx;


	TMatrix4 PredictedCurCharTM = curAnimDeltaTM * CharTM_NoAnim;









	TMatrix4 charInvTM;
	Matrix4Inverse(&charInvTM, &charMtx);




	TMatrix4 FinalTM_in_CurCharSpace = PredictedCurCharTM * charInvTM;

	dstTrans = FinalTM_in_CurCharSpace.rl;

	m_bSmallTrans = false;
	if (m_AHOTweenTime == 0.0f)
	{
		m_bSmallTrans = true;
	}





	TVector fwdVec = FinalTM_in_CurCharSpace.rz;
	fwdVec.y = 0.0f;

	fwdVec.Normalize();


	float fwdDot = fwdVec ^ TVector(0.0f, 0.0f, 1.0f);
	float angle = MACos(fwdDot);

	TVector Crossed = TVector(0.0f, 0.0f, 1.0f) % FinalTM_in_CurCharSpace.rz;
	bool bAngleDir = Crossed.y >= 0.0f;

	if (bAngleDir)
		angle *= -1.0f;

	TAxisAngle aa(TVector(0.0f, 1.0f, 0.0f), angle);
	dstRot.Set(aa);



















	m_bSmallRot = false;
	if (m_AHOTweenTime == 0.0f)
	{
		if ((MathAbs(dstRot.x) < 0.02f && MathAbs(dstRot.y) < 0.02f && MathAbs(dstRot.z) < 0.02f) || m_GiveUpTimer == 0.0f)







			m_bSmallRot = true;
	}

}

// Reads the animation's AHO data; an identity, if allowed, always replaces it. With neither, positioning ends.
void TGMAnimMeshAHO::RefreshAHOTransformMtx() // FUNCTION: SHH 0x10bfc720
{
	if (!m_bUseAHO)
	{
		m_bAHORefreshed = false;
		return;
	}


	bool bFoundAHO = false;
	TMatrix4 InitialAnimDelta(true);

	for (int i = 0; !bFoundAHO && i < 32; ++i)
	{
		TResource<HavokAnimationAPI::THavokAnimData> anim = GetSlotState(0).GetPlayState().m_entries[i].m_animation;

		if (anim.IsPtrValid() && TAnimationAPI::Anim_HasAHOData(anim))
		{




			bFoundAHO = true;


			TAnimationAPI::Anim_GetAHOTransformTM(anim, m_CharInAhoSpaceTM);

			m_AHOAnimSlot = i;









			float animTime = GetSlotState(0).GetPlayState().m_entries[i].m_time;



			m_AHOAnimHandle = anim;
			TGMMesh::AnimMatrixDelta(InitialAnimDelta, 0.0f, animTime, m_AHOAnimHandle, false);


			break;
		}
	}
	if (m_bUseIdentityWhenNoAHO)
	{
		m_AHOAnimSlot = 0;
		m_AHOAnimHandle = 0;
		m_CharInAhoSpaceTM.Identity();
		bFoundAHO = true;
	}
	if (!bFoundAHO)
	{
		m_AhoInCharSpaceTM.Identity();
		m_CharInAhoSpaceTM.Identity();
		m_InitialAnimDeltaInv.Identity();
		m_bUseAHO = false;
		m_bAHORefreshed = false;
	}
	else
	{
		m_bAHORefreshed = true;
		m_bTransformRefreshed = true;
		Matrix4Inverse(&m_AhoInCharSpaceTM, &m_CharInAhoSpaceTM);
		Matrix4Inverse(&m_InitialAnimDeltaInv, &InitialAnimDelta);
	}
}
void TGMAnimMeshAHO::StartPositioningUsingAHO(const TMatrix4& charMtx, const TMatrix4& ahoWorldTargetMtx, unsigned int tweenFrames, bool bUseIdentityWhenNoAHO) // FUNCTION: SHH 0x10bfc980
{
	bool bWasUsingAHO = m_bUseAHO;



	m_bUseIdentityWhenNoAHO = bUseIdentityWhenNoAHO;
	m_bUseAHO = true;

	if (!m_bAHORefreshed)
	{

		RefreshAHOTransformMtx();
	}

	m_bTransformRefreshed = false;







	if (!m_bUseAHO)
		return;
	if (!bWasUsingAHO)
	{
		TMatrix4 CharNoAnimTM = m_InitialAnimDeltaInv * charMtx;

		m_AHOWorldMtxSource = m_AhoInCharSpaceTM * CharNoAnimTM;
	}
	else
	{

		m_AHOWorldMtxSource = m_AHOWorldMtx;
	}


	m_AHOWorldMtx = m_AHOWorldMtxSource;

	SetupTween(ahoWorldTargetMtx, tweenFrames);
	m_TweenWeight = 0.0f;
}
// Takes the target rotation from the AHO's final transform again after the AHO data was refreshed.
void TGMAnimMeshAHO::UpdateCharacterTarget(const TMatrix4& charMtx) // FUNCTION: SHH 0x10bfcb10
{
	m_AHOWorldMtxSource = m_AHOWorldMtx;



	m_AHOWorldMtx = m_AHOWorldMtxSource;



	TMatrix4 targetWorldRot(m_AHOWorldMtxFinal);
	targetWorldRot.rl.x = 0.0f;
	targetWorldRot.rl.y = 0.0f;
	targetWorldRot.rl.z = 0.0f;
	targetWorldRot.Normalize();
	m_OrientationTargetQ = MQuatFromMatrix(targetWorldRot);
	m_bTransformRefreshed = false;
}
void TGMAnimMeshAHO::StopPositioningUsingAHO() // FUNCTION: SHH 0x10bfcbe0
{
	m_bUseAHO = false;
	m_bUseIdentityWhenNoAHO = false;
	m_AHOWorldMtx.Identity();
	m_GiveUpTimer = 0.0f;
	m_AHOTweenTime = 0.0f;
}

// Returns where the AHO is now. Only valid while positioning is on.
void TGMAnimMeshAHO::GetAHOWorldMtx(TMatrix4& dest) // FUNCTION: SHH 0x10bfcc40
{
	ASSERT(m_bUseAHO);
	dest = m_AHOWorldMtx;
}

// Returns where the AHO will be at the end of the running tween, or where it is now without a tween.
void TGMAnimMeshAHO::GetAHOTargetWorldMtx(TMatrix4& dest) // FUNCTION: SHH 0x10bfcca0
{
	if (m_AHOTweenTime > 0.0f)
	{
		dest = m_AHOWorldMtxFinal;
	}
	else
	{
		dest = m_AHOWorldMtx;
	}
}

// Returns the last target transform of the AHO, even when no tween is running.
void TGMAnimMeshAHO::GetAHOTargetMeshMtx(TMatrix4& dest) // FUNCTION: SHH 0x10bfccf0
{
	dest = m_AHOWorldMtxFinal;
}

// Returns the character's transform relative to the AHO, as stored in the animation.
void TGMAnimMeshAHO::GetCharInAHOSpace(TMatrix4& dest) // FUNCTION: SHH 0x10bfcd20
{
	dest = m_CharInAhoSpaceTM;
}

// Works out where the AHO is if the character stands at charMtx at the current animation time.
void TGMAnimMeshAHO::GetAHOWorldFromCharacterMtx(const TMatrix4& charMtx, TMatrix4& dest) // FUNCTION: SHH 0x10bfcd50
{
	float animTime = GetSlotState(0).GetPlayState().m_entries[m_AHOAnimSlot].m_time;
	TMatrix4 curAnimDeltaTM;
	TGMMesh::AnimMatrixDelta(curAnimDeltaTM, 0.0f, animTime, m_AHOAnimHandle, false);
	TMatrix4 curAnimDeltaTMInv;
	Matrix4Inverse(&curAnimDeltaTMInv, &curAnimDeltaTM);
	TMatrix4 charMtxConstrained(charMtx);

	charMtxConstrained.Normalize();
	TMatrix4 CharTM_NoAnim = curAnimDeltaTMInv * charMtxConstrained;



	dest = m_AhoInCharSpaceTM * CharTM_NoAnim;
}

// Returns true while positioning is on and the AHO is still moving to its target.
bool TGMAnimMeshAHO::IsTweenTimeRemaining() const // FUNCTION: SHH 0x10bfce90
{
	return m_bUseAHO && m_AHOTweenTime > 0.0f;
}

// Returns true if positioning is on, the tween is over and the character has finished its turn or given up.
bool TGMAnimMeshAHO::IsAHOTweenAtFinalTM() const // FUNCTION: SHH 0x10bfcee0
{
	return m_bUseAHO && m_AHOTweenTime == 0.0f && m_bSmallTrans && m_bSmallRot;
}

// Returns true while the character is positioned relative to an AHO.
bool TGMAnimMeshAHO::IsAHOActive() const // FUNCTION: SHH 0x10bfcf50
{
	return m_bUseAHO;
}

// Turns positioning on and moves the AHO from its current place to a new one in tweenFrames ticks.
void TGMAnimMeshAHO::SetAHOTargetMtx(const TMatrix4& charMtx, const TMatrix4& newAHOWorldMtx, unsigned int tweenFrames) // FUNCTION: SHH 0x10bfcf70
{
	GetAHOWorldFromCharacterMtx(charMtx, m_AHOWorldMtxSource);
	m_AHOWorldMtx = m_AHOWorldMtxSource;
	m_AHOWorldMtxFinal = newAHOWorldMtx;
	m_AHOTweenTime = 0.0f;

	StartPositioningUsingAHO(charMtx, newAHOWorldMtx, tweenFrames, false);
	if (tweenFrames == 0)
		m_bUpdateOnce = true;
}

// Moves the AHO to a new place in tweenFrames ticks. Positioning must be on already.
void TGMAnimMeshAHO::SetAHOWorldPos(const TMatrix4& newWorldMtx, unsigned int tweenFrames) // FUNCTION: SHH 0x10bfd000
{
	ASSERT(m_bUseAHO);
	SetupTween(newWorldMtx, tweenFrames);
}

// Turns positioning on, with the AHO placed so that the character stands at charMtx.
void TGMAnimMeshAHO::PositionAHOSoThatCharacterIsAt(const TMatrix4& charMtx, unsigned int tweenFrames) // FUNCTION: SHH 0x10bfd060
{
	m_AHOWorldMtxSource = m_AhoInCharSpaceTM * charMtx;
	m_AHOWorldMtx = m_AHOWorldMtxSource;
	m_AHOWorldMtxFinal = m_AHOWorldMtx;
	m_AHOTweenTime = 0.0f;

	StartPositioningUsingAHO(charMtx, m_AHOWorldMtxFinal, tweenFrames, false);

	if (tweenFrames == 0)
		m_bUpdateOnce = true;
}


// Starts to move the AHO to a new world transform in tweenFrames ticks, or puts it there at once if that is 0.
// The character gets twice as long to finish its turn before it gives up.
void TGMAnimMeshAHO::SetupTween(const TMatrix4& newWorldMtx, unsigned int tweenFrames) // FUNCTION: SHH 0x10bfd160
{
	ASSERT(m_bUseAHO);

	if (tweenFrames == 0)
	{
		m_bUpdateOnce = false;
		m_bSmallTrans = true;
		m_bSmallRot = true;

		m_AHOWorldMtx = newWorldMtx;
		m_AHOWorldMtxFinal = newWorldMtx;

		m_AHOTweenTime = 0.0f;

		m_TweenWeight = 1.0f;
	}
	else
	{
		m_bSmallTrans = false;
		m_bSmallRot = false;
		m_AHOTweenTime = tweenFrames * TTickTime::m_tickTime;
		m_AHOWorldMtxFinal = newWorldMtx;
	}
	TMatrix4 targetWorldRot(m_AHOWorldMtxFinal);
	targetWorldRot.rl.x = 0.0f;
	targetWorldRot.rl.y = 0.0f;
	targetWorldRot.rl.z = 0.0f;
	targetWorldRot.Normalize();
	m_OrientationTargetQ = MQuatFromMatrix(targetWorldRot);
	m_GiveUpTimer = tweenFrames * 2.0f * TTickTime::m_tickTime;
}
// Moves the AHO one step closer to its target, and puts it there when the tween time runs out.
void TGMAnimMeshAHO::UpdateAHOTween(const TMatrix4& charMtx, float elapsed) // FUNCTION: SHH 0x10bfd320
{
	if (m_GiveUpTimer > 0.0f)
		m_GiveUpTimer -= elapsed;
	if (m_GiveUpTimer < 0.0f)
		m_GiveUpTimer = 0.0f;

	if (IsAHOTweenAtFinalTM() && !m_bUpdateOnce)
	{
		m_TweenWeight = 1.0f;
		return;
	}

	if (elapsed >= m_AHOTweenTime || m_bUpdateOnce)
	{



		m_AHOWorldMtx = m_AHOWorldMtxFinal;
		m_AHOTweenTime = 0.0f;

		m_bUpdateOnce = false;
	}
	else
	{
		m_TweenWeight = m_lastGoodElapsed / m_AHOTweenTime;

		m_TweenWeight = MathMin(MathMax(m_TweenWeight, 0.0f), 1.0f);






		TVector newTrans = m_AHOWorldMtxFinal.rl - m_AHOWorldMtx.rl;
		newTrans = m_AHOWorldMtx.rl + newTrans * m_TweenWeight;
		TMatrix4 curAHORot(m_AHOWorldMtx);
		curAHORot.rl.x = 0.0f;
		curAHORot.rl.y = 0.0f;
		curAHORot.rl.z = 0.0f;
		TQuat curAHORotQ = MQuatFromMatrix(curAHORot);
		TQuat ahoTweenRotTargetQ = MQuatSlerp(curAHORotQ, m_OrientationTargetQ, m_TweenWeight, true);

		m_AHOWorldMtx = MMatrixFromQuat(ahoTweenRotTargetQ);
		m_AHOWorldMtx.rl = newTrans;
		m_AHOTweenTime -= elapsed;

		if (elapsed > 0.0f)
			m_lastGoodElapsed = elapsed;
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10bfdde0 ??_ETGMAnimMeshAHO@@UAEPAXI@Z
// FUNCTION: SHH 0x10bfdce0 ?GetTypeInfo@TGMAnimMeshAHO@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10bfdd10 ?IsTypeOf@TGMAnimMeshAHO@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10bfdd90 ?GetParentTypeInfo@TGMAnimMeshAHO@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10bfddc0 ?GetTypeName@TGMAnimMeshAHO@@UAEPBDXZ
