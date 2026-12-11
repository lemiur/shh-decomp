#ifndef IOBJECT_H
#define IOBJECT_H

#include "IInstance.h"
#include "GOTypes.h"
#include "ObjectSleepMode.h"
#include "../IInstancePtr.hpp"
#include "ILightEffectsManager.h"
#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdColor.h"
#include "../../../Slayer/Standard/StdSimple.h"
#include "../../../Slayer/Standard/StdMathMatrix.h"

struct IObject;
struct IStreamGroup;
struct IEnabler;
struct TWatchText;
struct hkpRootCdPoint;
template <class T> class hkArray;

struct TTypeInfoPrim;
struct TScriptDef;
struct TBindSectorChild
{
	TArray<IObject*> dChild;
};
struct TObjectTickData
{
	TObjectTickData();

	TVector m_instantaniousVelocity;
	TVector m_averagevelocity;
	TVector m_oldLocation;
};
struct TCinematics;
struct TNavMeshOccupier;
struct TNMFaceLocater;
namespace physics { struct TObjectInterface; }
struct TTriggerMessage;
struct TGTickParams;
struct TDebugDrawOptions;
struct TGMMeshSpec;
struct TGMMesh;
struct TMatrix4x4;
struct TGTargetProspect;
struct TGTargeterTransform;
struct ICharacter;
struct TBoundBox;
struct TEventParams_HearNoise;
struct TEventParams_TakeDamage;
struct TEventParams_InitiateDeath;
struct TEventParams_Die;
struct TEventParams_Timer;
struct TEventParams_GainParent;
struct TEventParams_LoseParent;
struct TEventParams_GainChild;
struct TEventParams_LoseChild;
namespace ChunkSystem { struct TChunk; }
struct ISectorInfo;
struct TEventParams_PostPhysics;
struct IStreamedCinematicManager;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TEventParams_Touch;
struct TEventParams_UnTouch;
struct hkpSimplexSolverInput;
struct hkpCharacterObjectInteractionEvent;
struct hkpCharacterObjectInteractionResult;
struct TIDString;
struct TGMAttachment;
struct TCinematic;
namespace InstanceTemplates { struct TXMLPropertyTemplate; }
struct TSequenceUsageTracker;
struct TArchive;
struct TIDLinkHash;
struct GSound;
struct TRndLight;
struct TOverlapData {
	int myBoundIndex; /* +0x000 */
	int otherBoundIndex; /* +0x004 */
	int objectId; /* +0x008 */
	bool operator==(const TOverlapData& other) const { return myBoundIndex == other.myBoundIndex && otherBoundIndex == other.otherBoundIndex && objectId == other.objectId; } // iobject.h:133
}; // sizeof 0xC

// The value of IObject::spawnCategory for an instance placed in the map; the name is in an assert's text
// (IEnabler.cpp), the other values are not recorded.
#define SPAWNCATEGORY_STATIC 2

struct IObject : public IInstance /* +0x0 */ {
	INSTANCE_DECLARE(IObject, IInstance, false)
	// Offsets in the comments are the X360 ones. On PC IInstance is 0x10 larger and m_editorScale adds 4, so the
	// members from strUnit on sit 0x14 higher (0x10 from m_matrix on, where the alignment absorbs the 4).
	char* m_pInitFailMessage; /* +0x024 */
	float m_editorScale; /* PC only, +0x038: Prop_Serialize's "Editor scale" */
	TString strUnit; /* +0x028 */
	TRGBA m_ambient; /* +0x02C */
	TArray<IInstancePtr<IObject> > m_dLinkedFadingObjects; /* +0x03C */
	float m_fadeOpacity; /* +0x05C */
	int m_LogCount; /* +0x060 */
	int m_WarningCount; /* +0x064 */
	IObject* m_pObjectPrev; /* +0x068 */
	IObject* m_pObjectNext; /* +0x06C */
	TDListFields m_lPrioritized_Tick; /* +0x070 */
	TDListFields m_lInSector; /* +0x07C */
	IInstancePtr<IObject> m_tieToSector; /* +0x088 */
	IInstancePtr<ISectorInfo> m_pTieToSector_Secondary; /* +0x08C */
	IInstancePtr<IStreamGroup> m_tieToStreamGroup; /* +0x090 */
	TBindSectorChild* m_bindSector; /* +0x094 */
	TSleepMode m_sleepData; /* +0x098 */
	float m_scaleGravity; /* +0x09C */
	TObjectTickData* m_pObjectTickData; /* +0x0A0 */
	TCinematics* m_pCinematics; /* +0x0A4 */
	IInstancePtr<IObject> m_pTriggerWhenDead; /* +0x0A8 */
	IInstancePtr<IEnabler> m_pEnabler; /* +0x0AC */
	unsigned int m_triggerFlags; /* +0x0B0 */
	TString m_strTargetCinematicSequence; /* +0x0B4 */
	const char* m_pClassSpawnedBy; /* +0x0B8 */
	TOwnership m_ownership; /* +0x0BC */
	TArray<IInstancePtr<IObject> > m_dPassthroughTrigger; /* +0x0C8 */
	TArray<TOverlapData> m_dTouching; /* +0x0E8 */
	IInstancePtr<IObject> m_pPreviousTrigger; /* +0x108 */
	TString m_DialogueTag; /* +0x10C */
	TString m_SpeakerTag; /* +0x110 */
	TArray<TLightEffectInfo> m_dLightEffects; /* +0x114 */
	bool m_bDisallowBlocking; /* +0x134 */
	TNavMeshOccupier* m_pNavMeshBlocker; /* +0x138 */
	const TNMFaceLocater& GetNearestFace(); // iobject.h:233
protected:
	void SetupNavMeshOccupier(); // iobject.cpp:399
public:
	static int GetStreamGroupIndexForObject(IObject* pObject); // iobject.cpp:3090
	short m_renderInSector; /* +0x13C */
	bool m_initialized; /* +0x13E */
	unsigned char spawnCategory; /* +0x13F */
	unsigned char managerSortOrder; /* +0x140 */
	unsigned char m_timerGroup; /* +0x141 */
	unsigned char m_renderClassify; /* +0x142 */
	signed char m_nInputID; /* +0x143 */
	int m_assignedToStreamGroup; /* +0x144 */
	bool m_sectorLocked; /* +0x148 */
	bool unk15D; /* PC only, +0x15D: from m_bCanSleep to m_WasTickingWhenDisabled the PC members sit 0x15 higher */
	bool m_bCanSleep; /* +0x149 */
	bool m_bTransformCinematics; /* +0x14A */
	bool m_bCinematicTriggerRelative; /* +0x14B */
	bool m_enableGravity; /* +0x14C */
	bool m_beingMovedByParent; /* +0x14D */
	bool m_canDeleteIfStatic; /* +0x14E */
	bool m_fTickDuringStreamedCinematic; /* +0x14F */
	bool m_fTeleportedDuringCinematic; /* +0x150 */
	bool m_isDeathInitiated; /* +0x151 */
	bool m_useTickVelocities; /* +0x152 */
	bool m_dontAssignToStreamGroup; /* +0x153 */
	bool m_dontManageIfReferenced; /* +0x154 */
	bool m_WasTickingWhenDisabled; /* +0x155 */
	TGHealth m_health; /* +0x158 */
	physics::TObjectInterface* m_physicsRep; /* +0x168 */
protected:
	int m_DEBUG_TriggerFilter; /* +0x16C */
private:
	friend struct TManager_Object; friend struct physics::TObjectInterface;
	IInstancePtr<IObject> m_pParent; /* +0x170 */
	TArray<IInstancePtr<IObject> > m_dChildren; /* +0x174 */
	TMatrix4* m_pMatrixRelativeToParent; /* +0x194 */
	TMatrix4 m_matrix; /* +0x1A0 */
	float m_objectScale; /* +0x1E0 */
	unsigned int managerFlags_Registered; /* +0x1E4 */
	CINESTATE m_nCineState; /* +0x1E8 */
	TVector m_velocity; /* +0x1F0 */
	bool m_registeredWithObjectManager; /* +0x200 */
	unsigned char m_disabled; /* +0x201 */
	bool m_WasTickingBeforeCinematic; /* +0x202 */
	bool m_ghosted; /* +0x203 */
	bool m_fPlayingCinematic; /* +0x204 */
	bool m_waitingForDeletion; /* +0x205 */
	bool m_tickDisabled; /* +0x206 */
public: friend struct TGO;
	void Set_FadeOpacity(float opacity, TArray<IObject *>* pdLinkedObjects); // iobject.cpp:298
	float Get_FadeOpacity(); // iobject.h:317
	bool IsLinkedToFadingObjects() const;
	const TVector& GetVelocity() const { return m_velocity; } // iobject.h:320
	void SetVelocity(const TVector& incoming); // iobject.cpp:2462
	void AddVelocity(const TVector& incoming) { SetVelocity(m_velocity + incoming); } // iobject.h:322 // FUNCTION: SHH 0x1053c300
	void NormalizeVelocity(float);
	void SetVelocityZero() { SetVelocity(TVector(0.0f, 0.0f, 0.0f)); } // iobject.h:324
	void SetVelocityX(float);
	void SetVelocityY(float);
	void SetVelocityZ(float);
	virtual float QueryRenderAlpha(bool applyNearFade); // vtbl slot 43, iobject.cpp:1028
	float CinematicsAlpha(); // iobject.cpp:1046
	bool HasBeenTriggered() const;
	virtual void Trigger(); // vtbl slot 44, iobject.cpp:1071
	virtual void UnTrigger(); // vtbl slot 45, iobject.cpp:1075
	virtual void CinematicsTrigger(const TString& strSequence, bool bRelative, CINESTATE eCineState); // vtbl slot 46, iobject.cpp:1187
	virtual void Ghost(); // vtbl slot 47, iobject.cpp:1210
	virtual void UnGhost(); // vtbl slot 48, iobject.cpp:1233
	virtual void Event_Sleep() {} // vtbl slot 49, iobject.h:337 // FUNCTION: SHH 0x10113180
	virtual void Event_Wake() {} // vtbl slot 50, iobject.h:338 // FUNCTION: SHH 0x10113190
	bool Ghosted() const { return m_ghosted; } // iobject.h:339
	unsigned char Disabled() const { return m_disabled; } // iobject.h:340
	bool WaitingForDeletion() { return m_waitingForDeletion; } // iobject.h:341
	bool PlayingCinematic() const { return m_fPlayingCinematic; } // iobject.h:342
	bool IsPlayingCinematic() const; // iobject.h:343
	void SetPlayingCinematic(bool status); // iobject.cpp:2862
	void SetWaitingForDeletion(); // iobject.cpp:2867
	void SetDisabled(unsigned char state); // iobject.cpp:2872
	static bool GlobalSendTrigger(IObject* pObject, bool unTrigger, IObject* pFrom, bool _bCinematicsTrigger, const TString* pCinematicName, bool bRelative); // iobject.cpp:1262
	virtual bool SendTrigger(IObject* pObject, bool unTrigger); // vtbl slot 51, iobject.cpp:1491
	virtual void ReceiveMessage(TTriggerMessage* pMessage) {} // vtbl slot 52, iobject.h:350 // FUNCTION: SHH 0x101131a0
	virtual void QueryMessages(TArray<TString>& dMessageList) {} // vtbl slot 53, iobject.h:351 // FUNCTION: SHH 0x101131b0
	virtual void InstantKill(IObject* pKilledBy); // vtbl slot 54, iobject.cpp:1524
	bool EnablerEnabled() const; // iobject.cpp:1499
	virtual bool Sleep_AttemptToSleep(); // vtbl slot 55, iobject.cpp:1528
	void Sleep_Allow(bool status); // iobject.cpp:1532
	void Sleep_Set(bool state); // iobject.cpp:1543
	virtual bool Cine_IsEventTypeSupported(int nType); // vtbl slot 56, iobject.cpp:1554
	bool Cine_Select(int nIndex); // iobject.cpp:1583
	bool Cine_Select(const TString& desc); // iobject.cpp:1571
	virtual void Cine_ResetTime(); // vtbl slot 57, iobject.cpp:1600
	virtual void Cine_CalculateDeltaMatrix(TMatrix4* pDeltaMatrix, float fElapsed); // vtbl slot 58, iobject.cpp:1609
	virtual void Cine_Tick(float fElapsed); // vtbl slot 59, iobject.cpp:1624
	virtual bool Cine_IsPlaying(); // vtbl slot 60, iobject.cpp:1752
	virtual bool Cine_IsOnSpline(); // vtbl slot 61, iobject.cpp:1757
	CINESTATE Cine_GetState(); // iobject.h:371
	virtual CINESTATE Cine_Play(CINESTATE nNewState, bool bRelative); // vtbl slot 62, iobject.cpp:1080
	float Cine_GetTimeScale(); // iobject.cpp:1782
	bool Cine_SetTimeScale(float fScale); // iobject.cpp:1762
	float Cine_GetTime(); // iobject.cpp:1794
	bool Cine_SetTime(float fTime); // iobject.cpp:1799
	virtual float Cine_GetLastEventTime(); // vtbl slot 63, iobject.cpp:1819
	virtual bool Cine_IsFinished(); // vtbl slot 64, iobject.cpp:1831
	float Cine_GetTimeFromClosestPosition(const TVector& pos, float SearchPasses); // iobject.cpp:2275
	float Cine_GetTimeFromClosestPosition(const TVector& pos); // iobject.cpp:2253
	virtual const char* Cine_GetScriptName(); // vtbl slot 65, iobject.cpp:2289
	virtual void Tick(const TGTickParams& params); // vtbl slot 66, iobject.cpp:1860
	virtual void RenderSetup(const TGTickParams& params) {} // vtbl slot 67, iobject.h:388 // FUNCTION: SHH 0x101131c0
	void SetRenderEnabled(bool value); // iobject.cpp:506
	virtual void Render_Debug(const TDebugDrawOptions& options); // vtbl slot 68, iobject.cpp:1988
	virtual void Render_DebugAttachments(const TDebugDrawOptions& options); // vtbl slot 69, iobject.cpp:1964
	virtual float Render_ComputeAlphaFadeDistance(const TMatrix4& cameraMatrix); // vtbl slot 70, iobject.cpp:2028
	float Render_GetScale() const { return m_objectScale; } // iobject.h:395
	void Render_SetScale(float value) { m_objectScale = value; } // iobject.h:396
	virtual TRGBA Render_QueryDebugColor() const { return TRGBA(0.2f, 0.25f, 0.75f, 1.0f); } // vtbl slot 71, iobject.h:397 // FUNCTION: SHH 0x101131d0
	virtual bool Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh) { return false; } // vtbl slot 72, iobject.h:398 // FUNCTION: SHH 0x10113240
	virtual TGMMesh* Mesh(); // vtbl slot 73, iobject.cpp:361
	virtual bool UpdateCamera(TMatrix4& matrix) { return false; } // vtbl slot 74, iobject.h:401 // FUNCTION: SHH 0x10113260
	void SetManagerFlags(unsigned int newManagerFlags); // iobject.cpp:354
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iobject.cpp:369
	virtual void SlayEd_Link(IInstance*) {} // FUNCTION: SHH 0x10113280
	virtual bool SlayEd_IsChainable() const { return false; } // FUNCTION: SHH 0x10113290
	virtual bool SlayEd_IsLinkable() const { return SlayEd_IsChainable(); } // FUNCTION: SHH 0x101132a0
	virtual bool SlayEd_AlignToGround() const { return false; } // FUNCTION: SHH 0x101132d0
	virtual bool SlayEd_QueryIsCamera() const { return false; } // FUNCTION: SHH 0x101132e0
	virtual void SlayEd_Transform(TMatrix4x4& tm); // iobject.cpp:391
	virtual bool SlayEd_BorrowData(IObject* pObject) { return false; } // iobject.h:412 // FUNCTION: SHH 0x101132f0
	virtual void SlayEd_ManagerFinishStripping() {} // FUNCTION: SHH 0x10113310
	virtual bool SlayEd_CanBeStreamed() { return false; } // vtbl slot 75, iobject.h:414 // FUNCTION: SHH 0x10113320
	virtual const char* GetName() const { return GetScriptName() + 1; } // vtbl slot 76, iobject.h:416 // FUNCTION: SHH 0x10113330
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // vtbl slot 77, iobject.cpp:558
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const; // vtbl slot 78, iobject.cpp:2539
	virtual ICharacter* GetAttackOwningCharacter() const { return 0; } // vtbl slot 79, iobject.h:421 // FUNCTION: SHH 0x10113360
	virtual bool QueryReactionClassify(TArray<TString>& dList) const { return false; } // vtbl slot 80, iobject.h:423 // FUNCTION: SHH 0x10113370
	virtual bool QueryAttackerClassify(TArray<TString>& dList) const { return false; } // vtbl slot 81, iobject.h:424 // FUNCTION: SHH 0x10113390
	virtual bool Phys_GetAABB(TBoundBox& bound); // vtbl slot 82, iobject.cpp:2961
	virtual bool Phys_GetOBB(TBoundBox& bound); // vtbl slot 83, iobject.cpp:2991
	virtual void Event_HearNoise(TEventParams_HearNoise& params) {} // vtbl slot 84, iobject.h:436 // FUNCTION: SHH 0x101133b0
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params) {} // vtbl slot 85, iobject.h:437 // FUNCTION: SHH 0x101133c0
	virtual void Event_InitiateDeath(TEventParams_InitiateDeath& params); // vtbl slot 86, iobject.cpp:2061
	virtual void Event_Die(TEventParams_Die& params); // vtbl slot 87, iobject.cpp:2069
	virtual void Event_ObjectRemoved() {} // vtbl slot 88, iobject.h:440 // FUNCTION: SHH 0x101133d0
	virtual bool Event_Timer(const TEventParams_Timer& timer) { return true; } // vtbl slot 89, iobject.h:441 // FUNCTION: SHH 0x101133e0
	virtual bool Event_GainParent(const TEventParams_GainParent& params); // vtbl slot 90, iobject.cpp:2097
	virtual void Event_LoseParent(const TEventParams_LoseParent& params); // vtbl slot 91, iobject.cpp:2107
	virtual void Event_GainChild(const TEventParams_GainChild& params) {} // vtbl slot 92, iobject.h:444 // FUNCTION: SHH 0x10113400
	virtual void Event_LoseChild(const TEventParams_LoseChild& params); // vtbl slot 93, iobject.cpp:2115
	virtual void Event_ChunkDamage(ChunkSystem::TChunk* chunk, TEventParams_TakeDamage& params) {} // vtbl slot 94, iobject.h:446 // FUNCTION: SHH 0x10113410
	virtual void Event_ChangeSector(const ISectorInfo* pNewSector, const ISectorInfo* pOldSector) {} // vtbl slot 95, iobject.h:447 // FUNCTION: SHH 0x10113420
	virtual void Event_PostPhysics(TEventParams_PostPhysics& physics) {} // vtbl slot 96, iobject.h:448 // FUNCTION: SHH 0x10113430
	virtual void Event_Delete(); // vtbl slot 97, iobject.cpp:2140
	virtual void Event_CineStart(IStreamedCinematicManager* pStreamedCinematicManager); // vtbl slot 98, iobject.cpp:2907
	virtual void Event_CineEnd(); // vtbl slot 99, iobject.cpp:2917
	bool IsDeathInitiated() { return m_isDeathInitiated; } // iobject.h:453
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // vtbl slot 100, iobject.cpp:2056
	virtual void Event_ActivatedByPhysics() {} // vtbl slot 101, iobject.h:458 // FUNCTION: SHH 0x10113440
	virtual void Event_DeactivatedByPhysics() {} // vtbl slot 102, iobject.h:459 // FUNCTION: SHH 0x10113450
	virtual void Event_Touch(const TEventParams_Touch& params) {} // vtbl slot 103, iobject.h:461 // FUNCTION: SHH 0x10113460
	virtual void Event_UnTouch(const TEventParams_UnTouch& params) {} // vtbl slot 104, iobject.h:462 // FUNCTION: SHH 0x10113470
	virtual void Event_ProcessProxyConstraints(const hkArray<hkpRootCdPoint>& manifold, hkpSimplexSolverInput& input) {} // vtbl slot 105, iobject.h:464 // FUNCTION: SHH 0x10113480
	virtual void Event_ProxyObjectInteraction(const hkpCharacterObjectInteractionEvent& input, hkpCharacterObjectInteractionResult& output) {} // vtbl slot 106, iobject.h:465 // FUNCTION: SHH 0x10113490
	virtual void Event_PostProxyPhysics(float elapsed, TVector& pos) {} // vtbl slot 107, iobject.h:466 // FUNCTION: SHH 0x101134a0
	virtual void Event_PreProxyPhysics(float elapsed, TVector& additionalVelocity, TVector& additionalLinearDelta) {} // vtbl slot 108, iobject.h:467 // FUNCTION: SHH 0x101134b0
	virtual TGMAttachment* Attachment_Get(const TIDString& name, bool fCreateIfNotFound); // vtbl slot 109, iobject.cpp:2597
	int Attachment_GetIndex(const TIDString& name); // iobject.cpp:2621
	TGMAttachment* Attachment_Add(const TMatrix4&, short);
	TGMAttachment* Attachment_Add(const TIDString& strName, const TMatrix4& worldPosition); // iobject.cpp:2636
	void Attachment_Release(TGMAttachment* pAttachment); // iobject.cpp:2673
	const TMatrix4& Mtx_GetWorld() const; // iobject.cpp:2174
	TMatrix4 Mtx_GetKeyframeWorld(float fTime) const; // iobject.cpp:2240
	TMatrix4 Mtx_GetKeyframeWorld() const; // iobject.cpp:2185
	TMatrix4 Mtx_GetKeyframeLocal(float fTime, TCinematic* pCinematic) const; // iobject.cpp:2329
	TMatrix4 Mtx_GetKeyframeLocal(TCinematic* pCinematic) const; // iobject.cpp:2309
	bool Mtx_GetKeyframeLocal(TMatrix4& output) const; // iobject.cpp:2295
	TMatrix4 Mtx_GetKeyframeHierarchyRelative(float fTime, TCinematic* pCinematic) const; // iobject.cpp:2391
	TMatrix4 Mtx_GetKeyframeHierarchyRelative(TCinematic* pCinematic) const; // iobject.cpp:2367
	bool Mtx_GetKeyframeHierarchyRelative(TMatrix4& output) const; // iobject.cpp:2349
	const TVector& Mtx_GetPosition() const; // iobject.h:487
	virtual void Mtx_SetWorld(const TMatrix4& _input, bool bUpdateRigidBodies); // vtbl slot 110, iobject.cpp:2691
	void Mtx_SetRelative(const TMatrix4& relative); // iobject.cpp:2482
	const TMatrix4& Mtx_GetAbsolute() const; // iobject.cpp:2170
	virtual void SynchronizeRigidBodies(const TMatrix4& mNewWorld, bool bTeleportBodies); // vtbl slot 111, iobject.cpp:2427
	void Mtx_MeshVersionCorrect(); // iobject.cpp:2501
	IObject* Hier_GetParent() const { return m_pParent.GetPtr(); } // iobject.h:498
	int Hier_GetChildren(TArray<IInstancePtr<IObject> >& dList) { dList.Add(m_dChildren); return dList.Length(); } // iobject.h:502
	TArray<IInstancePtr<IObject> >& Hier_GetChildren() { return m_dChildren; } // iobject.h:500
	const TArray<IInstancePtr<IObject> >& Hier_GetChildren() const;
	bool Hier_HasChildren() const;
	bool Hier_IsChild(IObject* pInstance) const { return pInstance && m_dChildren.Contains(pInstance); } // iobject.h:503 // FUNCTION: SHH 0x103460a0
	void Hier_SetParent(IObject* pParent); // iobject.cpp:2512
	void Hier_Reorder(IObject* pObject, IObject* pAfter); // iobject.cpp:2527
	void Hier_ReorderLast(IObject* pObject); // iobject.cpp:2533
	void RelinkChildren(); // iobject.cpp:2777
	virtual void Object_Add(); // vtbl slot 112, iobject.cpp:320
	virtual void Object_Remove(); // vtbl slot 113, iobject.cpp:325
	static void Object_QueryList(TArray<IObject *>& aObjectList, TScriptDef* pDef, bool bIncludeChildren); // iobject.cpp:348
	static void Object_QueryList(TArray<IObject *>& aObjectList, TTypeInfoPrim, bool); // iobject.cpp:339
	virtual void Object_QueryList(TArray<IObject *>& aObjectList, bool bIncludeChildren); // vtbl slot 114, iobject.cpp:334
	IObject(); // iobject.cpp:168
	virtual ~IObject(); // override, iobject.cpp:249
	bool IsExportable() const { return true; } // FUNCTION: SHH 0x101134c0
	virtual bool Init(); // override, iobject.cpp:432
	virtual bool InitRequest(); // vtbl slot 115, iobject.cpp:427
	virtual void InitInLevel(); // vtbl slot 116, iobject.cpp:514
	virtual void PreFirstFrame(); // vtbl slot 117, iobject.cpp:538
	virtual void ResetIntoNewLevel(); // vtbl slot 118, iobject.cpp:544
	virtual void Prop_Serialize(); // override, iobject.cpp:676
	virtual void Script_Setup(); // override, iobject.cpp:662
	virtual void XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t); // override, iobject.cpp:654
	virtual void GatherSequences(TSequenceUsageTracker* pSequences); // vtbl slot 119, iobject.cpp:746
	virtual void Serialize(TArchive& aArchive); // override, iobject.cpp:750
	virtual void SerializeClass(TArchive& aArchive); // override, iobject.cpp:806
	virtual void SerializeProperties(TArchive& aArchive); // override, iobject.cpp:761
	virtual void SerializeHierarchy(TArchive& aArchive); // override, iobject.cpp:781
	virtual bool SerializeSaveGame(TArchive& aArchive); // vtbl slot 120, iobject.cpp:2835
	virtual bool SerializePersistentData(TArchive& aArchive); // vtbl slot 121, iobject.cpp:2816
	virtual void FixupInstancePtrs(); // override, iobject.cpp:924
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes); // override, iobject.cpp:937
	virtual bool IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes); // override, iobject.cpp:970
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes); // override, iobject.cpp:985
	virtual void AccumulateInstanceRef(TArray<IInstance *>& aInstanceArray, unsigned int nUpdateTypes); // override, iobject.cpp:1013
	physics::TObjectInterface* GetPhysics() const { return m_physicsRep; } // iobject.h:545
	void ObjLog(const TString& string); // iobject.cpp:2576
	void ObjWarning(TWarningCategory category, const TString& string); // iobject.cpp:2590
	void ObjBug(const TString&, bool);
	const TMatrix4& GetSoundPosition(const TMatrix4& listenerMatrix, GSound* pSound); // iobject.cpp:3009
	virtual void CleanupSingleton() {} // vtbl slot 122, iobject.h:560 // FUNCTION: SHH 0x101134d0
	const TVector& GetAverageVelocity() { AllocateTickData(); return m_pObjectTickData->m_averagevelocity; } // iobject.h:564
	void SetAverageVelocity(const TVector& v); // iobject.cpp:2476
	const TVector& GetOldLocation() { AllocateTickData(); return m_pObjectTickData->m_oldLocation; } // iobject.h:566
	void SetOldLocation(const TVector& v) { AllocateTickData(); m_pObjectTickData->m_oldLocation = v; } // iobject.h:567
	const TVector& GetInstantanousVelocity() { AllocateTickData(); return m_pObjectTickData->m_instantaniousVelocity; } // iobject.h:568
	void SetInstantanousVelocity(const TVector& v) { AllocateTickData(); m_pObjectTickData->m_instantaniousVelocity = v; } // iobject.h:569
	virtual bool AddLightExclusion(TRndLight* pLight); // vtbl slot 123, iobject.cpp:3014
	virtual bool RemoveLightExclusion(TRndLight* pLight); // vtbl slot 124, iobject.cpp:3029
	virtual bool RemoveAllExclusions(); // vtbl slot 125, iobject.cpp:3047
	virtual bool ReplicateObjectExclusions(IObject* pObj); // vtbl slot 126, iobject.cpp:3059
	virtual bool IsLightExcluded(TRndLight* pLight); // vtbl slot 127, iobject.cpp:3076
	enum EMapEvent {
		MAPEVENT_NONE = 0,
		MAPEVENT_Unload = 1,
		MAPEVENT_UnloadComplete = 2,
		MAPEVENT_PreStart = 3,
		MAPEVENT_PostStart = 4,
	}; // sizeof 0x4
	enum EMapFlags {
		MAPFLAG_NONE = 0,
		MAPFLAG_FIRSTMAP = 1,
	}; // sizeof 0x4
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) {} // vtbl slot 128, iobject.h:593 // FUNCTION: SHH 0x101134e0
protected:
	static void MatrixNormalize(TMatrix4& matrix); // iobject.cpp:2504
	void Set_TickDisabled(); // iobject.cpp:2880
private:
	void AllocateTickData() { if (!m_pObjectTickData) m_pObjectTickData = new TObjectTickData; } // iobject.h:602
}; // sizeof 0x220 (X360: 0x210)

inline CINESTATE IObject::Cine_GetState()
{
	return m_nCineState;
}

inline const TVector& IObject::Mtx_GetPosition() const
{
	return m_matrix.rl;
}
inline float IObject::Get_FadeOpacity() { return m_fadeOpacity; }

#include "TNavMeshOccupier.h"
inline const TNMFaceLocater& IObject::GetNearestFace()
{
	if (m_pNavMeshBlocker)
		return m_pNavMeshBlocker->m_NM_NearestFace;
	return TNMFaceLocater::INVALID_LOCATOR;
}

#endif
