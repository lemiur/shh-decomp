#include "GMAnimMeshAHO.h"
#include "StdAssert.h"
#include "StdMathMatrix.h"










































TGMAnimMeshAHO::TGMAnimMeshAHO() // STUB: SHH 0x10bfbfd0 // Needs the animated helper transform, tween state or accumulated delta.
{
}

TGMAnimMeshAHO::~TGMAnimMeshAHO() // FUNCTION: SHH 0x10bfc140
{
}



void TGMAnimMeshAHO::ComputeAccumulatedMatrixDelta(TQuat& dstRot, TVector& dstTrans, const TMatrix4& charMtx, float dt, float animTranslationOnlyScalingFactor) // STUB: SHH 0x10bfc160 // Needs the animated helper transform, tween state or accumulated delta.
{

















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


void TGMAnimMeshAHO::UpdateCharacterTarget(const TMatrix4& charMtx) // STUB: SHH 0x10bfcb10 // Needs the animated helper transform, tween state or accumulated delta.
{












}



void TGMAnimMeshAHO::StopPositioningUsingAHO() // STUB: SHH 0x10bfcbe0 // Needs the animated helper transform, tween state or accumulated delta.
{





}


void TGMAnimMeshAHO::GetAHOWorldMtx(TMatrix4& dest) // FUNCTION: SHH 0x10bfcc40
{
	ASSERT(m_bUseAHO);
	dest = m_AHOWorldMtx;
}


void TGMAnimMeshAHO::GetAHOTargetWorldMtx(TMatrix4& dest) // STUB: SHH 0x10bfcca0 // Needs the animated helper transform, tween state or accumulated delta.
{








}


void TGMAnimMeshAHO::GetAHOTargetMeshMtx(TMatrix4& dest) // FUNCTION: SHH 0x10bfccf0
{
	dest = m_AHOWorldMtxFinal;
}


void TGMAnimMeshAHO::GetCharInAHOSpace(TMatrix4& dest) // FUNCTION: SHH 0x10bfcd20
{
	dest = m_CharInAhoSpaceTM;
}


void TGMAnimMeshAHO::GetAHOWorldFromCharacterMtx(const TMatrix4& charMtx, TMatrix4& dest) // STUB: SHH 0x10bfcd50 // Needs the animated helper transform, tween state or accumulated delta.
{













}


bool TGMAnimMeshAHO::IsTweenTimeRemaining() const // STUB: SHH 0x10bfce90 // Needs the tween-time and completion comparison.
{
	// Needs the tween-time and completion comparison.
	return false;

}


bool TGMAnimMeshAHO::IsAHOTweenAtFinalTM() const // STUB: SHH 0x10bfcee0 // Needs the final tween transform and state comparison.
{
	// Needs the final tween transform and state comparison.
	return false;

}


bool TGMAnimMeshAHO::IsAHOActive() const // FUNCTION: SHH 0x10bfcf50
{
	return m_bUseAHO;
}


void TGMAnimMeshAHO::SetAHOTargetMtx(const TMatrix4& charMtx, const TMatrix4& newAHOWorldMtx, unsigned int tweenFrames) // STUB: SHH 0x10bfcf70 // Needs the animated helper transform, tween state or accumulated delta.
{








}


void TGMAnimMeshAHO::SetAHOWorldPos(const TMatrix4& newWorldMtx, unsigned int tweenFrames) // STUB: SHH 0x10bfd000 // Needs the animated helper transform, tween state or accumulated delta.
{


}


void TGMAnimMeshAHO::PositionAHOSoThatCharacterIsAt(const TMatrix4& charMtx, unsigned int tweenFrames) // STUB: SHH 0x10bfd060 // Needs the animated helper transform, tween state or accumulated delta.
{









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
