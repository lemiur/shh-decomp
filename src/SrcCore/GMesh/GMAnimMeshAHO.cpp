#include "GMAnimMeshAHO.h"
#include "StdAssert.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"









































TGMAnimMeshAHO::TGMAnimMeshAHO() // STUB: SHH 0x10bfbfd0 // Needs the animated helper transform, tween state or accumulated delta.
{
}

TGMAnimMeshAHO::~TGMAnimMeshAHO() // FUNCTION: SHH 0x10bfc140
{
}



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




void TGMAnimMeshAHO::CalcDelta(TVector& dstTrans, TQuat& dstRot, const TMatrix4& charMtx, const float dt, float animTranslationOnlyScalingFactor) // STUB: SHH 0x10bfc210 // Needs the animated helper transform, tween state or accumulated delta.
{


































































































}


void TGMAnimMeshAHO::RefreshAHOTransformMtx() // STUB: SHH 0x10bfc720 // Needs the animated helper transform, tween state or accumulated delta.
{































































}





void TGMAnimMeshAHO::StartPositioningUsingAHO(const TMatrix4& charMtx, const TMatrix4& ahoWorldTargetMtx, unsigned int tweenFrames, bool bUseIdentityWhenNoAHO) // STUB: SHH 0x10bfc980 // Needs the animated helper transform, tween state or accumulated delta.
{







































}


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


void TGMAnimMeshAHO::GetAHOWorldMtx(TMatrix4& dest) // FUNCTION: SHH 0x10bfcc40
{
	ASSERT(m_bUseAHO);
	dest = m_AHOWorldMtx;
}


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


void TGMAnimMeshAHO::GetAHOTargetMeshMtx(TMatrix4& dest) // FUNCTION: SHH 0x10bfccf0
{
	dest = m_AHOWorldMtxFinal;
}


void TGMAnimMeshAHO::GetCharInAHOSpace(TMatrix4& dest) // FUNCTION: SHH 0x10bfcd20
{
	dest = m_CharInAhoSpaceTM;
}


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


bool TGMAnimMeshAHO::IsTweenTimeRemaining() const // FUNCTION: SHH 0x10bfce90
{
	return m_bUseAHO && m_AHOTweenTime > 0.0f;
}


bool TGMAnimMeshAHO::IsAHOTweenAtFinalTM() const // FUNCTION: SHH 0x10bfcee0
{
	return m_bUseAHO && m_AHOTweenTime == 0.0f && m_bSmallTrans && m_bSmallRot;
}


bool TGMAnimMeshAHO::IsAHOActive() const // FUNCTION: SHH 0x10bfcf50
{
	return m_bUseAHO;
}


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


void TGMAnimMeshAHO::SetAHOWorldPos(const TMatrix4& newWorldMtx, unsigned int tweenFrames) // FUNCTION: SHH 0x10bfd000
{
	ASSERT(m_bUseAHO);
	SetupTween(newWorldMtx, tweenFrames);
}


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




void TGMAnimMeshAHO::SetupTween(const TMatrix4& newWorldMtx, unsigned int tweenFrames) // STUB: SHH 0x10bfd160 // Needs the animated helper transform, tween state or accumulated delta.
{




























}


void TGMAnimMeshAHO::UpdateAHOTween(const TMatrix4& charMtx, float elapsed) // STUB: SHH 0x10bfd320 // Needs the animated helper transform, tween state or accumulated delta.
{
















































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10bfdde0 ??_ETGMAnimMeshAHO@@UAEPAXI@Z
// FUNCTION: SHH 0x10bfdce0 ?GetTypeInfo@TGMAnimMeshAHO@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10bfdd10 ?IsTypeOf@TGMAnimMeshAHO@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10bfdd90 ?GetParentTypeInfo@TGMAnimMeshAHO@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10bfddc0 ?GetTypeName@TGMAnimMeshAHO@@UAEPBDXZ
