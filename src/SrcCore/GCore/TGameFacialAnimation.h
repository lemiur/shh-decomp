#ifndef TGAMEFACIALANIMATION_H
#define TGAMEFACIALANIMATION_H
#include "XMLHeader.h"
#include "TDebugGrapher.h"
#include "../../Slayer/Engine/EAnimation/TPoseSelector.h"
#include "StdEmotion.h"
#include "../../Slayer/Standard/StdMathInterpolator.h"

struct TFacialGroup
{
	unsigned short m_frame;
	float m_duration;
	TFacialGroup() : m_frame(0), m_duration(0.0f) {}
	void Set(unsigned short, float);
};

struct TGMAnimMesh;
struct TPhonemeData;
struct GSound;
template <class T> struct TArray;
struct TString;
struct TFacialAnimation;
enum ePhonemeVisibility
{
	PHNVIS_VISIBLE = 0,
	PHNVIS_BARELY = 1,
	PHNVIS_INVISIBLE = 2,
	PHNVIS_NUM = 3
};

enum ePhonemeType
{
	PHNTYPE_PLOSIVE = 0,
	PHNTYPE_FRICATIVE = 1,
	PHNTYPE_NASAL = 2,
	PHNTYPE_GLIDE = 3,
	PHNTYPE_VOWEL = 4,
	PHNTYPE_DIPTHONG = 5,
	PHNTYPE_NUM = 6
};

struct TPhonemeInfo
{
	unsigned char m_iFrame;
	ePhonemeVisibility m_eVisibility;
	ePhonemeType m_eType;
	unsigned char m_iColumn;
	bool m_bConsonant;
	bool m_bInitialized;
	unsigned char m_iSecondFrame;
	void Init();
};
struct TEmotionSystem;
struct TGameFacialAnimation
{
	TGameFacialAnimation();
	~TGameFacialAnimation();
	bool Init(TGMAnimMesh* owner, const char* EyeBalls, const char* EyeBrows, const char* Eyes, const char* Mouth, const char* Head);
	void InitHeadTracking(void* hndSkelInstance, int nSightJoint, int nHeadJoint, int nLeftShoulderJoint, int nRightShoulderJoint);
	void SetInitialized();
	void PlayPhonemeData(TPhonemeData* pPhonemeData, GSound* pSound);
	void StopPhonemeData();
	void Set(unsigned int group, unsigned int frame, float interpTime, float duration, bool bIsViseme);
	void SetViseme(unsigned int visemeIndex, float tweenTime);
	int GetPhonemeProgress();
	void Tick(float elapsed);
	void TickPhonemePlayback(float elapsed);
	void SwitchToHandAnimation(float tweenTime);
	void RestoreFromHandAnimation(float tweenTime);
	bool GetDebugStrings(TArray<TString>& strings);
	void GetExpressionList(TArray<char const *>& names);
	void SetExpressionIndex(unsigned int index, float duration, float interpTime);
	void SetExpression(const char* name, float duration, float interpTime);
	void SetHeadTrackDuringGestures(bool);
	bool ShouldHeadTrackDuringGestures() const { return m_headTrackDuringGestures; }
	void TickEmotion(float elapsed);
	void UpdateAnimation();
	void PlaySequence(TString, unsigned char);
	bool TickPhoneme();
	bool TickWord();
	void UpdateHeadTrackLookAtLocation(TVector& vLookAtPosition);
	void EnableHeadTracking();
	void DisableHeadTracking();
	void NoMoreTargets() { m_bHasTarget = false; }
	bool IsHeadTrackEnabled() { return m_bHeadTrackingEnabled; }
	bool& GetHeadTrackEnabled() { return m_bHeadTrackingEnabled; }
	void HeadTrackOn();
	void HeadTrackOff();
	void HeadTrackingTempDisable(float seconds);
	bool& GetHeadTrackOn() { return m_bHeadTrackingOn; }
	void SetFaceForwareIfBeyondMaxAngle(bool);
	void SetHeadTrackBlocked(bool bBlocked);
	bool IsHeadTrackBlocked() { return m_bHeadTrackBlocked; }
	bool HasATarget() { return m_bHasTarget; }
	void UpdateHeadBob(float elapsed);
	void SetWobbleHead(bool);
	void TickHead(float elapsed);
	TGMAnimMesh* m_owner;
	TFacialAnimation* m_pFacialAnimation;
	TEmotionSystem_FacialMood m_CurrentMood;
	TEmotionSystem_FacialMood m_NextMood;
	float m_rampOutInTime;
	float m_rampOutInRecip;
	float m_rampElapsed;
	bool m_bCurMoodRampingOut;
	bool m_durationActive;
	float m_durationRemaining;
	bool m_bHandOnlyMode;
	bool m_bIsTalking;
	bool m_headTrackDuringGestures;
	float m_savePrevInterp_Brows;
	float m_savePrevInterp_Head;
	float m_savePrevInterp_Glance;
	float m_savePrevInterp_Eyelids;
	float m_savePrevInterp_Mouth;
	float m_expressionTimer;
	unsigned int m_expressionIndex;
	TFacialGroup m_groups[5];
	int m_groupIDs[5];
	int m_groupOldIDs[5];
	bool m_bIsAnimationImportant[5];
	int m_iEyeDartID;
	TPhonemeData* m_pPhonemeData;
	GSound* m_pSound;
	bool m_initialized;
	int m_iCurrentPhoneme;
	int m_iLastPhoneme;
	int m_iCurrentWord;
	float m_fCurrentTime;
	bool m_bInDipthong;
	float m_fDipthongStart;
	static void PreCache();
	static bool InitData();
	static bool InitPhonemeData();
	static bool InitEmotionSystem();
	static TPhonemeInfo m_phonemeInfo[256];
	bool m_bEmotionsInitialized;
	static TEmotionSystem m_EmotionSystem;
	bool m_bInCinematic;
	bool m_bIsChannelSet[5];
	float m_fTalkTimer;
	bool m_bWobbleHead;
	float m_WobblePitch;
	float m_IntendedWobblePitch;
	float m_fWobblePitch;
	float m_fWobbleYaw;
	bool m_bHeadTrackingEnabled;
	bool m_bHeadTrackingOn;
	bool m_bHeadTrackBlocked;
	bool m_bHasTarget;
	TPoseSelector m_HeadPoseSelector;
	TPoseSelector::TPoseResults m_HeadPoseResults;
	float m_fMaxPitchUp;
	float m_fMaxPitchDn;
	float m_fMaxYawLeft;
	float m_fMaxYawRight;
	bool m_bHeadReturnsToCenterWhenBeyondAngle;
	TVector m_headtrackdir;
	float m_fHeadTrackTween;
	float m_fTargetOutOfViewTween;
	TInterpolateVector m_vLookAtLocation;
	float m_fHeadTrackPitch;
	float m_fHeadTrackYaw;
	float m_headTrackingTempDisableCountdown;
	float m_fPrevPitch;
	float m_fPrevYaw;
	void* m_hndSkelInstance;
	int m_iHeadIndex;
	int m_iSightIndex;
	static bool m_bHeadTrackDebug;
	static bool m_bFacialDebug;
	TDebugGraph_Locator_Absolute m_dbgLoc_Mouth;
	TDebugGraph_Locator_Relative m_dbgLoc_Eyelid;
	TDebugGraph_Locator_Relative m_dbgLoc_Brows;
	TDebugGraph_Locator_Relative m_dbgLoc_Glance;
	TDebugGraph_Locator_Relative m_dbgLoc_Head;
	TDebugGraph_Bar m_dbgGraph_Mouth;
	TDebugGraph_Bar m_dbgGraph_Eyelid;
	TDebugGraph_Bar m_dbgGraph_Brows;
	TDebugGraph_Bar m_dbgGraph_Glance;
	TDebugGraph_Bar m_dbgGraph_Head;
};

#endif
