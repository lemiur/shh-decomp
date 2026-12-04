#ifndef SCENEFACIALANIMATION_H
#define SCENEFACIALANIMATION_H

#include "../../Standard/StdDynArray.h"
#include "../../Standard/StdMathQuat.h"

struct TMeshModel;
struct TFacialAnimationGroup
{
private:
	float m_currentAEtoFAEInterp;
	float m_oldAEtoFAEInterp;
	float m_desiredAEtoFAEInterp;
	float m_AEtoFAEInterp;
	float m_AEtoFAEInterpTime;
	unsigned int m_oldFrame;
	unsigned int m_frame;
	float m_oldInterp;
	float m_interp;
	float m_fOldMaxWeight;
	float m_fMaxWeight;
	bool m_bDecreaseOldInterp;
	float m_fDiff;
	float m_fPreInterp;
	float m_interpTime;
	short m_animationIndex;
	unsigned int m_numFrames;
	bool m_isDirty;
	bool m_bVisemePlaying;
	const TArray<short>* m_pdBoneIndices;
	struct TRotTransStore
	{
		TQuat m_rot;
		TVector m_trans;
		TRotTransStore();
	};
public:
	TArray<TFacialAnimationGroup::TRotTransStore> m_boneRotTrans;
	TFacialAnimationGroup();
	int Init(const TArray<short>*, const TMeshModel*, const char*);
	void Set(unsigned int, float, float, bool);
	void SetAEtoAEFInterp(float, float);
	void Tick(float);
	float GetAEtoFAEInterp() { return m_currentAEtoFAEInterp; }
	bool IsDirty() const;
	void SetIsDirty(bool);
	short GetAnimationIndex() const;
	void SetAnimationIndex(short);
	unsigned int GetOldFrame() { return m_oldFrame; }
	unsigned int GetFrame() { return m_frame; }
	float GetOldInterp() { return m_oldInterp; }
	float GetInterp() { return m_interp; }
	float GetOldMaxWeight() { return m_fOldMaxWeight; }
	void SetVisemePlaying(bool playing) { m_bVisemePlaying = playing; }
};


struct TFacialAnimationBoneList;

struct TFacialAnimation
{
private:
	bool m_DoesCurrentAnimationHaveFA;
	bool m_bAnimIsDirty;
public:
	const TFacialAnimationBoneList* m_pFacialAnimationBoneList;
	TFacialAnimationGroup m_group[5];

	TFacialAnimation();
	TFacialAnimationGroup& GetGroup(unsigned int group);
	virtual bool DoesCurrentAnimationHaveFA() const { return m_DoesCurrentAnimationHaveFA; } // FUNCTION: SHH 0x10fd2e90
	virtual void Set(unsigned int group, unsigned int frame, float interpTime, float duration, bool bIsViseme);
	virtual void GetFrameDetails(unsigned int group, unsigned int* oldFrame, unsigned int* frame, float* oldInterp, float* interp);
	virtual void SetAEToFAEInterp(unsigned int group, float interp, float time);
	virtual void SetAEToFAEInterp(float interp, float time);
	virtual float GetAEToFAEInterp(unsigned int group);
	virtual void Tick(float elapsed);
	virtual float GetOldMaxWeight(unsigned int group);
	void SetVisemePlaying(unsigned int group, bool playing);
};

#endif
