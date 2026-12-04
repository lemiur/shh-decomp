#ifndef ITRIGGERACTIVATE_H
#define ITRIGGERACTIVATE_H

#include "ITrigger.h"
#include "ITriggerSequence.h"
#include "IObject.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "GOTypes.h"
#include "../../GMesh/GMMeshSpec.h"

struct TScriptDef;
struct IInstance;
struct TWatchText;
struct TInstRenderData;
struct TGTickParams;
struct ICharacter;
struct TEventParams_Touch;
struct TEventParams_UnTouch;
namespace scripting { struct TSequence; }
struct TGTargetProspect;
struct IObject;
struct TGTargeterTransform;
struct IPickup;
struct TGMMesh;
struct TArchive;
struct TSequenceUsageTracker;
struct TGMAnimMesh;

struct ITriggerActivate : public ITriggerBound /* +0x0 */ {
	INSTANCE_DECLARE(ITriggerActivate, ITriggerBound, true) // FUNCTION: SHH 0x104f2db0 // FUNCTION: SHH 0x104f2de0 // FUNCTION: SHH 0x104f2e80 // FUNCTION: SHH 0x104f2eb0 // FUNCTION: SHH 0x104f2ed0
	ITriggerActivate(); // itriggeractivate.cpp:51
	// [compiler-generated] ITriggerActivate(const ITriggerActivate&);
	virtual ~ITriggerActivate(); // override, itriggeractivate.cpp:90
	virtual bool Init(); // override, itriggeractivate.cpp:151
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, itriggeractivate.cpp:95
	virtual void Prop_Serialize(); // override, itriggeractivate.cpp:279
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // itriggeractivate.cpp:216
	virtual void Tick(const TGTickParams& params); // override, itriggeractivate.cpp:680
	virtual void Start(ICharacter* pCharacter); // vtbl slot 156, itriggeractivate.cpp:574
	virtual bool CanApplyTo(ICharacter* pCharacter); // vtbl slot 157, itriggeractivate.cpp:524
	virtual void Ghost(); // override, itriggeractivate.cpp:315
	virtual void Completed(); // vtbl slot 158, itriggeractivate.cpp:829
	virtual void Event_Touch(const TEventParams_Touch& params); // override, itriggeractivate.cpp:631
	virtual void Event_UnTouch(const TEventParams_UnTouch& params); // override, itriggeractivate.cpp:664
	virtual scripting::TSequence* GetSequence(ICharacter* pCharacter); // vtbl slot 159, itriggeractivate.cpp:769
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const; // override
	bool ValidTouch(IObject* pRequiredMatch); // itriggeractivate.cpp:437
	bool ItemReady(ICharacter* pCharacter); // itriggeractivate.cpp:548
	bool FadeHeldItem(ICharacter* pCharacter); // itriggeractivate.cpp:535
	IPickup* RequireTakeOut(ICharacter* pCharacter); // itriggeractivate.cpp:558
	bool Activated();
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies); // override, itriggeractivate.cpp:196
	virtual TString GetSequenceName(); // vtbl slot 160, itriggeractivate.cpp:751
	virtual void RestoreItem(IPickup* pPickup); // vtbl slot 161, itriggeractivate.cpp:430
	virtual TString GetDefaultSequenceName() { return ""; } // FUNCTION: SHH 0x104f2ee0
	virtual void SetMeshToTriggerMat(const TMatrix4& input); // vtbl slot 163, itriggeractivate.cpp:139
	virtual bool Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh); // override, itriggeractivate.cpp:144
	virtual void SerializeProperties(TArchive& aArchive); // override, itriggeractivate.cpp:208
	virtual void GatherSequences(TSequenceUsageTracker* pSequences); // override, itriggeractivate.cpp:778
	virtual void Trigger(); // override, itriggeractivate.cpp:249
	virtual void Event_Delete(); // override, itriggeractivate.cpp:129
	virtual bool SerializeSaveGame(TArchive& aArchive); // override, itriggeractivate.cpp:855
	virtual bool ShouldObjectRespondToTrigger(); // override, itriggeractivate.cpp:230
	virtual void RenderSetup(const TGTickParams& params); // override, itriggeractivate.cpp:184
protected:
	virtual const char* GetIconName(); // override, itriggeractivate.cpp:868
	virtual void Execute(ICharacter* pCharacter); // vtbl slot 164, itriggeractivate.cpp:804
	virtual IPickup* ItemToEquip(ICharacter* pCharacter); // vtbl slot 165, itriggeractivate.cpp:385
	void StartFinish(ICharacter*);
	bool EquipItem(ICharacter* pCharacter); // itriggeractivate.cpp:415
	virtual bool SatisfyInventoryRequirements(ICharacter* pCharacter); // vtbl slot 166, itriggeractivate.cpp:323
	virtual void SlideCharacter(float deltaTime); // vtbl slot 167, itriggeractivate.cpp:450
	// [compiler-generated] ITriggerActivate& operator=(const ITriggerActivate&);
	// [compiler-generated] void __local_vftable_ctor_closure();
	// [compiler-generated] virtual void* __vecDelDtor(unsigned int); // vtbl slot 4
protected:
	float m_requiredRange; /* +0x360 */
	TArray<TTypeInfoPrim> m_requiredItemList; /* +0x364 */
	TTypeInfoPrim m_tiRequiredHeldItem; /* +0x384 */
	TGMMeshSpec m_meshSpec; /* +0x388 */
	TVector m_offset; /* +0x3E0 */ // check alignment
	TGMAnimMesh* m_pMesh; /* +0x3F0 */
	TMatrix4 m_meshToTriggerMat; /* +0x400 */ // check alignment
	bool m_bAlwaysActivate; /* +0x440 */
	TSequenceController controller; /* +0x444 */
	TSequenceController controllerDeactivate; /* +0x458 */
	bool m_bUseDirection; /* +0x46C */
	TArray<IInstancePtr<IObject> > m_dSpecificObjects; /* +0x470 */
	TArray<IInstancePtr<IObject> > m_dTriggerWhenTouched; /* +0x490 */
	bool m_bAutomatic; /* +0x4B0 */
	bool m_bTriggeredFromScript; /* +0x4B1 */
	TTypeInfoPrim m_tiSwapHeldItemFor; /* +0x4B4 */
	float m_moveSpeed; /* +0x4B8 */
	float m_turnSpeed; /* +0x4BC */
	bool m_bEquipItem; /* +0x4C0 */
	bool m_bPutHeldItemAway; /* +0x4C1 */
	bool m_bCheckRequiredItemIsReady; /* +0x4C2 */
	bool m_LockInput; /* +0x4C3 */
	float m_delayTime; /* +0x4C4 */
	float m_waitTime; /* +0x4C8 */
	bool m_bGhostAfterTrigger; /* +0x4CC */
	float m_lastDistance; /* +0x4D0 */
	bool m_bActivated; /* +0x4D4 */
	int m_restoreItemID; /* +0x4D8 */
	bool m_bRestoreOriginalItem; /* +0x4DC */
	bool m_bUseUpItem; /* +0x4DD */
	IInstancePtr<IPickup> m_pLastUsedItem; /* +0x4E0 */
	IInstancePtr<ICharacter> m_pSlideCharacter; /* +0x4E4 */
	IInstancePtr<ICharacter> m_pLastUseCharacter; /* +0x4E8 */
	float m_preventTime; /* +0x4EC */
	TString m_strTypeSuccess; /* +0x4F0 */
	TString m_strLineTagSuccess; /* +0x4F4 */
	TString m_strTypeFailure; /* +0x4F8 */
	TString m_strLineTagFailure; /* +0x4FC */
	bool m_bImediateSequenceTrans; /* +0x500 */
	int m_activateCommand; /* +0x504 */
	TIDString m_textMessageToDisplay; /* +0x508 */
}; // sizeof 0x520

#endif
