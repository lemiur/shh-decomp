#ifndef IANIMATEDMESH_H
#define IANIMATEDMESH_H

#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "IMesh.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TString;
struct TMesh_HitReaction {
	TMesh_HitReaction(); // ianimatedmesh.cpp:872
	void Prop_Serialize(TScriptDef* pScriptDef); // ianimatedmesh.cpp:877
	TString m_ObjectName; /* +0x000 */
	TString m_SequenceName; /* +0x004 */
	TString m_CharacterSequence; /* +0x008 */
	bool m_bRemoveWhenPlayed; /* +0x00C */
}; // sizeof 0x10
struct TMatrix4;
struct TInstRenderData;
struct TArchive;
struct TGTickParams;
struct TGTargetProspect;
struct IObject;
struct TGTargeterTransform;
struct TWatchText;
struct TVector;
struct TTriggerMessage;
struct IStreamedCinematicManager;
struct TEventParams_TakeDamage;
struct TEventParams_Die;
struct TGameFacialAnimation;

struct IAnimatedMesh;
namespace HavokAnimationAPI { struct THavokAnimData; }
struct TMesh_SequenceManager;

struct TMesh_Sequence {
	TString m_SequenceName; /* +0x000 */
	TString m_NextSequenceName; /* +0x004 */
	TString m_AnimationName; /* +0x008 */
	int m_Tween; /* +0x00C */
	int m_Skip; /* +0x010 */
	int m_LoopAmount; /* +0x014 */
	int m_LoopCounter; /* +0x018 */
	int m_AnimationIndex; /* +0x01C */
	float m_AnimationTime; /* +0x020 */
	float m_AnimationTween; /* +0x024 */
	float m_AnimationLength; /* +0x028 */
	float m_Speed; /* +0x02C */
	TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x030 */
	TMesh_SequenceManager* m_pManager; /* +0x034 */
	IInstancePtr<IObject> m_pTriggerOnStart; /* +0x038 */
	IInstancePtr<IObject> m_pTriggerOnLoop; /* +0x03C */
	IInstancePtr<IObject> m_pTriggerOnStartOnce; /* +0x040 */
	IInstancePtr<IObject> m_pTriggerOnLoopOnce; /* +0x044 */
	bool m_RandomStartFrame; /* +0x048 */
	TMesh_Sequence(); // ianimatedmesh.cpp:489
	void Prop_Serialize(TScriptDef* pScriptDef); // ianimatedmesh.cpp:496
	void SerializePersistentData(TArchive& archive); // ianimatedmesh.cpp:533
	void PreCache(); // ianimatedmesh.cpp:571
	void Init(TMesh_SequenceManager* pManager); // ianimatedmesh.cpp:579
	void OnStart(); // ianimatedmesh.cpp:541
	void OnLoop(); // ianimatedmesh.cpp:556
}; // sizeof 0x4C

struct TMesh_SequenceManager {
	IAnimatedMesh* m_pOwner; /* +0x000 */
	TArray<TMesh_Sequence> m_dSequences; /* +0x004 */
	TGMMesh* m_pMesh; /* +0x024 */
	TString m_FirstSequenceName; /* +0x028 */
	int m_CurrentSequenceIndex; /* +0x02C */
	bool m_IsAnimating; /* +0x030 */
	bool m_StartAnimating; /* +0x031 */
	TMesh_SequenceManager(); // ianimatedmesh.cpp:607
	void PreCache(); // ianimatedmesh.cpp:646
	void SerializePersistentData(TArchive& archive); // ianimatedmesh.cpp:632
	void Init(IAnimatedMesh* pOwner, TGMMesh* pMesh); // ianimatedmesh.cpp:657
	void Prop_Serialize(TScriptDef* pScriptDef); // ianimatedmesh.cpp:615
	void Tick(float elapsed); // ianimatedmesh.cpp:705
	void Trans(const TString& sequenceName, int tween, int skip, float tweenAnimSpeed, bool allowTransToSelf); // ianimatedmesh.cpp:776
	void StartAnimation(); // ianimatedmesh.cpp:818
	void StopAnimation(); // ianimatedmesh.cpp:833
	void GetSequenceNames(TArray<TString>& dSequenceNameList); // ianimatedmesh.cpp:840
	void InitStartingPosition(); // ianimatedmesh.cpp:685
	int GetIndexOfSequence(const TString& sequenceName); // ianimatedmesh.cpp:851
	const TMesh_Sequence& GetCurrentSequence() const { return m_dSequences[m_CurrentSequenceIndex]; } // ianimatedmesh.h:99
};

struct IAnimatedMesh : public IMesh
{
	INSTANCE_DECLARE(IAnimatedMesh, IMesh, true) // FUNCTION: SHH 0x102b0af0
	static TArray<TString> m_dSequenceList;
protected:
	TArray<TMesh_HitReaction> m_dHitReactions;
	TMesh_SequenceManager m_SequenceManager;
	bool m_bTickSkelWhenOutOfFrustrum;
	bool m_bTickSkelWhenOutOfDistance;
	float m_fAnimationLimitDistance;
	bool m_bForceCollisionToUpdate;
	void PlaySequence(const TString& sequenceName); // ianimatedmesh.cpp:371
	void RefreshSequenceList(); // ianimatedmesh.cpp:64
public:
	IAnimatedMesh(); // ianimatedmesh.cpp:41
	virtual ~IAnimatedMesh(); // override, ianimatedmesh.cpp:59
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies); // override, ianimatedmesh.cpp:256
	virtual bool SlayEd_CanBeStreamed() { return true; } // FUNCTION: SHH 0x102b0a10
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // ianimatedmesh.cpp:73
	virtual void Prop_Serialize(); // override, ianimatedmesh.cpp:82
	virtual bool SerializePersistentData(TArchive& aArchive); // override, ianimatedmesh.cpp:112
	virtual void PreCache(); // override, ianimatedmesh.cpp:124
	virtual bool Init(); // override, ianimatedmesh.cpp:134
	virtual void InitInLevel(); // override, ianimatedmesh.cpp:169
	virtual void PostLoadMesh(); // override, ianimatedmesh.cpp:193
	virtual void InitBounds(); // override, ianimatedmesh.cpp:202
	virtual void Tick(const TGTickParams& params); // override, ianimatedmesh.cpp:218
	virtual void Trigger(); // override, ianimatedmesh.cpp:267
	virtual void UnTrigger(); // override, ianimatedmesh.cpp:275
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform); // vtbl slot 152, ianimatedmesh.cpp:283
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, ianimatedmesh.cpp:309
	virtual void ReceiveMessage(TTriggerMessage* pMessage); // override, ianimatedmesh.cpp:342
	virtual void QueryMessages(TArray<TString>& dMessageList); // override, ianimatedmesh.cpp:365
	virtual void Event_CineStart(IStreamedCinematicManager* pStrmCinMgr); // override, ianimatedmesh.cpp:431
	virtual void Event_CineEnd(); // override, ianimatedmesh.cpp:437
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // override, ianimatedmesh.cpp:385
	virtual void Event_Die(TEventParams_Die& params); // override, ianimatedmesh.cpp:426
	TMesh_SequenceManager& GetSequenceManager(); // ianimatedmesh.h:177
	TGameFacialAnimation* GetFA(); // ianimatedmesh.cpp:292
private:
	float GetRadius(); // ianimatedmesh.cpp:181
	void RemoveHighlight(); // ianimatedmesh.cpp:442

};

#endif
