#ifndef IINTERACTIVEMESH_H
#define IINTERACTIVEMESH_H

#include "StdDynArray.h"
#include "StdList.h"
#include "../IInstancePtr.hpp"
#include "StdIDString.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../AIEnumValues.h"
#include "../../../Slayer/Standard/StdMathVector.h"
#include "../../../Slayer/Standard/StdMathMatrix.h"
#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "ChunkSystem.h"
#include "../../../Slayer/Standard/TXMLSerializationDelegates.hpp"
#include "../../../Slayer/Standard/StdMathQuat.h"

struct TString;
struct TTypeInfoPrim;
template <class T> struct IInstancePtr;
struct IPickup;
struct TScriptDef;
struct IInteractiveMesh;
struct TInstRenderData;
struct TXMLPropertyFormatter;
struct TInteractiveItem {
	TArray<TString> dItemType; /* +0x000 */
	TArray<TTypeInfoPrim> m_dItemType; /* +0x020 */
	TArray<TString> m_dWeaponName; /* +0x040 */
	TArray<IInstancePtr<IPickup> > m_dpSpecificItem; /* +0x060 */
	TInteractiveItem(); // iinteractivemesh.cpp:4347
	void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:4351
	void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:4371
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:4379
}; // sizeof 0x80

struct IObject;
template <class T> struct TArray;
struct TArchive;
struct TInteractiveTriggerList {
	IInstancePtr<IObject> m_pObject; /* +0x000 */
	bool m_bUntrigger; /* +0x004 */
	bool m_bOnce; /* +0x005 */
	float m_percentage; /* +0x008 */
	TIDString m_idsStateName; /* +0x00C */
	TIDString m_idsAttachmentName; /* +0x018 */
	bool m_bTriggered; /* +0x024 */
	TInteractiveTriggerList(); // iinteractivemesh.cpp:4562
	void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:4568
	void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:4590
	bool SerializePersistentData(TArchive& aArchive); // iinteractivemesh.cpp:4650
}; // sizeof 0x28

struct IMesh;
template <class T> struct TArray;
struct TLinkedMeshMapEntry {
	TArray<TIDString> m_dMountNames; /* +0x000 */ // Name inferred from the PC MountName drop list.
	TIDString m_idsMountName; /* +0x020 */
	IInstancePtr<IMesh> m_pIMesh; /* +0x02C */
	bool m_bNeedsTick; /* +0x030 */
	TLinkedMeshMapEntry(); // iinteractivemesh.cpp:617
	void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:621
	void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:635
}; // sizeof 0x34 on PC

namespace HavokAnimationAPI { struct THavokAnimData; }
struct TInteractiveLinkedMesh;
struct TInteractivePlayState;
struct TInteractiveMeshModify;
struct TInternalLinkedMesh {
	TIDString m_idsMountName; /* +0x000 */
	TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x00C */
	float m_animationSpeed; /* +0x010 */
	float m_totalAnimTime; /* +0x014 */
	float m_currentAnimTime; /* +0x018 */
	float m_tweenTicks; /* +0x01C */
	float m_animationTween; /* +0x020 */
	bool m_bPlayBackward; /* +0x024 */
	bool m_bPlayAfterFinished; /* +0x025 */
	bool m_bSyncAnimToCharacter; /* +0x026 */
	TInteractiveLinkedMesh* m_pLinkedMesh; /* +0x028 */
	TArray<TInteractivePlayState> m_dSoundState; /* +0x02C */
	TArray<TInteractivePlayState> m_dFXState; /* +0x04C */
	TArray<TInteractivePlayState> m_dChunkState; /* +0x06C */
	TArray<TInteractiveMeshModify> m_dMeshModify; /* +0x08C */
	TInternalLinkedMesh(); // iinteractivemesh.cpp:3956
}; // sizeof 0xAC

struct TIDString;
struct TProfiled {
	TArray<TIDString> m_dProfileName; /* +0x000 */
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:148
}; // sizeof 0x20

struct TCharacterClassRestrictions {
	TArray<TString> m_dDisallowCharacterClassNames; /* +0x000 */
	TArray<enum EAICharClass> m_dDisallowCharClasses; /* +0x020 */
	TArray<TString> m_dAllowCharacterClassNames; /* +0x040 */
	TArray<enum EAICharClass> m_dAllowCharClasses; /* +0x060 */
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:156
}; // sizeof 0x80

struct TInteractiveFeedback {
	TArray<TIDString> m_dOnTouchText; /* +0x000 */
	int m_indexOnTouchText; /* +0x020 */
	float m_delayOnTouchText; /* +0x024 */
	TArray<TIDString> m_dOnTouchNotEquipedText; /* +0x028 */
	int m_indexOnTouchNotEquipedText; /* +0x048 */
	float m_delayOnTouchNotEquipedText; /* +0x04C */
	TArray<TIDString> m_dOnTouchMissingRequirementText; /* +0x050 */
	int m_indexOnTouchMissingRequirementText; /* +0x070 */
	float m_delayOnTouchMissingRequirementText; /* +0x074 */
	TArray<TIDString> m_dOnTouchHasRequirementText; /* +0x078 */
	int m_indexOnTouchHasRequirementText; /* +0x098 */
	float m_delayOnTouchHasRequirementText; /* +0x09C */
	TArray<TIDString> m_dOnSuccessText; /* +0x0A0 */
	int m_indexOnSuccessText; /* +0x0C0 */
	float m_onSuccessTextTime; /* +0x0C4 */
	TArray<TIDString> m_dOnFailedText; /* +0x0C8 */
	int m_indexOnFailedText; /* +0x0E8 */
	float m_onFailedTextTime; /* +0x0EC */
	TArray<TIDString> m_dOnFailedMissingRequirementText; /* +0x0F0 */
	int m_indexOnFailedMissingRequirementText; /* +0x110 */
	float m_onFailedMissingRequirementTextTime; /* +0x114 */
	TArray<TIDString> m_dOnFailedNotEquipedText; /* +0x118 */
	int m_indexOnFailedNotEquipedText; /* +0x138 */
	float m_onFailedNotEquipedTextTime; /* +0x13C */
	TInteractiveFeedback(); // iinteractivemesh.cpp:1791
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:1795
}; // sizeof 0x140

struct TInteractiveMeshNPCSettings {
    bool m_bUseIfBlockingPath; /* +0x000 */
    TIDString m_idsAutoSuccessState; /* +0x004 */
    TIDString m_idsAutoFailureState; /* +0x010 */
    TIDString m_idsPolyFlagStartAttachmentName; /* +0x01C */
    TVector m_vPolyFlagEndLocalOffset; /* +0x030 */ // check alignment
    bool m_bMarkNavPolysUpwardOnly; /* +0x040 */
    bool m_bMarkNavPolysDownwardOnly; /* +0x041 */
    TInteractiveMeshNPCSettings(); // iinteractivemesh.cpp:2478
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:2483
}; // sizeof 0x50

struct TInteractiveSound;
struct TInteractiveFX;
struct TInteractiveChunk : public TProfiled /* +0x0 */ {
    bool m_bInited; /* +0x020 */
    bool m_bPreCached; /* +0x021 */
    ChunkSystem::TXMLChunk m_chunkDef; /* +0x024 */
    TIDString m_idsMountName; /* +0x12C */
    TIDString m_idsChunkType; /* +0x138 */
    int m_meshIndex; /* +0x144 */
    int m_frame; /* +0x148 */
    bool m_bPlayOnlyOncePerState; /* +0x14C */
    float m_randomness; /* +0x150 */
    TVector m_linearVelocity; /* +0x160 */
    float m_randomVelocityVerticalBias; /* +0x170 */
    float m_randomVelocityHorizontal; /* +0x174 */
    float m_randomVelocityHorizontalDeviation; /* +0x178 */
    TInteractiveChunk(); // iinteractivemesh.cpp:351
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:355
    void SetPlayingState(TArray<TInteractivePlayState>& dlist, int index); // iinteractivemesh.cpp:370
    bool Init(IInteractiveMesh* pMesh); // iinteractivemesh.cpp:386
    void PreCache(); // iinteractivemesh.cpp:401
}; // sizeof 0x180
struct TScriptBindInstanceCounter;
struct TInteractionFailedSequence : public TProfiled /* +0x0 */, public TCharacterClassRestrictions /* +0x20 */ {
    bool m_bInited; /* +0x0A0 */
    bool m_bPreCached; /* +0x0A1 */
    bool m_bScriptBound; /* +0x0A2 */
    TIDString m_idsCharacterSequence; /* +0x0A4 */
    TIDString m_idsMeshAnimation; /* +0x0B0 */
    int m_objectSkip; /* +0x0BC */
    int m_lowFrame; /* +0x0C0 */
    int m_highFrame; /* +0x0C4 */
    TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x0C8 */
    bool m_bSyncAnimToCharacter; /* +0x0CC */
    bool m_bLoopIfNotSyncedToCharacter; /* +0x0CD */
    TIDString m_idsStateOnFail; /* +0x0D0 */
    TIDString m_idsStateOnRewind; /* +0x0DC */
    TIDString m_idsTypeOnFail; /* +0x0E8 */
    TIDString m_idsTypeOnRewind; /* +0x0F4 */
    unsigned int m_skip; /* +0x100 */
    float m_tween; /* +0x104 */
    unsigned int m_numAHOInterpFrames; /* +0x108 */
    float m_animationTime; /* +0x10C */
    float m_animationSpeed; /* +0x110 */
    float m_animationTween; /* +0x114 */
    TArray<TInteractiveLinkedMesh> m_dLinkedMesh; /* +0x118 */
    bool m_bPlayBackward; /* +0x138 */
    bool m_bAutomaticStartNextState; /* +0x139 */
    TIDString m_automaticStartAttachment; /* +0x13C */
    bool m_bAutomaticStartRewindState; /* +0x148 */
    TIDString m_automaticStartRewindAttachment; /* +0x14C */
    TArray<TInteractiveSound> m_dSound; /* +0x158 */
    TArray<TInteractiveFX> m_dFX; /* +0x178 */
    TArray<TInteractiveChunk> m_dChunk; /* +0x198 */
    bool m_bDoneOnAnimEnd; /* +0x1B8 */
    TArray<TInteractiveMeshModify> m_dMeshModify; /* +0x1BC */
    TArray<TIDString> m_dBindCharacterSequence; /* +0x1DC */
    bool m_bDisableFootIK; /* +0x1FC */
    bool m_bDisableAllIK; /* +0x1FD */
    TInteractionFailedSequence(); // iinteractivemesh.cpp:677
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:681
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:760
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:718
    void ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad); // iinteractivemesh.cpp:860
    void ClearFlags(); // iinteractivemesh.cpp:881
}; // sizeof 0x200

enum IMS_PLAY_STATE {
    IMS_PLAY_ERROR = 0,
    IMS_PLAY_NOTPLAYED = 1,
    IMS_PLAY_PLAYED = 2,
    IMS_PLAY_INFINITE = 3,
    IMS_SOUND_NUM = 4
}; // sizeof 0x4

struct TFXHandle;
namespace ChunkSystem { struct TChunk; }
struct TInteractivePlayState {
    IMS_PLAY_STATE m_state; /* +0x000 */
    int m_index; /* +0x004 */
    unsigned int m_hSound; /* +0x008 */
    float m_soundAttenuationRange; /* +0x00C */
    TFXHandle* m_pFX; /* +0x010 */
    TInteractiveChunk* m_pChunkTemplate; /* +0x014 */
    ChunkSystem::TChunk* m_pChunk; /* +0x018 */
    TInteractivePlayState(); // iinteractivemesh.cpp:3939
}; // sizeof 0x1C

struct TInteractiveRequiredItem : public TInteractiveItem /* +0x0 */ {
    typedef TInteractiveItem Parent;
    bool m_bRequiredForAttempt; /* +0x080 */
    bool m_bCheckIfReady; /* +0x081 */
    bool m_bDestroyAfterSuccessfullAttempt; /* +0x082 */
    bool m_bDestroyAfterFailedAttempt; /* +0x083 */
    bool m_bRemoveRequirementAfterSuccessfullAttempt; /* +0x084 */
    bool m_bRemoveRequirementAfterFailedAttempt; /* +0x085 */
    TInteractiveRequiredItem(); // iinteractivemesh.cpp:4403
    void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:4407
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:4418
}; // sizeof 0x88

struct TInteractiveSnapLinkedMesh : public TProfiled /* +0x0 */ {
    TIDString m_idsMountName; /* +0x020 */
    bool m_bContinuousSnap; /* +0x02C */
    TInteractiveSnapLinkedMesh(); // iinteractivemesh.cpp:601
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:605
}; // sizeof 0x30

struct TInteractiveRequirements;
struct TInteractiveScriptOverride : public TProfiled /* +0x0 */, public TCharacterClassRestrictions /* +0x20 */ {
    bool m_bInited; /* +0x0A0 */
    bool m_bPreCached; /* +0x0A1 */
    bool m_bScriptBound; /* +0x0A2 */
    TIDString m_idsScriptName; /* +0x0A4 */
    TIDString m_idsCharacterSequence; /* +0x0B0 */
    TIDString m_idsMeshAnimation; /* +0x0BC */
    int m_lowFrame; /* +0x0C8 */
    int m_highFrame; /* +0x0CC */
    int m_objectSkip; /* +0x0D0 */
    TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x0D4 */
    bool m_bSyncAnimToCharacter; /* +0x0D8 */
    bool m_bLoopIfNotSyncedToCharacter; /* +0x0D9 */
    TIDString m_idsTypeOnSucess; /* +0x0DC */
    TIDString m_idsTypeOnRewind; /* +0x0E8 */
    TIDString m_idsStateOnSucess; /* +0x0F4 */
    TIDString m_idsStateOnRewind; /* +0x100 */
    unsigned int m_skip; /* +0x10C */
    float m_tween; /* +0x110 */
    unsigned int m_numAHOInterpFrames; /* +0x114 */
    float m_animationTime; /* +0x118 */
    float m_animationSpeed; /* +0x11C */
    float m_animationTween; /* +0x120 */
    bool m_bHasFailedSequence; /* +0x124 */
    TInteractionFailedSequence* m_pFailedSequence; /* +0x128 */
    TArray<TInteractiveLinkedMesh> m_dLinkedMesh; /* +0x12C */
    bool m_bPlayBackward; /* +0x14C */
    bool m_bAutomaticStartNextState; /* +0x14D */
    bool m_bAutomaticStartRewindState; /* +0x14E */
    TIDString m_automaticStartAttachment; /* +0x150 */
    TIDString m_automaticStartRewindAttachment; /* +0x15C */
    TArray<TInteractiveSound> m_dSound; /* +0x168 */
    TArray<TInteractiveFX> m_dFX; /* +0x188 */
    TArray<TInteractiveChunk> m_dChunk; /* +0x1A8 */
    bool m_bDoneOnAnimEnd; /* +0x1C8 */
    TArray<TInteractiveMeshModify> m_dMeshModify; /* +0x1CC */
    bool m_bHasRequirements; /* +0x1EC */
    TInteractiveRequirements* m_pRequirements; /* +0x1F0 */
    TArray<TIDString> m_dBindCharacterSequence; /* +0x1F4 */
    bool m_bDisableFootIK; /* +0x214 */
    bool m_bDisableAllIK; /* +0x215 */
    TInteractiveScriptOverride(); // iinteractivemesh.cpp:919
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:923
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:1097
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:1031
    void ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad); // iinteractivemesh.cpp:1221
    void ClearFlags(); // iinteractivemesh.cpp:1266
}; // sizeof 0x218

struct TInteractiveScriptBind : public TProfiled /* +0x0 */ {
    bool m_bInited; /* +0x020 */
    bool m_bPreCached; /* +0x021 */
    bool m_bScriptBound; /* +0x022 */
    TArray<TIDString> m_dTypeName; /* +0x024 */
    TInteractiveScriptBind(); // iinteractivemesh.cpp:2566
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:2570
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2612
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2576
    void ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad); // iinteractivemesh.cpp:2654
    void ClearFlags(); // iinteractivemesh.cpp:2690
}; // sizeof 0x44

struct TInteractiveMeshState;
struct TInteractiveMeshAnimation;
struct TInteractiveMeshType : public TProfiled /* +0x0 */, public TCharacterClassRestrictions /* +0x20 */ {
    bool m_bInited; /* +0x0A0 */
    bool m_bPreCached; /* +0x0A1 */
    bool m_bScriptBound; /* +0x0A2 */
    TIDString m_idsTypeName; /* +0x0A4 */
    bool m_bAutomaticInteraction; /* +0x0B0 */
    TArray<TInteractiveMeshState> m_dMeshState; /* +0x0B4 */
    TInteractiveMeshNPCSettings m_NPCSettings; /* +0x0E0 */ // check alignment (holds TVector)
    bool m_bShouldAlwaysTick; /* +0x130 */
    TArray<TInteractiveMeshAnimation> m_dMeshAnimation; /* +0x134 */
    TArray<TInteractiveScriptBind> m_dScriptBind; /* +0x154 */
    bool m_bHasRequirements; /* +0x174 */
    TInteractiveRequirements* m_pRequirements; /* +0x178 */
    TArray<TIDString> m_dBindCharacterSequence; /* +0x17C */
    bool m_bPushOthersOutOfTheWay; /* +0x19C */
    TInteractiveMeshType(); // iinteractivemesh.cpp:2707
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:2711
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2788
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2763
    void ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad); // iinteractivemesh.cpp:2841
    void ClearFlags(); // iinteractivemesh.cpp:2862
}; // sizeof 0x1A0

struct TInteractiveAttachment;
struct TInteractiveChangeState;
struct TInteractiveMeshState : public TProfiled /* +0x0 */, public TCharacterClassRestrictions /* +0x20 */ {
    bool m_bInited; /* +0x0A0 */
    bool m_bPreCached; /* +0x0A1 */
    bool m_bScriptBound; /* +0x0A2 */
    TIDString m_idsStateName; /* +0x0A4 */
    TArray<TInteractiveSnapLinkedMesh> m_dSnapLinkedMesh; /* +0x0B0 */
    TArray<TInteractiveAttachment> m_dMeshAttachment; /* +0x0D0 */
    TArray<TInteractiveChangeState> m_dChangeState; /* +0x0F0 */
    TArray<TInteractiveSound> m_dSound; /* +0x110 */
    TIDString m_idsMeshAnimation; /* +0x130 */
    int m_lowFrame; /* +0x13C */
    int m_highFrame; /* +0x140 */
    TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x144 */
    float m_animationSpeed; /* +0x148 */
    float m_animationTween; /* +0x14C */
    bool m_bPlayBackward; /* +0x150 */
    bool m_bContinueStateSoundsDuringInteraction; /* +0x151 */
    bool m_bContinueStateFXDuringInteraction; /* +0x152 */
    bool m_bContinueStateChunksDuringInteraction; /* +0x153 */
    bool m_bPackHeldItem; /* +0x154 */
    bool m_bBlockNavmesh; /* +0x155 */
    bool m_bSelectableInEditor; /* +0x156 */
    bool m_bShouldAlwaysTick; /* +0x157 */
    TArray<TInteractiveFX> m_dFX; /* +0x158 */
    TArray<TInteractiveChunk> m_dChunk; /* +0x178 */
    bool m_bAutomaticInteraction; /* +0x198 */
    bool m_bHasRequirements; /* +0x199 */
    TInteractiveRequirements* m_pRequirements; /* +0x19C */
    TArray<TIDString> m_dBindCharacterSequence; /* +0x1A0 */
    float m_soundAttenuationRange; /* +0x1C0 */
    TInteractiveMeshState(); // iinteractivemesh.cpp:2271
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:2275
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2373
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2337
    void ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad); // iinteractivemesh.cpp:2440
    void ClearFlags(); // iinteractivemesh.cpp:2459
}; // sizeof 0x1C4

struct TInteractiveMeshProfile : public TProfiled /* +0x0 */, public TCharacterClassRestrictions /* +0x20 */ {
    bool m_bInited; /* +0x0A0 */
    TArray<TIDString> m_dMeshName; /* +0x0A4 */
    TIDString m_idsDefaultType; /* +0x0C4 */
    TIDString m_idsDefaultState; /* +0x0D0 */
    TString m_strDefaultCollisionMaterial; /* +0x0DC */
    bool m_bHasRequirements; /* +0x0E0 */
    TInteractiveRequirements* m_pRequirements; /* +0x0E4 */
    TArray<TIDString> m_dSelectableProfile; /* +0x0E8 */
    TInteractiveMeshProfile(); // iinteractivemesh.cpp:2885
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:2889
    bool Init(IInteractiveMesh* pInteractiveMesh); // iinteractivemesh.cpp:2934
    bool IsProfile(TIDString); // iinteractivemesh.cpp:2957
    bool IsProfile(TArray<TIDString>& dProfileName); // iinteractivemesh.cpp:2967
}; // sizeof 0x108

struct TInteractiveLinkedMesh : public TProfiled /* +0x0 */ {
    bool m_bInited; /* +0x020 */
    bool m_bPreCached; /* +0x021 */
    TIDString m_idsMountName; /* +0x024 */
    TIDString m_idsMeshAnimation; /* +0x030 */
    int m_lowFrame; /* +0x03C */
    int m_highFrame; /* +0x040 */
    int m_objectSkip; /* +0x044 */
    float m_animationSpeed; /* +0x048 */
    float m_animationTween; /* +0x04C */
    TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x050 */
    bool m_bPlayAfterFinished; /* +0x054 */
    bool m_bPlayBackward; /* +0x055 */
    bool m_bSyncAnimToCharacter; /* +0x056 */
    TArray<TInteractiveSound> m_dSound; /* +0x058 */
    TArray<TInteractiveFX> m_dFX; /* +0x078 */
    TArray<TInteractiveChunk> m_dChunk; /* +0x098 */
    TArray<TInteractiveMeshModify> m_dMeshModify; /* +0x0B8 */
    TInteractiveLinkedMesh(); // iinteractivemesh.cpp:441
    void PreCache();
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:519
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:445
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:542
    TInternalLinkedMesh ToInternalLinkedMesh(IMesh* pIMesh); // iinteractivemesh.cpp:464
    void ClearFlags(); // iinteractivemesh.cpp:591
}; // sizeof 0xD8

struct TInteractiveChunk;
struct TInteractiveChangeState : public TProfiled /* +0x0 */ {
    bool m_bInited; /* +0x020 */
    bool m_bPreCached; /* +0x021 */
    bool m_bScriptBound; /* +0x022 */
    TIDString m_idsTypeOnChange; /* +0x024 */
    TIDString m_idsStateOnChange; /* +0x030 */
    TIDString m_idsMeshAnimation; /* +0x03C */
    int m_lowFrame; /* +0x048 */
    int m_highFrame; /* +0x04C */
    int m_objectSkip; /* +0x050 */
    TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x054 */
    bool m_bPlayBackward; /* +0x058 */
    float m_animationSpeed; /* +0x05C */
    float m_animationTween; /* +0x060 */
    TIDString m_idsChangeStateMode; /* +0x064 */
    TIDString m_idsScriptName; /* +0x070 */
    float m_distance; /* +0x07C */
    float m_time; /* +0x080 */
    TArray<TInteractiveLinkedMesh> m_dLinkedMesh; /* +0x084 */
    bool m_bAutomaticStartNextState; /* +0x0A4 */
    TIDString m_automaticStartAttachment; /* +0x0A8 */
    TArray<TInteractiveSound> m_dSound; /* +0x0B4 */
    TArray<TIDString> m_dSequenceName; /* +0x0D4 */
    bool m_bDoneOnAnimEnd; /* +0x0F4 */
    TArray<TInteractiveMeshModify> m_dMeshModify; /* +0x0F8 */
    TArray<TInteractiveFX> m_dFX; /* +0x118 */
    TArray<TInteractiveChunk> m_dChunk; /* +0x138 */
    bool m_bAutomaticInteraction; /* +0x158 */
    TInteractiveChangeState(); // iinteractivemesh.cpp:1297
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:1301
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:1372
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:1329
    void ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad); // iinteractivemesh.cpp:1358
    void ClearFlags(); // iinteractivemesh.cpp:1451
}; // sizeof 0x15C

struct TInteractiveSound : public TProfiled /* +0x0 */ {
    bool m_bInited; /* +0x020 */
    TString m_strSoundCueName; /* +0x024 */
    int m_frame; /* +0x028 */
    bool m_bPlayOnlyOncePerState; /* +0x02C */
    float m_randomness; /* +0x030 */
    TIDString m_idsMountName; /* +0x034 */
    TInteractiveSound(); // iinteractivemesh.cpp:230
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:234
    void SetPlayingState(TArray<TInteractivePlayState>& dlist, int index); // iinteractivemesh.cpp:244
    bool Init(IInteractiveMesh* pMesh); // iinteractivemesh.cpp:260
}; // sizeof 0x40

struct TInteractiveMeshMount : public TProfiled /* +0x0 */ {
    TIDString m_idsMountName; /* +0x020 */
    TIDString m_idsParentName; /* +0x02C */
    TMatrix4 m_offset; /* +0x040 */ // check alignment
    TInteractiveMeshMount(); // iinteractivemesh.cpp:2984
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:2988
}; // sizeof 0x80

struct TInteractiveMeshModify : public TProfiled /* +0x0 */ {
    int m_frame; /* +0x020 */
    TArray<TIDString> m_dTurnPartOn; /* +0x024 */
    TArray<TIDString> m_dTurnPartOff; /* +0x044 */
    TInteractiveMeshModify(); // iinteractivemesh.cpp:415
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:419
}; // sizeof 0x64

struct TInteractiveMeshGroup : public TCharacterClassRestrictions /* +0x0 */ {
    bool m_bInited; /* +0x080 */
    bool m_bPreCached; /* +0x081 */
    TArray<TInteractiveMeshProfile> m_dMeshProfile; /* +0x084 */
    TArray<TInteractiveMeshMount> m_dMeshMount; /* +0x0A4 */
    TArray<TInteractiveMeshType> m_dMeshType; /* +0x0C4 */
    TIDString m_idsScriptDebugOverrideType; /* +0x0E4 */
    TIDString m_idsScriptDebugOverrideState; /* +0x0F0 */
    bool m_bForceLoadAllTypeAssets; /* +0x0FC */
    TString m_strProxyMeshName; /* +0x100 */
    bool m_bShowProxyInEditor; /* +0x104 */
    bool m_bAutomaticInteraction; /* +0x105 */
    bool m_bHasRequirements; /* +0x106 */
    TInteractiveRequirements* m_pRequirements; /* +0x108 */
    TArray<TIDString> m_dBindCharacterSequence; /* +0x10C */
    TMeshAttachmentInfo m_proxyAttachments; /* +0x12C */
    TInteractiveMeshGroup(); // iinteractivemesh.cpp:3005
    void Cleanup();
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:3009
    bool Init(IInteractiveMesh* pInteractiveMesh); // iinteractivemesh.cpp:3074
    void PreCache(); // iinteractivemesh.cpp:3057
    void ClearFlags(); // iinteractivemesh.cpp:3091
}; // sizeof 0x14C

template <class T> struct TResource;
struct TInteractiveMeshAnimation : public TProfiled /* +0x0 */ {
    bool m_bInited; /* +0x020 */
    bool m_bPreCached; /* +0x021 */
    TArray<TIDString> m_dMeshAnimationName; /* +0x024 */
    TArray<TResource<HavokAnimationAPI::THavokAnimData> > m_dMeshAnimationHandle; /* +0x044 */
    TInteractiveMeshAnimation(); // iinteractivemesh.cpp:2502
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:2506
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2530
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2514
    void ClearFlags(); // iinteractivemesh.cpp:2554
}; // sizeof 0x64

struct TInteractiveFX : public TProfiled /* +0x0 */ {
    bool m_bInited; /* +0x020 */
    bool m_bPreCached; /* +0x021 */
    TIDString m_idsFXName; /* +0x024 */
    int m_frame; /* +0x030 */
    bool m_bPlayOnlyOncePerState; /* +0x034 */
    float m_randomness; /* +0x038 */
    TIDString m_idsMountName; /* +0x03C */
    TInteractiveFX(); // iinteractivemesh.cpp:283
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:287
    void SetPlayingState(TArray<TInteractivePlayState>& dlist, int index); // iinteractivemesh.cpp:297
    bool Init(IInteractiveMesh* pMesh); // iinteractivemesh.cpp:312
    void PreCache(); // iinteractivemesh.cpp:327
}; // sizeof 0x48

struct TInteractiveRequirements {
    TIDString m_idsStateName; /* +0x000 */
    TIDString m_idsAttachmentName; /* +0x00C */
    TInteractiveRequiredItem m_heldItem; /* +0x018 */
    TArray<TInteractiveRequiredItem> m_requiredInventoryItems; /* +0x0A0 */
    bool m_bAutoEquipNeededItem; /* +0x0C0 */
    bool m_bEquipLastHeldItem; /* +0x0C1 */
    bool m_bPackHeldItem; /* +0x0C2 */
    bool m_bOnlyGiveToPlayer; /* +0x0C3 */
    bool m_bOnlyGiveOnce; /* +0x0C4 */
    TArray<TInteractiveItem> m_dSucessItem; /* +0x0C8 */
    TArray<TInteractiveItem> m_dFailedItem; /* +0x0E8 */
    TInteractiveRequirements(); // iinteractivemesh.cpp:4440
    void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:4444
    void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:4471
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:4537
}; // sizeof 0x108

struct TInteractiveAttachmentOverrideFeedback : public TInteractiveFeedback /* +0x0 */ {
    typedef TInteractiveFeedback Parent;
    TIDString m_idsStateName; /* +0x140 */
    TIDString m_idsAttachmentName; /* +0x14C */
    bool m_bOnTouchText; /* +0x158 */
    bool m_bOnTouchHasRequirementText; /* +0x159 */
    bool m_bOnTouchNotEquipedText; /* +0x15A */
    bool m_bOnTouchMissingRequirementText; /* +0x15B */
    bool m_bOnSuccessText; /* +0x15C */
    bool m_bOnFailedText; /* +0x15D */
    bool m_bOnFailedNotEquipedText; /* +0x15E */
    bool m_bOnFailedMissingRequirementText; /* +0x15F */
    TInteractiveAttachmentOverrideFeedback(); // iinteractivemesh.cpp:1627
    void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:1631
    void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:1676
}; // sizeof 0x160

struct TInteractiveAttachmentOverrideBound {
    TIDString m_idsStateName; /* +0x000 */
    TIDString m_idsAttachmentName; /* +0x00C */
    bool m_bCanPlayerUse; /* +0x018 */
    bool m_bCanNPCUse; /* +0x019 */
    bool m_bAutomaticInteraction; /* +0x01A */
    bool m_bAlignment; /* +0x01B */
    TIDString m_idsAlignmentMode; /* +0x01C */
    bool m_bRadius; /* +0x028 */
    float m_radius; /* +0x02C */
    bool m_bWidth; /* +0x030 */
    float m_width; /* +0x034 */
    bool m_bLength; /* +0x038 */
    float m_length; /* +0x03C */
    bool m_bHeight; /* +0x040 */
    float m_height; /* +0x044 */
    bool m_bOffset; /* +0x048 */
    TVector m_offset; /* +0x050 */ // check alignment
    bool m_bDynamicBound; /* +0x060 */
    bool m_bEnableDynamicBound; /* +0x061 */
    TInteractiveAttachmentOverrideBound(); // iinteractivemesh.cpp:1480
    void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:1494
    void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:1537
}; // sizeof 0x70

struct TInteractiveMeshBound;
struct TInteractiveStateBounds {
    TIDString m_idsStateName; /* +0x000 */
    TArray<TInteractiveMeshBound> m_dBound; /* +0x00C */
}; // sizeof 0x2C

struct TInteractiveMeshEntry {
    IInteractiveMesh* m_pInteractiveMesh; /* +0x000 */
    TInteractiveMeshBound* m_pInteractiveBound; /* +0x004 */
    float m_distanceSQ; /* +0x008 */
    float m_angle; /* +0x00C */
    TInteractiveMeshEntry(); // iinteractivemesh.h:1356
}; // sizeof 0x10

namespace physics { struct TRigidBody; }
namespace physics { struct TPhantom; }
struct TGMAttachment;
struct TInteractiveAttachment : public TInteractiveFeedback /* +0x0 */, public TProfiled /* +0x140 */, public TCharacterClassRestrictions /* +0x160 */ {
    typedef TInteractiveFeedback Parent;
    bool m_bInited; /* +0x1E0 */
    bool m_bPreCached; /* +0x1E1 */
    bool m_bScriptBound; /* +0x1E2 */
    TArray<TIDString> m_dAttachmentName; /* +0x1E4 */
    TIDString m_idsCharacterSequence; /* +0x204 */
    TIDString m_idsMeshAnimation; /* +0x210 */
    int m_lowFrame; /* +0x21C */
    int m_highFrame; /* +0x220 */
    int m_objectSkip; /* +0x224 */
    TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x228 */
    bool m_bSyncAnimToCharacter; /* +0x22C */
    bool m_bLoopIfNotSyncedToCharacter; /* +0x22D */
    TIDString m_idsTypeOnSucess; /* +0x230 */
    TIDString m_idsTypeOnRewind; /* +0x23C */
    TIDString m_idsStateOnSucess; /* +0x248 */
    TIDString m_idsStateOnRewind; /* +0x254 */
    TIDString m_idsAlignmentMode; /* +0x260 */
    unsigned int m_skip; /* +0x26C */
    float m_tween; /* +0x270 */
    unsigned int m_numAHOInterpFrames; /* +0x274 */
    float m_animationTime; /* +0x278 */
    float m_animationSpeed; /* +0x27C */
    float m_animationTween; /* +0x280 */
    TArray<TInteractiveScriptOverride> m_dScriptOverride; /* +0x284 */
    bool m_bHasFailedSequence; /* +0x2A4 */
    TInteractionFailedSequence* m_pFailedSequence; /* +0x2A8 */
    TArray<TInteractiveLinkedMesh> m_dLinkedMesh; /* +0x2AC */
    bool m_bPlayBackward; /* +0x2CC */
    bool m_bAutomaticStartNextState; /* +0x2CD */
    TIDString m_automaticStartAttachment; /* +0x2D0 */
    bool m_bAutomaticStartRewindState; /* +0x2DC */
    TIDString m_automaticStartRewindAttachment; /* +0x2E0 */
    bool m_bDoneOnAnimEnd; /* +0x2EC */
    TBounds m_bound; /* +0x2F0 */
    bool m_bAlignToXLine; /* +0x314 */
    bool m_bAlignToEdgeFacingCenter; /* +0x315 */
    TVector m_offset; /* +0x320 */
    float m_facingAngle; /* +0x330 */
    TArray<TInteractiveSound> m_dSound; /* +0x334 */
    TArray<TInteractiveFX> m_dFX; /* +0x354 */
    TArray<TInteractiveChunk> m_dChunk; /* +0x374 */
    TArray<TInteractiveMeshModify> m_dMeshModify; /* +0x394 */
    bool m_bAutomaticInteraction; /* +0x3B4 */
    bool m_bHasRequirements; /* +0x3B5 */
    TInteractiveRequirements* m_pRequirements; /* +0x3B8 */
    TArray<TIDString> m_dBindCharacterSequence; /* +0x3BC */
    TVector m_autoNavOffset; /* +0x3E0 */
    bool m_bDisableFootIK; /* +0x3F0 */
    bool m_bDisableAllIK; /* +0x3F1 */
    bool m_bEnableDynamicBound; /* +0x3F2 */
    TInteractiveAttachment(); // iinteractivemesh.cpp:1856
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:1861
    bool Init(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:2049
    void PreCache(IInteractiveMesh* pInteractiveMesh, bool bForceLoad); // iinteractivemesh.cpp:1977
    void ScriptBind(IInteractiveMesh* pInteractiveMesh, TScriptBindInstanceCounter* pBind, bool bForceLoad); // iinteractivemesh.cpp:2181
    void ClearFlags(); // iinteractivemesh.cpp:2232
}; // sizeof 0x400

struct TInteractiveMeshBound : public TInteractiveFeedback /* +0x10 */ {
    typedef TInteractiveFeedback Parent;
    TIDString m_idsStateName; /* +0x150 */
    TIDString m_idsAttachmentName; /* +0x15C */
    TBounds m_bound; /* +0x168 */
    TVector m_offset; /* +0x190 */
    TVector m_AttOffset; /* +0x1A0 */
    TQuat m_AttRot; /* +0x1B0 */
    physics::TRigidBody* m_pRigid; /* +0x1C0 */
    physics::TPhantom* m_pPhantom; /* +0x1C4 */
    IInteractiveMesh* m_pInteractiveMesh; /* +0x1C8 */
    TGMAttachment* m_pMeshAttachment; /* +0x1CC */
    TInteractiveAttachment* m_pInteractiveAttachment; /* +0x1D0 */
    bool m_bCanPlayerUse; /* +0x1D4 */
    bool m_bCanNPCUse; /* +0x1D5 */
    bool m_bEnableDynamicBound; /* +0x1D6 */
    bool m_bAutomaticInteraction; /* +0x1D7 */
    TIDString m_idsAlignmentMode; /* +0x1D8 */
    TInteractiveMeshBound(); // iinteractivemesh.cpp:3973
    virtual ~TInteractiveMeshBound(); // iinteractivemesh.cpp:3990
    TMatrix4 GetWorld(); // iinteractivemesh.cpp:3978
    virtual bool Init(TInteractiveAttachment* pInteractiveAttachment, TGMAttachment* pMeshAttachment, IInteractiveMesh* pInteractiveMesh, const TIDString& stateName, const TIDString& attName); // iinteractivemesh.cpp:3998
    virtual bool SlayEdInit(TInteractiveAttachment* pInteractiveAttachment, TMeshAttachmentInfo::TAttachment* pMeshAttachment, IInteractiveMesh* pInteractiveMesh, const TIDString& stateName, const TIDString& attName); // iinteractivemesh.cpp:4291
    virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:4337
    bool LoadHavokObjects(); // iinteractivemesh.cpp:4170
    bool UnloadHavokObjects(); // iinteractivemesh.cpp:4261
}; // sizeof 0x1F0

struct ICharacter;
namespace _UI { struct IUIManager; }

struct TInteractiveMeshInfo
{
	TArray<TInteractiveMeshEntry> m_dReady; /* +0x000 */
	TArray<TInteractiveMeshEntry> m_dUsable; /* +0x020 */
}; // sizeof 0x40

struct TInteractiveMeshXML
{
	TArray<TInteractiveMeshGroup> m_dMeshGroup; /* +0x000 */
	TInteractiveMeshXML(); // iinteractivemesh.cpp:3103
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:3107
}; // sizeof 0x20

struct TInteractiveMeshManager
{
	static TInteractiveMeshManager* s_pInstance;
	static TInteractiveMeshManager* GetSingleton(); // iinteractivemesh.cpp:3215
	TInteractiveMeshXML m_XML; /* +0x004 */
	TSList<int> m_dDisabledCharacters; /* +0x024 */
	TInteractiveMeshManager(); // iinteractivemesh.cpp:3119
	_UI::IUIManager* m_pGuiManager; /* +0x02C */
	TIDString m_idsText; /* +0x030 */
	int* m_pIndexText; /* +0x03C */
	virtual void TriggerText(const TIDString& textTag, int* pIndex, float delay, float time); // vtbl slot 0, iinteractivemesh.cpp:3242
	virtual void UntriggerText(bool bForce); // vtbl slot 1, iinteractivemesh.cpp:3281
	float m_textTimer; /* +0x040 */
	float m_delayText; /* +0x044 */
	void Tick(float elapsed); // iinteractivemesh.cpp:3223
	void Cleanup();
	void EnableCharacter(int CharID, bool bEnable); // iinteractivemesh.cpp:3298
	bool IsCharacterDisabled(int CharID); // iinteractivemesh.cpp:3323
	void GetCharacterIMSInfo(ICharacter* pCharacter, TInteractiveMeshInfo& info); // iinteractivemesh.cpp:3340
	TInteractiveMeshXML* GetMeshXML();
	TInteractiveMeshGroup* GetMeshGroup(const TIDString& meshName); // iinteractivemesh.cpp:3515
	TInteractiveMeshProfile* GetMeshProfile(const TIDString& meshName); // iinteractivemesh.cpp:3539
	TInteractiveMeshType* GetMeshType(TInteractiveMeshProfile* pProfile, TInteractiveMeshGroup* pGroup, const TIDString& typeName); // iinteractivemesh.cpp:3563
	TInteractiveMeshType* GetMeshType(const TIDString& meshName, const TIDString& typeName); // iinteractivemesh.cpp:3579
	TInteractiveMeshState* GetMeshState(TInteractiveMeshProfile* pProfile, TInteractiveMeshType* pType, const TIDString& stateName); // iinteractivemesh.cpp:3584
	TInteractiveMeshState* GetMeshState(const TIDString& meshName, const TIDString& typeName, const TIDString& stateName); // iinteractivemesh.cpp:3600
	TInteractiveAttachment* GetMeshAttachment(TInteractiveMeshProfile* pProfile, TInteractiveMeshState* pState, const TIDString& attachmentName); // iinteractivemesh.cpp:3605
	TInteractiveAttachment* GetMeshAttachment(const TIDString& meshName, const TIDString& typeName, const TIDString& stateName, const TIDString& attachmentName); // iinteractivemesh.cpp:3627
	TInteractiveMeshMount* GetMeshMount(TInteractiveMeshProfile* pProfile, TInteractiveMeshGroup* pGroup, const TIDString& mountName); // iinteractivemesh.cpp:3632
	TInteractiveMeshMount* GetMeshMount(const TIDString& meshName, const TIDString& mountName); // iinteractivemesh.cpp:3648
	void GenerateScriptBindInfoFile(); // iinteractivemesh.cpp:3698
}; // sizeof 0x48

#endif
