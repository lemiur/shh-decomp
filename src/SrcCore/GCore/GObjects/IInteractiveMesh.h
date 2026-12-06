#ifndef IINTERACTIVEMESH_H
#define IINTERACTIVEMESH_H

#include "StdDynArray.h"
#include "IMesh.h"
#include "../../GScriptCore/ScriptCharacter.h"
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
struct IInteractiveMeshTrigger;
struct TAI;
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
	TArray<TIDString> m_dStateNames; /* +0x000 */
	TArray<TIDString> m_dAttachmentNames; /* +0x020 */
	IInstancePtr<IObject> m_pObject; /* +0x040 */
	bool m_bUntrigger; /* +0x044 */
	bool m_bOnce; /* +0x045 */
	float m_percentage; /* +0x048 */
	TIDString m_idsStateName; /* +0x04C */
	TIDString m_idsAttachmentName; /* +0x058 */
	bool m_bTriggered; /* +0x064 */
	TInteractiveTriggerList(); // iinteractivemesh.cpp:4562
	void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:4568
	void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:4590
	bool SerializePersistentData(TArchive& aArchive); // iinteractivemesh.cpp:4650
}; // sizeof 0x68 (X360: 0x28)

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
void GetCharacterClasses(TArray<EAICharClass>& dCharacterClass, TArray<TString>& dCharacterClassNames);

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
    void Cleanup();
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
    void Cleanup();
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
    void Cleanup();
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
    void Cleanup();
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
    void Cleanup();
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
    void Cleanup();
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
    void Cleanup();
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
    void Cleanup();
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
    TArray<TIDString> m_dStateNames; /* +0x000 */
    TArray<TIDString> m_dAttachmentNames; /* +0x020 */
    TIDString m_idsStateName; /* +0x040 */
    TIDString m_idsAttachmentName; /* +0x04C */
    TInteractiveRequiredItem m_heldItem; /* +0x058 */
    TArray<TInteractiveRequiredItem> m_requiredInventoryItems; /* +0x0E0 */
    bool m_bAutoEquipNeededItem; /* +0x100 */
    bool m_bEquipLastHeldItem; /* +0x101 */
    bool m_bPackHeldItem; /* +0x102 */
    bool m_bOnlyGiveToPlayer; /* +0x103 */
    bool m_bOnlyGiveOnce; /* +0x104 */
    TArray<TInteractiveItem> m_dSucessItem; /* +0x108 */
    TArray<TInteractiveItem> m_dFailedItem; /* +0x128 */
    TInteractiveRequirements(); // iinteractivemesh.cpp:4440
    void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:4444
    void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:4471
    void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:4537
}; // sizeof 0x148 (X360: 0x108)

struct TInteractiveAttachmentOverrideFeedback : public TInteractiveFeedback /* +0x0 */ {
    typedef TInteractiveFeedback Parent;
    TArray<TIDString> m_dStateNames; /* +0x140 */
    TArray<TIDString> m_dAttachmentNames; /* +0x160 */
    TIDString m_idsStateName; /* +0x180 */
    TIDString m_idsAttachmentName; /* +0x18C */
    bool m_bOnTouchText; /* +0x198 */
    bool m_bOnTouchHasRequirementText; /* +0x199 */
    bool m_bOnTouchNotEquipedText; /* +0x19A */
    bool m_bOnTouchMissingRequirementText; /* +0x19B */
    bool m_bOnSuccessText; /* +0x19C */
    bool m_bOnFailedText; /* +0x19D */
    bool m_bOnFailedNotEquipedText; /* +0x19E */
    bool m_bOnFailedMissingRequirementText; /* +0x19F */
    TInteractiveAttachmentOverrideFeedback(); // iinteractivemesh.cpp:1627
    void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:1631
    void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:1676
}; // sizeof 0x1A0 (X360: 0x160)

struct TInteractiveAttachmentOverrideBound {
    TArray<TIDString> m_dStateNames; /* +0x000 */
    TArray<TIDString> m_dAttachmentNames; /* +0x020 */
    TArray<TIDString> m_dAlignmentModes; /* +0x040 */
    TIDString m_idsStateName; /* +0x060 */
    TIDString m_idsAttachmentName; /* +0x06C */
    bool m_bCanPlayerUse; /* +0x078 */
    bool m_bCanNPCUse; /* +0x079 */
    bool m_bAutomaticInteraction; /* +0x07A */
    bool m_bAlignment; /* +0x07B */
    TIDString m_idsAlignmentMode; /* +0x07C */
    bool m_bRadius; /* +0x088 */
    float m_radius; /* +0x08C */
    bool m_bWidth; /* +0x090 */
    float m_width; /* +0x094 */
    bool m_bLength; /* +0x098 */
    float m_length; /* +0x09C */
    bool m_bHeight; /* +0x0A0 */
    float m_height; /* +0x0A4 */
    bool m_bOffset; /* +0x0A8 */
    TVector m_offset; /* +0x0B0 */ // check alignment
    bool m_bDynamicBound; /* +0x0C0 */
    bool m_bEnableDynamicBound; /* +0x0C1 */
    TInteractiveAttachmentOverrideBound(); // iinteractivemesh.cpp:1480
    void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:1494
    void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:1537
}; // sizeof 0xD0 (X360: 0x70)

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
    TInteractiveMeshEntry() : m_pInteractiveMesh(0), m_pInteractiveBound(0) {} // iinteractivemesh.h:1356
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
    void Cleanup();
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

enum IMS_STATE {
    IMS_STATE_INACTIVE = 0,
    IMS_STATE_ACTIVE = 1,
    IMS_STATE_INTERACTING = 2,
    IMS_STATE_INTERRUPTING = 3,
    IMS_STATE_ATTEMPT_FAILED = 4,
    IMS_STATE_ATTEMPT_SUCCESS = 5,
    IMS_STATE_ATTEMPT_INTERRUPTED = 6,
    IMS_STATE_CHANGESTATE = 7,
    IMS_STATE_CHANGESTATE_SUCESSS = 8,
    IMS_STATE_AUTOMATIC_START = 9,
    IMS_STATE_INTERRUPTION_CHANGESTATE = 10,
    IMS_STATE_NUM = 11,
};

struct IInteractiveMesh : public IMesh
{
	INSTANCE_DECLARE(IInteractiveMesh, IMesh, true)

	// Editor fields used by the retail PC property lists. Their names describe their use.
	TArray<TIDString> m_dTypeNames; /* +0x390 */
	TArray<TIDString> m_dStateNames; /* +0x3B0 */
	TArray<TIDString> m_dAttachmentNames; /* +0x3D0 */
	TArray<TIDString> m_dAvailableProfileNames; /* +0x3F0 */
	bool m_bShowProxy; /* +0x410 */
	TMatrix4 m_lastWorld; /* +0x420 */
	TIDString m_idsType; /* +0x460 */
	TIDString m_idsState; /* +0x46C */
	float m_timeSinceLastUsed; /* +0x478 */
	bool m_bShouldAlwaysTick; /* +0x47C */
	int m_numTimesCanBeUsed; /* +0x480 */
	bool m_bCanPlayerUse; /* +0x484 */
	bool m_bCanNPCUse; /* +0x485 */
	TArray<TInteractiveRequirements *> m_dpRequirements; /* +0x488 */
	bool m_bCheckXMLRequirements; /* +0x4A8 */
	bool m_bHasRequirements; /* +0x4A9 */
	bool m_bShouldAttempt; /* +0x4AA */
	bool m_bHasRequiredItems; /* +0x4AB */
	bool m_bHasHeldRequirement; /* +0x4AC */
	int m_lastHeldItemID; /* +0x4B0 */
	int m_heldItemID; /* +0x4B4 */
	TInteractiveMeshGroup* m_pGroup; /* +0x4B8 */
	TInteractiveMeshProfile* m_pProfile; /* +0x4BC */
	TInteractiveMeshType* m_pType; /* +0x4C0 */
	TInteractiveMeshState* m_pState; /* +0x4C4 */
	TArray<TInteractivePlayState> m_dMeshStateSoundState; /* +0x4C8 */
	TArray<TInteractivePlayState> m_dAttachmentSoundState; /* +0x4E8 */
	TArray<TInteractivePlayState> m_dChangeStateSoundState; /* +0x508 */
	TArray<TInteractivePlayState> m_dMeshStateFXState; /* +0x528 */
	TArray<TInteractivePlayState> m_dAttachmentFXState; /* +0x548 */
	TArray<TInteractivePlayState> m_dChangeStateFXState; /* +0x568 */
	TArray<TInteractivePlayState> m_dMeshStateChunkState; /* +0x588 */
	TArray<TInteractivePlayState> m_dAttachmentChunkState; /* +0x5A8 */
	TArray<TInteractivePlayState> m_dChangeStateChunkState; /* +0x5C8 */
	TInteractiveMeshBound* m_pInteractiveMeshBound; /* +0x5E8 */
	TInteractiveAttachment* m_pInteractiveAttachment; /* +0x5EC */
	TInteractiveScriptOverride* m_pScriptOverride; /* +0x5F0 */
	TInteractiveChangeState* m_pChangeState; /* +0x5F4 */
	bool m_bHasAnim; /* +0x5F8 */
	TArray<TInteractiveStateBounds> m_dStateBounds; /* +0x5FC */
	TArray<TInteractiveRequirements> m_dRequirements; /* +0x61C */
	TArray<TInteractiveAttachmentOverrideBound> m_dAttachmentOverrideBound; /* +0x63C */
	TArray<TInteractiveAttachmentOverrideFeedback> m_dAttachmentOverrideFeedback; /* +0x65C */
	TArray<TIDString> m_dProfileName; /* +0x67C */
	TArray<TLinkedMeshMapEntry> m_dLinkedMeshMap; /* +0x69C */
	TArray<TInternalLinkedMesh> m_dInternalLinkedMesh; /* +0x6BC */
	TArray<TArray<TInteractivePlayState> > m_ddLinkedMeshSoundState; /* +0x6DC */
	TArray<TArray<TInteractivePlayState> > m_ddLinkedMeshFXState; /* +0x6FC */
	TArray<TArray<TInteractivePlayState> > m_ddLinkedMeshChunkState; /* +0x71C */
	bool m_bForceAllTypeAssetLoad; /* +0x73C */
	bool m_bHasBeenUsed; /* +0x73D */
	bool m_bIsInSequence; /* +0x73E */
	int m_imsState; /* +0x740 */
	int m_imsStateOnDeactivate; /* +0x744 */
	TGMAttachment* m_pMeshAttachment; /* +0x748 */
	int m_characterID; /* +0x74C */
	scripting::TSequence* m_pSequence; /* +0x750 */
	TMatrix4 m_targetMatrix; /* +0x760 */
	TIDString m_automaticStartAttachment; /* +0x7A0 */
	bool m_bTriggerMeshOnly; /* +0x7AC */
	bool m_bSyncToCharacter; /* +0x7AD */
	bool m_bLoopIfNotSynced; /* +0x7AE */
	bool m_bPlayBackward; /* +0x7AF */
	float m_objectAnimLength; /* +0x7B0 */
	float m_objectAnimTime; /* +0x7B4 */
	float m_characterAnimTime; /* +0x7B8 */
	float m_tweenTicks; /* +0x7BC */
	float m_animationTween; /* +0x7C0 */
	float m_animationSpeed; /* +0x7C4 */
	int m_interruptionMode; /* +0x7C8 */
	bool m_bHasBeenInterrupted; /* +0x7CC */
	enum { MAX_UV_CHANNELS = 8 };
	TVector2 m_UVS[MAX_UV_CHANNELS]; /* +0x7D0 */
	TVector2 m_UVRates[MAX_UV_CHANNELS]; /* +0x810 */
	IInstancePtr<IInteractiveMeshTrigger> m_pNextIMS; /* +0x850 */
	TArray<TInteractiveTriggerList> m_dTriggerOnStartState; /* +0x854 */
	TArray<TInteractiveTriggerList> m_dTriggerOnEndState; /* +0x874 */
	TArray<TInteractiveTriggerList> m_dTriggerOnStart; /* +0x894 */
	TArray<TInteractiveTriggerList> m_dTriggerOnSucessfulStart; /* +0x8B4 */
	TArray<TInteractiveTriggerList> m_dTriggerOnFailedStart; /* +0x8D4 */
	TArray<TInteractiveTriggerList> m_dTriggerOnFinish; /* +0x8F4 */
	TArray<TInteractiveTriggerList> m_dTriggerOnSucessfulFinish; /* +0x914 */
	TArray<TInteractiveTriggerList> m_dTriggerOnFailedFinish; /* +0x934 */
	TArray<TInteractiveTriggerList> m_dTriggerOnInterruption; /* +0x954 */
	TArray<TInteractiveTriggerList> m_dTriggerOnInterruptionFinish; /* +0x974 */
	TArray<TInteractiveTriggerList> m_dTriggerOnObjectPercentage; /* +0x994 */
	TArray<TInteractiveTriggerList> m_dTriggerOnCharacterPercentage; /* +0x9B4 */
	bool m_bSuspendAllTriggers; /* +0x9D4 */
	IInteractiveMesh(); // iinteractivemesh.cpp:4711
	virtual ~IInteractiveMesh(); // override, iinteractivemesh.cpp:4723
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, iinteractivemesh.cpp:11672
	virtual void SlayEd_Init(); // iinteractivemesh.cpp:5466
	virtual void PreCache(); // override, iinteractivemesh.cpp:4759
	virtual bool Init(); // override, iinteractivemesh.cpp:4784
	virtual void InitInLevel(); // override, iinteractivemesh.cpp:4884
	virtual void InitBounds(); // override, iinteractivemesh.cpp:4727
	virtual void Tick(const TGTickParams& params); // override, iinteractivemesh.cpp:8733
	virtual void RenderSetup(const TGTickParams& params); // override, iinteractivemesh.cpp:8803
	virtual void Prop_Serialize(); // override, iinteractivemesh.cpp:6318
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:6099
	virtual const char* SlayEd_QueryDrawSpriteID(); // iinteractivemesh.cpp:6198
	virtual int SlayEd_Tick(float fElapsed); // iinteractivemesh.cpp:6203
	virtual void Trigger(); // override, iinteractivemesh.cpp:6217
	virtual void Ghost(); // override, iinteractivemesh.cpp:6248
	virtual void UnGhost(); // override, iinteractivemesh.cpp:6255
	virtual void Event_Touch(const TEventParams_Touch& params); // override, iinteractivemesh.cpp:4752
	static void StreamGroupLoadCallback(int groupIndex, void* pData); // iinteractivemesh.cpp:4147
	virtual void Serialize(TArchive& aArchive); // override, iinteractivemesh.cpp:12319
	void ScriptBind(TScriptBindInstanceCounter* pBind); // iinteractivemesh.cpp:12282
	void TickState(float elapsed); // iinteractivemesh.cpp:9473
	void ResetMesh(); // iinteractivemesh.cpp:5780
	bool SetState(const TIDString& stateName, bool bSendTriggers, bool bSurpressSoundsFXChunks); // iinteractivemesh.cpp:5966
	void ResetState(); // iinteractivemesh.cpp:6378
	bool ReadyToUse(ICharacter* pChar, bool& bAutoStarting, bool& bAlign, float& HorizontalDist, float& Angle, scripting::TScriptCharacter::ReplicatedControls& Controls, bool& bHasReq, bool& bHasFailSequence, float FullSpeedDist, float FullSpeedAngle); // iinteractivemesh.cpp:6388
	void NotifyCharacterTrans(const char* SequenceName); // iinteractivemesh.cpp:9567
	void Finish(); // iinteractivemesh.cpp:9580
	void Activate(); // iinteractivemesh.cpp:6290
	void Deactivate(); // iinteractivemesh.cpp:6304
	bool LoadHavokObjects(); // iinteractivemesh.cpp:6262
	bool UnloadHavokObjects(); // iinteractivemesh.cpp:6276
	void CreateSlayEdBounds(); // iinteractivemesh.cpp:5482
	void CreateBounds(); // iinteractivemesh.cpp:5575
	void CalculateAlignmentMatrix(TIDString& AlignmentMode); // iinteractivemesh.cpp:7759
	void CheckChangeStates(float elapsed); // iinteractivemesh.cpp:7898
	void ChangeState(float elapsed); // iinteractivemesh.cpp:8568
	void FinishChangeState(); // iinteractivemesh.cpp:8640
	void InterruptionChangeState(float elapsed); // iinteractivemesh.cpp:8265
	void Active(float elapsed); // iinteractivemesh.cpp:8686
	bool StartInteraction(int CharacterID, int boundRepId, int StateIndex, int BoundIndex, bool bSurpressStartInteractionTriggers, bool bSurpressSoundsFXChunks); // iinteractivemesh.cpp:7400
	bool AutomaticStartInteraction(bool bSurpressStartInteractionTriggers, bool bSurpressSoundsFXChunks); // iinteractivemesh.cpp:7187
	bool IsRequirementsSatisfied(); // iinteractivemesh.cpp:6696
	void HandleRequirements(); // iinteractivemesh.cpp:11056
	void HandleSuccessRequirements(); // iinteractivemesh.cpp:11067
	void HandleFailedRequirements(); // iinteractivemesh.cpp:11304
	void Interaction(float elapsed); // iinteractivemesh.cpp:10446
	void Interruption(float elapsed); // iinteractivemesh.cpp:10844
	void FinishFailed(); // iinteractivemesh.cpp:11177
	void FinishSuccess(); // iinteractivemesh.cpp:10941
	void FinishInterrupted(); // iinteractivemesh.cpp:11415
	bool OffsetMatrixFromMount(TInteractiveMeshMount* pMeshMount, TMatrix4& mountTM); // iinteractivemesh.cpp:5313
	bool GetMount(const TIDString& MountName, TMatrix4& mat); // iinteractivemesh.cpp:5327
	void SnapLinkedMeshes(bool bJustContinous); // iinteractivemesh.cpp:5408
	void ActivatePhysics(bool bEnable); // iinteractivemesh.cpp:5430
	bool TickLinkedMeshes(float elapsed); // iinteractivemesh.cpp:7806
	void SetInterruptionMode(int mode); // iinteractivemesh.cpp:9562
	void Interrupt(); // iinteractivemesh.cpp:9536
	void Interrupt(int mode); // iinteractivemesh.cpp:9530
	int GetIMSState();
	void SetScrollingUVRate(float xRate, float yRate, int channel); // iinteractivemesh.cpp:4875
	void SetScrollingUV(float x, float y, int channel); // iinteractivemesh.cpp:4866
	void StopAllScrollingUVs(); // iinteractivemesh.cpp:4848
	void ResetAllUVs(); // iinteractivemesh.cpp:4857
	void CheckMeshStateSounds(); // iinteractivemesh.cpp:9599
	void CheckAttachmentSounds(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:9786
	void CheckLinkedMeshSounds(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:9730
	void CheckChangeStateSounds(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:9659
	void StopStateSounds(); // iinteractivemesh.cpp:9585
	void StopAttachmentSounds(); // iinteractivemesh.cpp:9652
	void StopLinkedMeshSounds(); // iinteractivemesh.cpp:9712
	void StopChangeStateSounds(); // iinteractivemesh.cpp:9592
	void StopAllSounds(); // iinteractivemesh.cpp:9722
	void CheckMeshStateFX(); // iinteractivemesh.cpp:9868
	void CheckAttachmentFX(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:10054
	void CheckLinkedMeshFX(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:9988
	void CheckChangeStateFX(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:9915
	void StopStateFX(); // iinteractivemesh.cpp:9848
	void StopAttachmentFX(); // iinteractivemesh.cpp:9905
	void StopLinkedMeshFX(); // iinteractivemesh.cpp:9963
	void StopChangeStateFX(); // iinteractivemesh.cpp:9858
	void StopAllFX(); // iinteractivemesh.cpp:9976
	void SetupChunk(TInteractivePlayState& ChunkState); // iinteractivemesh.cpp:10150
	void CheckMeshStateChunks(); // iinteractivemesh.cpp:10208
	void CheckAttachmentChunks(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:10354
	void CheckLinkedMeshChunks(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:10313
	void CheckChangeStateChunks(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:10247
	void StopStateChunks(); // iinteractivemesh.cpp:10124
	void StopAttachmentChunks(); // iinteractivemesh.cpp:10234
	void StopLinkedMeshChunks(); // iinteractivemesh.cpp:10285
	void StopChangeStateChunks(); // iinteractivemesh.cpp:10137
	void StopAllChunks(); // iinteractivemesh.cpp:10301
	void CheckAttachmentModifyMesh(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:10413
	void CheckLinkedMeshModifyMesh(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:9777
	void CheckChangeStateModifyMesh(float BeginingFrame, float Endframe); // iinteractivemesh.cpp:9701
	void UnsetTriggerList(TArray<TInteractiveTriggerList>& dList); // iinteractivemesh.cpp:7154
	void ResetTriggerList(TArray<TInteractiveTriggerList>& dList); // iinteractivemesh.cpp:7160
	void ActivateTriggerList(TArray<TInteractiveTriggerList>& dList, float percentage); // iinteractivemesh.cpp:7166
	const TInteractiveMeshNPCSettings& GetNPCSettings() const; // iinteractivemesh.cpp:11852
	void UpdateNavmeshState(bool bFirstInit); // iinteractivemesh.cpp:11857
	void DisableStateBounds(); // iinteractivemesh.cpp:5874
	bool EnableCurrentStateBounds(); // iinteractivemesh.cpp:5887
	int GetStateBoundIndex(const TIDString& stateName); // iinteractivemesh.cpp:5902
	void SyncLinkedMeshes(float elapsed); // iinteractivemesh.cpp:8088
	void SetAnimation(TResource<HavokAnimationAPI::THavokAnimData>, bool, int, int, int, float, float, bool, bool); // iinteractivemesh.cpp:5912
	void SetAnimation(TIDString, bool, int, int, int, float, float, bool, bool); // iinteractivemesh.cpp:5950
	void SetInteraction(ICharacter* pCharacter, TIDString& CharacterSequence, float tween, float skip, float animationTime, float animationSpeed, float animationTween, TResource<HavokAnimationAPI::THavokAnimData>, bool, int, int, int, bool, bool, TArray<TInteractiveSound>&, TArray<TInteractiveFX>&, TArray<TInteractiveChunk>&, TArray<TInteractiveLinkedMesh>&, bool, bool, bool); // iinteractivemesh.cpp:7230
	void SetNullInteraction(ICharacter* pCharacter); // iinteractivemesh.cpp:7380
	bool IsProfile(TIDString); // iinteractivemesh.cpp:5670
	bool IsProfile(TArray<TIDString>& dProfileName); // iinteractivemesh.cpp:5680
	bool CanNPCCurrentlyUseIMS(TAI* pAI); // iinteractivemesh.cpp:5695
	virtual bool SerializePersistentData(TArchive& aArchive); // override, iinteractivemesh.cpp:5727
	static bool IsPlayerInInteractiveMesh(); // iinteractivemesh.cpp:5770
}; // sizeof 0x9E0 (X360: 0x900)

struct IInteractiveMeshTrigger : public IEntity
{
	INSTANCE_DECLARE(IInteractiveMeshTrigger, IEntity, true)

	// Editor fields used by the retail PC property lists. Their names describe their use.
	TArray<TIDString> m_dTypeNames; /* +0x220 */
	TArray<TIDString> m_dStateNames; /* +0x240 */
	TArray<TIDString> m_dAttachmentNames; /* +0x260 */
	IInstancePtr<IInteractiveMesh> m_pIMS; /* +0x280 */
	bool m_bActivateObject; /* +0x284 */
	bool m_bDeactivateObject; /* +0x285 */
	bool m_bActivatePhysics; /* +0x286 */
	bool m_bDeactivatePhysics; /* +0x287 */
	bool m_bAllowPlayerUse; /* +0x288 */
	bool m_bDisallowPlayerUse; /* +0x289 */
	bool m_bAllowNPCUse; /* +0x28A */
	bool m_bDisallowNPCUse; /* +0x28B */
	bool m_bInterrupt; /* +0x28C */
	bool m_bTriggerMeshOnly; /* +0x28D */
	TIDString m_idsChangeType; /* +0x290 */
	TIDString m_idsChangeState; /* +0x29C */
	IInstancePtr<ICharacter> m_pChar; /* +0x2A8 */
	TIDString m_idsAttachmentName; /* +0x2AC */
	IInteractiveMeshTrigger(); // iinteractivemesh.cpp:11968
	virtual void Trigger(); // override, iinteractivemesh.cpp:12205
	virtual void ScriptBind(); // iinteractivemesh.cpp:12330
	virtual void Prop_Serialize(); // override, iinteractivemesh.cpp:11974
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:12021
	virtual const char* SlayEd_QueryDrawSpriteID(); // iinteractivemesh.cpp:12138
	virtual void PreCache(); // override, iinteractivemesh.cpp:12143
	virtual bool Init(); // override, iinteractivemesh.cpp:12164
	virtual void InitInLevel(); // override, iinteractivemesh.cpp:12171
}; // sizeof 0x2C0 (X360: 0x250)

#include "../../GScriptCore/ScriptBind.h"

struct TInteractiveMeshBindSystem
{
	TScriptBindList m_BindList;

	void XML_Serialize(TXMLPropertyFormatter& f);
};


#include "TInstRenderData.h"

struct TInstRenderDataAttachmentHandler : public TInstRenderDataHandler
{
	TInstRenderDataAttachmentHandler();
	TInstRenderDataAttachmentHandler(TInteractiveMeshBound* pBound);

	TInteractiveMeshBound* m_pBound;
};

#endif
