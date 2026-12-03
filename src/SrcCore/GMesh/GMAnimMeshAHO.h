#ifndef GMANIMMESHAHO_H
#define GMANIMMESHAHO_H

#include "GMAnimMesh.h"

struct TGMAnimMeshAHO : public TGMAnimMesh
{
	RTTI_DECLARE_NO_ID(TGMAnimMeshAHO, TGMAnimMesh)
	TGMAnimMeshAHO();
	virtual ~TGMAnimMeshAHO();
	virtual void ComputeAccumulatedMatrixDelta(TQuat& dstRot, TVector& dstTrans, const TMatrix4& charMtx, float dt, float animTranslationOnlyScalingFactor);
	void UpdateAHOTween(const TMatrix4& charMtx, float elapsed);
	void StartPositioningUsingAHO(const TMatrix4& charMtx, const TMatrix4& ahoWorldTargetMtx, unsigned int tweenFrames, bool bUseIdentityWhenNoAHO);
	void StopPositioningUsingAHO();
	void SetAHOWorldPos(const TMatrix4& newWorldMtx, unsigned int tweenFrames);
	void SetAHOTargetMtx(const TMatrix4& charMtx, const TMatrix4& newAHOWorldMtx, unsigned int tweenFrames);
	void PositionAHOSoThatCharacterIsAt(const TMatrix4& charMtx, unsigned int tweenFrames);
	void GetAHOWorldMtx(TMatrix4& dest);
	void GetAHOWorldFromCharacterMtx(const TMatrix4& charMtx, TMatrix4& dest);
	void GetAHOTargetWorldMtx(TMatrix4& dest);
	void GetAHOTargetMeshMtx(TMatrix4& dest);
	void GetCharInAHOSpace(TMatrix4& dest);
	bool IsTweenTimeRemaining() const;
	bool IsAHOTweenAtFinalTM() const;
	bool IsAHOActive() const;
	void RefreshAHOTransformMtx();

private:
	void RefreshAHOtoCharacterMtx(const TMatrix4&, const TMatrix4&);
	void CalcDelta(TVector& dstTrans, TQuat& dstRot, const TMatrix4& charMtx, const float dt, float animTranslationOnlyScalingFactor);
	void SetupTween(const TMatrix4& newWorldMtx, unsigned int tweenFrames);
	void UpdateCharacterTarget(const TMatrix4& charMtx);

	TResource<HavokAnimationAPI::THavokAnimData> m_AHOAnimHandle;
	int m_AHOAnimSlot;
	float m_TweenWeight;
	float m_AHOTweenTime;
	float m_GiveUpTimer;
	float m_lastGoodElapsed;
	TMatrix4 m_InitialAnimDeltaInv;
	TMatrix4 m_AhoInCharSpaceTM;
	TMatrix4 m_CharInAhoSpaceTM;
	TMatrix4 m_AHOWorldMtx;
	TMatrix4 m_AHOWorldMtxSource;
	TMatrix4 m_AHOWorldMtxFinal;
	TQuat m_OrientationTargetQ;
	bool m_bUseAHO;
	bool m_bUseIdentityWhenNoAHO;
	bool m_bUpdateOnce;
	bool m_bAHORefreshed;
	bool m_bTransformRefreshed;
	bool m_bSmallTrans;
	bool m_bSmallRot;
};

#endif
