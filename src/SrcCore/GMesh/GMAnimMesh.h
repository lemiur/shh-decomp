#ifndef GMANIMMESH_H
#define GMANIMMESH_H

#include "GMMesh.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "../GCore/TGameFacialAnimation.h"
#include "../GCore/THavokRagdollManager.h"

namespace TAnimationAPI { struct TSkeletonState; }
struct TGMAnimMesh;
#define MAX_SLOT_ANIM 32
struct TAnimPlayState {
	TAnimPlayState() { Reset(); }
	TAnimPlayState& operator=(const TAnimPlayState& in); // gmanimmesh.cpp:42
	void Reset(); // gmanimmesh.cpp:53
	int m_numAnimations; /* +0x000 */
	TAnimPlayStateEntry m_entries[32]; /* +0x004 */
	bool m_looping; /* +0x384 */
}; // sizeof 0x388

struct TAnimFadeOutEntry {
	float m_fadeRate; /* +0x000 */
	float m_fadeWeight; /* +0x004 */
	float m_speedMod; /* +0x008 */
	bool m_looping; /* +0x00C */
	bool m_firstFrame; /* +0x00D */
	bool IsActive(); // gmanimmesh.h:104
	void SetFirstFrame(bool firstFrame); // gmanimmesh.h:106
	bool IsFirstFrame();
}; // sizeof 0x10

inline bool TAnimFadeOutEntry::IsActive()
{
	return m_fadeWeight > 0.0f;
}

struct TAnimFadeOutBuffer {
	TAnimFadeOutBuffer() { Reset(); }
	void Reset(); // gmanimmesh.cpp:71
	int FindLeastInfluentialIndex(); // gmanimmesh.cpp:87
	int FindMostInfluentialIndex(); // gmanimmesh.cpp:114
	TAnimPlayStateEntry m_entries[32]; /* +0x000 */
	TAnimFadeOutEntry m_fadeEntries[32]; /* +0x380 */
}; // sizeof 0x580

struct TAnimSlot {
	TAnimSlot() {
		m_active = false;
		m_boneGroup = 0;
		m_boneGroupFacial[0] = 0;
		m_boneGroupFacial[1] = 0;
		m_boneGroupFacial[2] = 0;
		m_boneGroupFacial[3] = 0;
		m_boneGroupFacial[4] = 0;
		m_bIsProceduralFacial = false;
		m_masterWeight = 0.0f;
		Reset();
	}
	void Reset(); // gmanimmesh.cpp:133
	void OnMapUnload(); // gmanimmesh.cpp:173
	void AddAnimReps(TAnimationAPI::TSkeletonState* pState, bool bIsBlinking, bool bIsTalking); // gmanimmesh.cpp:1539
	void SetFullBoneGroup(TGMAnimMesh* pMesh, TArray<TAnimSlot>& dSlots); // gmanimmesh.cpp:193
	void SetOrUpdateFullBoneGroup(TGMAnimMesh* pMesh, TArray<TAnimSlot>& dSlots); // gmanimmesh.cpp:246
	void SetPartialBoneGroup(int id, TGMAnimMesh* pMesh); // gmanimmesh.cpp:343
	void SetBoneGroupId(int id) { m_boneGroupId = id; }
	int GetBoneGroupId() const { return m_boneGroupId; }
	void* GetBoneGroup() const { return m_boneGroup; }
	TAnimPlayState& GetPlayState() { return m_playstate; }
	TAnimFadeOutBuffer& GetFadeOutBuffer() { return m_fadeOutBuffer; }
	void FadeOutPlayingAnims(float fadeLength, float speedmod); // gmanimmesh.cpp:372
	void* CreateFullBoneGroupHND(int boneGroupId, const TGMAnimMesh* pMesh); // gmanimmesh.cpp:416
	void* CreatePartialBoneGroupHND(int boneGroupId, const TGMAnimMesh* pMesh); // gmanimmesh.cpp:444
	TAnimPlayState m_playstate; /* +0x000 */
	TAnimFadeOutBuffer m_fadeOutBuffer; /* +0x388 */
	bool m_stateIsTweening; /* +0x908 */
	float m_stateTweenWeight; /* +0x90C */
	bool m_identityTrackMask; /* +0x910 */
	bool m_updateTrackMask; /* +0x911 */
protected:
	void* m_boneGroup; /* +0x914 */
	void* m_boneGroupFacial[5]; /* +0x918 */
	int m_boneGroupId; /* +0x92C */
public:
	bool m_active; /* +0x930 */
	float m_tweenInOutWeight; /* +0x934 */
	float m_masterWeight; /* +0x938 */
	bool m_bIsProceduralFacial; /* +0x93C */
}; // sizeof 0x940

struct TGMAnimMesh : public TGMMesh /* +0x0 */ {
	friend struct TAnimSlot;
	RTTI_DECLARE_NO_ID(TGMAnimMesh, TGMMesh)
	TGMAnimMesh(); // gmanimmesh.cpp:494
	virtual ~TGMAnimMesh(); // override, gmanimmesh.cpp:517
	virtual bool Load(const TGMMeshSpec& spec); // override, gmanimmesh.cpp:528
	bool LoadSkeletonModel(const TGMMeshSpec& spec); // gmanimmesh.cpp:588
	void BindAttachmentsToSkeleton(); // gmanimmesh.cpp:630
	virtual void FreeLevelData(); // override, gmanimmesh.cpp:564
	virtual void HandleStreamingUnload(); // override, gmanimmesh.cpp:579
	void RegisterBoneGroup(int slot, const char* boneGroupName); // gmanimmesh.cpp:658
	const TCBoneAnimTarget& GetBoneGroup(int);
	virtual void Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale, const TVector& vRndBoundOffset); // override, gmanimmesh.cpp:691
	virtual void Render_Debug(); // override, gmanimmesh.cpp:996
	TAnimationAPI::TSkeletonState* GetSkelState() { return m_pSkeletonState; }
	virtual void* GetSkelInst() const; // override, gmanimmesh.h:277
	void SetSkelInst(void*);
	const TCBoneAnimTarget& GetPSDDriverBoneGroup() const;
	int GetNumSlots() const { return m_slots.Length(); }
	bool QueryDebugState(int slotIndex, float& weight, TString& animName, float& elapsed, float& duration, TString& slotdetails, TString& fadedetails); // gmanimmesh.cpp:1064
	void UpdateSkeletonMatrixArray(const TMatrix4& World); // gmanimmesh.cpp:984
	virtual THavokRagdollManager* GetRagdollMgr() { return &m_RagdollMgr; }
	void CinematicMode_SetAnimation(TResource<HavokAnimationAPI::THavokAnimData>, float); // gmanimmesh.cpp:1127
	void CinematicMode_TickFacial(float elapsed); // gmanimmesh.cpp:1133
	void CinematicMode_Stop(); // gmanimmesh.cpp:1141
	static int AddAnimation(TAnimPlayState& playState, TResource<HavokAnimationAPI::THavokAnimData>, float, float, float, float, float); // gmanimmesh.cpp:1211
	void InitAnimation(int slot, TResource<HavokAnimationAPI::THavokAnimData>, float, float, float, bool, float); // gmanimmesh.cpp:1175
	virtual void TweenToAnimation(int slot, TResource<HavokAnimationAPI::THavokAnimData>, float, float, float, float, bool, float); // override, gmanimmesh.cpp:1228
	virtual void UpdateSlotAnimTime(int slot, float ticks, bool isTweening, float tweenWeight, float elapsed); // override, gmanimmesh.cpp:1459
	void UpdatePlayState(TAnimPlayState& playState, float elapsed, float matrixDeltaWeight); // gmanimmesh.cpp:1281
	void UpdateFadeOutBuffer(TAnimFadeOutBuffer& fadeBuffer, float elapsed, float matrixDeltaWeight); // gmanimmesh.cpp:1339
	void DisableSlot(int slot) { if (slot > 0) m_slots.At(slot).m_active = false; } // gmanimmesh.h:319
	TAnimSlot& GetSlotState(int id) { return m_slots[id]; } // gmanimmesh.h:325
	const TAnimSlot& GetSlotState(int) const;
	bool SecIsPlaying(int slot, TResource<HavokAnimationAPI::THavokAnimData>); // gmanimmesh.cpp:2009
	virtual void ComputeAccumulatedMatrixDelta(TQuat& dstRot, TVector& dstTrans, const TMatrix4& charMtx, float dt); // override, gmanimmesh.cpp:2060
	void UpdateBoneGroupWeights(); // gmanimmesh.cpp:1909
protected:
	void UpdateBoneGroupWeights(TAnimSlot&);
public:
	void SetScaleFactor(float value) { m_scaleFactor = value; }
	void SetAnimTime(int slot, int animslot, float time); // gmanimmesh.cpp:2049
	float GetAnimTime(int slot, int animslot); // gmanimmesh.cpp:2054
	virtual int GetNumAnimations() const; // override, gmanimmesh.cpp:1149
	virtual TResource<HavokAnimationAPI::THavokAnimData> GetAnimation(int index) const; // override, gmanimmesh.cpp:1158
	virtual float GetAnimationTime(int index) const; // override, gmanimmesh.cpp:1166
	void FacialAnimation_Setup(const char* EyeBalls, const char* EyeBrows, const char* Eyes, const char* Mouth, const char* Head); // gmanimmesh.cpp:2078
	void FacialAnimation_SetupHeadTracking(const char* SightJoint, const char* HeadJoint, const char* LeftShoulderJoint, const char* RightShoulderJoint); // gmanimmesh.cpp:2083
	bool InitFacialAnimation(const char* EyeBalls, const char* EyeBrows, const char* Eyes, const char* Mouth, const char* Head, int* pEyeBallsID, int* pEyeBrowsID, int* pEyesID, int* pMouthID, int* pHeadID, int* pEyeBallsOldID, int* pEyeBrowsOldID, int* pEyesOldID, int* pMouthOldID, int* pHeadOldID, int* pEyeDartID); // gmanimmesh.cpp:2107
	void PlayFacialAnimation(int slot, int facialAnimId, float time, float weight, int facialAnimOldId, float timeOld, float weightOld, float fProceduralTween, bool bIsImportant); // gmanimmesh.cpp:2254
	void UpdateHead(float time, float weight, float timeOld, float weightOld, float trackTime, float trackWeight, float fProceduralTween, bool bIsImportant); // gmanimmesh.cpp:2321
	void UpdatePSDDrivers(); // gmanimmesh.cpp:1851
	void ForceIKUpdate(); // gmanimmesh.cpp:991
	void SetFadeSpeedMod(float speedmod) { m_fadeSpeedMod = speedmod; }
	float GetFadeSpeedMod() { return m_fadeSpeedMod; }
	void SetSkeletalUpdateSkip(bool bSkipUpdate) { m_bSkipSkeletonUpdate = bSkipUpdate; }
	void SetCinematicRenderboundUpdateSkip(bool bSkipUpdate) { m_bSkipCinematicRenderBoundUpdate = bSkipUpdate; }
	void SetIsBlinking(bool bBlinking) { m_bIsBlinking = bBlinking; }
	void SetIsTalking(bool bTalking) { m_bIsTalking = bTalking; }
	void SetDirty() { m_bAnimDirty = true; }
	void RemapSkeleton(); // gmanimmesh.cpp:2355
	bool m_updateIK; /* +0x0FC */
	TGameFacialAnimation m_facialAnimation; /* +0x100 */
protected:
	void AllocateSlots(int slot); // gmanimmesh.cpp:644
	void UpdateSkeletonStateAnimReps(); // gmanimmesh.cpp:1833
	bool m_bSkipSkeletonUpdate; /* +0x780 */
	bool m_bSkipCinematicRenderBoundUpdate; /* +0x781 */
	bool m_bIsBlinking; /* +0x782 */
	bool m_bIsTalking; /* +0x783 */
	bool m_bAnimDirty; /* +0x784 */
	float m_fadeSpeedMod; /* +0x788 */
	TCBoneAnimTarget m_PSDDriverBoneGroup; /* +0x78C */
	TAnimationAPI::TSkeletonState* m_pSkeletonState; /* +0x7A4 */
	TArray<TCBoneAnimTarget> m_pBoneGroups; /* +0x7A8 */
	TArray<TAnimSlot> m_slots; /* +0x7C8 */
	TResource<HavokAnimationAPI::THavokAnimData> m_cinematicAnim; /* +0x7E8 */
	float m_cinematicAnimTime; /* +0x7EC */
	struct TBoneGroupEntry {
		TBoneGroupEntry(const char*, int);
		const char* m_name; /* +0x000 */
		int m_slot; /* +0x004 */
	}; // sizeof 0x8
	float m_scaleFactor; /* +0x7F0 */
	THavokRagdollManager m_RagdollMgr; /* +0x7F4 */
}; // sizeof 0x820

inline void* TGMAnimMesh::GetSkelInst() const
{
	return m_pSkeletonState ? m_pSkeletonState->GetInstanceData() : 0;
}
extern bool g_bHackForceProceduralFacial;
#endif
