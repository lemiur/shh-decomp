#ifndef ITRIGGERSEQUENCE_H
#define ITRIGGERSEQUENCE_H

#include "StdString.h"
#include "TProperty.h"
#include "IEntity.h"

struct TScriptDef;
struct TArchive;
struct ICharacter;
struct TSequenceUsageTracker;
namespace scripting { struct TSequence; }


// One choice in a TSequenceController: a character and one of its sequences.
struct TSequenceControllerItem : public TRTTI, public TControllerItemInterface<TSequenceControllerItem>
{
	RTTI_DECLARE(TSequenceControllerItem, TRTTI) // FUNCTION: SHH 0x104f9f30 // FUNCTION: SHH 0x104f9f60 // FUNCTION: SHH 0x104fa000 // FUNCTION: SHH 0x104fa030

	TString m_CharacterName;
	TString m_sequenceName;
	TString m_LimitToSeq;

	TSequenceControllerItem(const TString& name);
	TSequenceControllerItem(const TString& name, const TString& limitToSeq);
	// Leaves the character and the sequence empty.
	TSequenceControllerItem() {} // FUNCTION: SHH 0x104fa540
	virtual ~TSequenceControllerItem() {} // FUNCTION: SHH 0x104f9ea0
	void Prop_Serialize(TScriptDef* pScriptDef);
	void Update();
};

// Property that lets a designer choose a character and one of its sequences.
struct TSequenceController : public TControllerInterface<unsigned int, TSequenceControllerItem>
{
	TSequenceController() { m_nTrait = 0; m_LimitToSpecificCharacter.Set(""); m_LimitToSpecificAnimations.Set(""); }

	void LimitToSpecificCharacter(const char* pszCharName) { m_LimitToSpecificCharacter.Set(pszCharName); }
	void LimitToSpecificAnimations(const char* pszAnimName) { m_LimitToSpecificAnimations.Set(pszAnimName); }
	void Prop_SerializeSequenceController(TScriptDef* pScriptDef, const char* pszPropName, const char* pszHidden);
	void Serialize();
	void Update();
	TString GetSequence();

	TString m_stringName;
	TString m_LimitToSpecificCharacter;
	TString m_LimitToSpecificAnimations;
};
// One animation in the list of an ITriggerSequence, with its timing and the object it triggers.
struct TAnimationEvent
{
	TAnimationEvent();
	void Prop_Serialize(TScriptDef* pScriptDef);

	TSequenceController m_controller;
	float m_delay;
	int m_loopCount;
	float m_speedScale;
	float m_tweenTime;
	IInstancePtr<IObject> m_pTrigger;
};









// Trigger that plays a list of animations on a character, in order or at random, for a number of cycles.
struct ITriggerSequence : public IEntity
{
	INSTANCE_DECLARE(ITriggerSequence, IEntity, true) // FUNCTION: SHH 0x104f9ca0 // FUNCTION: SHH 0x104f9cd0 // FUNCTION: SHH 0x104f9d60 // FUNCTION: SHH 0x104f9d90 // FUNCTION: SHH 0x104f9db0
	static void SortCharList(TArray<const char*>& dList);
	ITriggerSequence();
	virtual ~ITriggerSequence();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Unlock();
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void InformLeavingSequence(const scripting::TSequence* pSequence);
	virtual void InformLoopedSequence(const scripting::TSequence* pSequence);
	virtual void Tick(const TGTickParams& params);
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);

private:
	void Lock();
	void SequenceCompleted();
	void SetInputState(bool bState);
	void ResetCycle();
	ICharacter* GetCharacter();
	void Finish();
	void PickNextSequence();
	void ExecuteSequence(int index, bool bRepeat);

	bool m_bWaitingOnSequence;
	TArray<TAnimationEvent> m_dAnimations;
	TString m_untriggerSequenceName;
	unsigned int m_mode;
	int m_taskTick;
	int m_loop;
	int m_loopCount;
	int m_animLoopCount;
	float m_delay;
	bool m_bActive;
	int m_animCount;
	int m_lastAnimIndex;
	TArray<int> m_dExecutedSequences;
	bool m_blockedInput;
	IInstancePtr<IObject> m_pTrigger;
	bool m_bLog;
	IInstancePtr<IObject> m_pLaunchTarget;
	bool m_bAutoWieldWeapon;
	TTypeInfoPrim m_weaponClass;
	bool m_bStopAnimsIfEnemy;
	bool m_bTriggerWhenDead;
	IInstancePtr<IObject> m_pCharacter;
};

#endif
