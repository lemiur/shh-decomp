#ifndef GAMECHARSTATE_H
#define GAMECHARSTATE_H
#include "XMLHeader.h"
#include "TargetHoming.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdMap.h"
#include "StdTimer.h"
#include "StdMathVector.h"
#include "StdMathMatrix.h"
#include "StdAnimationTypes.h"
#include "../../GScriptCore/Scripting.h"

namespace scripting { struct TSequence; }
namespace scripting { struct TScriptCharacter; }
struct TGMAnimMesh;
struct TCharScriptData;
struct TFileName;
struct TTimerManagerContext;
struct IObject;

struct TAITrans
{
	scripting::TSequence* pSequence;
	bool pass;
	short tween;
	short skip;
	THoming homing;
	unsigned int states;
	float tweenAnimSpeed;
	bool bValidRange;
	float minRange;
	float maxRange;
	float minVertRange;
	float maxVertRange;
	float selectionBias;
	short power;
	short openLevel;

	TAITrans();
	TAITrans(scripting::TSequence* pSequence, bool pass, int tween, int skip, float bias, float tweenanimspeed)
	{
		power = 0;
		bValidRange = false;
		states = 0;
		this->pSequence = pSequence;
		this->pass = pass;
		this->tween = static_cast<short>(tween);
		this->skip = static_cast<short>(skip);
		minRange = 0.0f;
		maxRange = 1.0e38f;
		minVertRange = -1.0e38f;
		maxVertRange = 1.0e38f;
		selectionBias = bias;
		tweenAnimSpeed = tweenanimspeed;
	}
};

struct TAICounterRule
{
	TString m_key;
	scripting::TSequence* m_pCounterSequence;
	float m_chanceUse;
};

bool& ScriptFunc_GetStreamMode();

struct TCharState
{
	TCharState(scripting::TScriptCharacter* charScript, TGMAnimMesh* pMesh, TCharScriptData* pScriptData, const TFileName& filename);
	~TCharState();
	void BeginProfiler(const char* name);
	void EndProfiler(const char* name);
	static void SetTimerManager(TTimerManagerContext* pManager);
	void GetAnimTime(float& time) const;
	void GetSequenceTime(float& time) const;
	void GetSequenceLength(float& time) const;
	bool IsInSequence(const TString&) const;
	bool IsInSequence(const TIDString name) const { return pCurrentSequence->GetIdsName() == name; } // FUNCTION: SHH 0x1053ab30
	void ExecuteScript(const TIDString& ScriptName, void* pData);
	const TBitField<96>& CurCategoryWithOverrides() const { return m_curSeqCategoryWithOverrides; }
	bool IsCurCategory(const TBitField<96>& seq) const { return m_curSeqCategoryWithOverrides.IsSet(seq); }
	bool IsCurCategory(unsigned int seq) const { return m_curSeqCategoryWithOverrides.IsSet(seq); }
	bool IsCurCategory(unsigned int seq, unsigned int seq2) const { return m_curSeqCategoryWithOverrides.IsSet(seq) || m_curSeqCategoryWithOverrides.IsSet(seq2); }
	bool IsCurCategory(unsigned int seq, unsigned int seq2, unsigned int seq3) const { return m_curSeqCategoryWithOverrides.IsSet(seq) || m_curSeqCategoryWithOverrides.IsSet(seq2) || m_curSeqCategoryWithOverrides.IsSet(seq3); } // FUNCTION: SHH 0x101334a0
	bool IsCurCategory(unsigned int seq, unsigned int seq2, unsigned int seq3, unsigned int seq4) const { return m_curSeqCategoryWithOverrides.IsSet(seq) || m_curSeqCategoryWithOverrides.IsSet(seq2) || m_curSeqCategoryWithOverrides.IsSet(seq3) || m_curSeqCategoryWithOverrides.IsSet(seq4); }
	bool IsCurCategory(unsigned int seq, unsigned int seq2, unsigned int seq3, unsigned int seq4, unsigned int seq5) const { return m_curSeqCategoryWithOverrides.IsSet(seq) || m_curSeqCategoryWithOverrides.IsSet(seq2) || m_curSeqCategoryWithOverrides.IsSet(seq3) || m_curSeqCategoryWithOverrides.IsSet(seq4) || m_curSeqCategoryWithOverrides.IsSet(seq5); } // FUNCTION: SHH 0x10511d80
	bool IsCurLooping() const;
	TBitField<96> CategoryWithOverrides(const scripting::TSequence* pSeqToExamine) const;
	bool IsCategory(const scripting::TSequence* pSeqToExamine, const TBitField<96>& inCats) const;
	bool IsCategory(const scripting::TSequence* pSeqToExamine, unsigned int cat) const;
	bool IsCategory(const scripting::TSequence* pSeqToExamine, unsigned int seq, unsigned int seq2) const { return IsCategory(pSeqToExamine, seq) || IsCategory(pSeqToExamine, seq2); } // gamecharstate.h:157
	bool IsCategory(const scripting::TSequence* pSeqToExamine, unsigned int seq, unsigned int seq2, unsigned int seq3) const { return IsCategory(pSeqToExamine, seq) || IsCategory(pSeqToExamine, seq2) || IsCategory(pSeqToExamine, seq3); }
	bool IsCategory(const scripting::TSequence*, unsigned int, unsigned int, unsigned int, unsigned int) const;
	bool IsCategory(const scripting::TSequence*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
	void RemoveAllCatOverridesFromCur();
	void AddCatOverrideToCur(TBitField<96>);
	void AddCatOverrideToCur(unsigned int cat) { AddCatOverrideToSeq(pCurrentSequence, cat); } // gamecharstate.h:165
	void RemoveCatOverrideFromCur(TBitField<96>);
	void RemoveCatOverrideFromCur(unsigned int cat) { RemoveCatOverrideFromSeq(pCurrentSequence, cat); } // gamecharstate.h:166
	bool IsLooping(scripting::TSequence* seq) const { return IsCategory(seq, _sqcat_looped); }
	void AddCatOverrideToSeq(scripting::TSequence* seq, TBitField<96>);
	void AddCatOverrideToSeq(scripting::TSequence* seq, unsigned int cat);
	void RemoveCatOverrideFromSeq(scripting::TSequence* seq, TBitField<96>);
	void RemoveCatOverrideFromSeq(scripting::TSequence* seq, unsigned int cat);
	void RemoveAllCatOverridesFrom(scripting::TSequence* seq);
	scripting::TSequence* NextSequence() { if (pTransitioningTo) return pTransitioningTo; return pCurrentSequence; }
	scripting::TSequence* GetCurrentSequence() { return pCurrentSequence; }
	scripting::TSequence* GetOldSequence();
	void SetCurrentSequence(scripting::TSequence* pSeq) { pOldSequence = pCurrentSequence; RemoveAllCatOverridesFrom(pCurrentSequence); pCurrentSequence = pSeq; m_curSeqCategoryWithOverrides = CategoryWithOverrides(pCurrentSequence); } // FUNCTION: SHH 0x1119da20
	int Anim_GetFirstFrame(int slot) const;
	int Anim_GetLastFrame(int slot) const;
	void Update();
	void ClearBufferedTrans();
	int CacheSound(const TString& name);
	unsigned int PlaySound(int handle, float volume, const TVector* pSoundLocation, int loopCount, float range, int rampUpTicks, float pitch, float eventSoundRadius, unsigned int slot);
	unsigned int PlaySoundOnce(int, float, const TVector*, int, float, unsigned int);
	unsigned int PlaySoundUnattenuated(int handle, float volume, const TVector* pSoundLocation, int loopCount, float eventSoundRadius, unsigned int slot);
	void AddAITrans(const TAITrans& trans) { m_dBufferedAI.Add(trans); }
	void AddAIBuddyTrans(const TAITrans& trans) { m_dBufferedBuddyAI.Add(trans); }
	const TArray<TAITrans>& GetTransList() { return m_bBuddyMode ? m_dBufferedBuddyAI : m_dBufferedAI; }
	void ClearCurrentTransList();
	void AcceptTrans(int index);
	void ExecuteTrans(TAITrans& trans);
	void EnableBuddyTransFlag(bool enable) { m_bBuddyMode = enable; }
	bool GetBuddyTransFlag();
	void SearchTransOptions();
	unsigned int GetCurrentStateId() const;
	void SeqCollision_MarkForDisable(IObject* pObject) { m_dNoHitList.Add(pObject); }
	void SeqCollision_ClearDisable() { m_dNoHitList.Clear(); }
	bool SeqCollision_CanHit(IObject* pObject) { return !m_dNoHitList.Contains(pObject); }
	void PushRunMode(unsigned int runMode);
	void PopRunMode();
	void SetPreviewModeAnim(short anim);
	short GetPreviewModeAnim();
	TMatrix4& GetPreviewMatrix();
	bool GetForcedVelocityDir(TVector& output, const TVector& attackZAxis, const TVector& incomingVelocity);
	void SetForcedVelocityDir(float x, float y, float z);
	int NumHomingBones() const { return m_homingBones.Length(); }
	TArray<short>& GetHomingBones() { return m_homingBones; }
	void AddHomingBone(short boneIdx) { m_homingBones.Add(boneIdx); }
	TArray<TString> dClassification; /* +0x000 */
	int m_iForceTweenTime; /* +0x020 */
	int m_iForceSkipTime; /* +0x024 */
	float m_iForceTweenAnimSpeed; /* +0x028 */
	TString m_label; /* +0x02C */
	scripting::TScriptCharacter* m_script; /* +0x030 */
	scripting::TScriptCharacter* pLocals; /* +0x034 */
	scripting::TScriptCharacter* pInterpreter; /* +0x038 */
	TGMAnimMesh* m_pMesh; /* +0x03C */
	TArray<TProfiler *> dProfileScript; /* +0x040 */
	TProfiler profileSequence; /* +0x060 */
	TProfiler profileAnim; /* +0x0C0 */
	TProfiler profileInterp; /* +0x120 */
	short m_idxCinematic; /* +0x180 */
	unsigned int m_runMode; /* +0x184 */
	TCharScriptData* m_pScriptData; /* +0x188 */
	TArray<int> dSoundsPlayed; /* +0x18C */
protected: friend struct TConsoleDebugDisplayDebugInfo;
	void AddOrRemoveOverride(bool bAdd, bool bNewValue, scripting::TSequence* pSeq, TBitField<96>);
	void SetRunMode(unsigned int runMode);
	void UpdatePreviewAnimState();
	scripting::TSequence* pCurrentSequence; /* +0x1AC */
	scripting::TSequence* pTransitioningTo; /* +0x1B0 */
	scripting::TSequence* pOldSequence; /* +0x1B4 */
	TBitField<96> m_curSeqCategoryWithOverrides; /* +0x1B8 */
	struct TCatOverrideEntry
	{
		TBitField<96> m_zeroOr1; /* +0x000 */
		TBitField<96> m_inEffect; /* +0x00C */
	}; // sizeof 0x18
	TMap<TIDString,TCharState::TCatOverrideEntry> m_categoryOverrides; /* +0x1C4 */
	TArray<IObject *> m_dNoHitList; /* +0x204 */
	TArray<TAITrans> m_dBufferedAI; /* +0x224 */
	TArray<TAITrans> m_dBufferedBuddyAI; /* +0x244 */
	bool m_transitionedThisTick; /* +0x264 */
	bool m_isForcedVelocity; /* +0x265 */
	bool m_bBuddyMode; /* +0x266 */
	bool m_bClearBuddyTransListHACK; /* +0x267 */
	TVector m_forcedVelocity; /* +0x270 */
	unsigned int m_oldRunMode; /* +0x280 */
	TCApplyBoneAnim m_previewModeAnim; /* +0x284 */
	short m_previewModeTime; /* +0x2A0 */
	TMatrix4 m_InitialMatrix; /* +0x2B0 */
	short m_cinematicModeTime; /* +0x2F0 */
	TArray<short> m_homingBones; /* +0x2F4 */
	int m_iSeqTick; /* +0x314 */
}; // sizeof 0x320

#endif
