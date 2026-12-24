#include "RenderAPI.h"
#include <Slayer\standard\TPropertySystem.h>
#include "ITrigger.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRtti.h"
enum { CINETRIGGER_START = 0x01, CINETRIGGER_RELATIVE = 0x02, CINETRIGGER_SET_TIME = 0x04, CINETRIGGER_SET_TIME_SCALE = 0x10, CINETRIGGER_SET_LOOP = 0x20 };
#include "ICharacter.h"
#include "IPickup.h"
#include "CharacterInventory.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "IObject.h"
enum { TRIGGERFLAG_UNK8 = 0x8, TRIGGERFLAG_UNK40 = 0x40 };
#undef GetObject
#include "GO.h"
#include "../SequenceUsageTracker.h"
// include: c:\slayer\PC
enum { TRIGGER_BEHAVIOR_SEQUENTIAL = 1, TRIGGER_BEHAVIOR_RANDOM = 2, TRIGGER_BEHAVIOR_PINGPONG = 3, TRIGGER_BEHAVIOR_SPORADIC = 4, TRIGGER_BEHAVIOR_CONSTANT = 5 };
#include "GWatchState.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "Scene/RndScene.h"
#include "TInstRenderData.h"
#include "StdMathTrig.h"
static const double DEGREES_TO_RADIANS = 0.017453292f;
#include "TCinematic.h"
#include "TCinematics.h"
#include "GPhysicsInterface.h"
#include "../../GHavokPhysics/HavokShapes.h"
struct TInstRenderDataTriggerBoundHandler : public TInstRenderDataHandler { TInstRenderDataTriggerBoundHandler(ITriggerBound* pTriggerBound); virtual bool OnHandleUpdate(TInstHandleData* pInstHandleData); ITriggerBound* m_piTriggerBound; };
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ICharacterCapsules.h"

// Adds the list of objects (16 at most) to the editor's properties under the given name.
void TTriggerObjectList::Prop_Serialize(const char* pszName, TScriptDef* pScriptDef) // FUNCTION: SHH 0x104de2e0
{
	ASSERT(pszName);

	pScriptDef->Prop_AddInstPtrList(pszName, m_dObjects, 16, 0)->nSlayEdPropType = 2;
}
// Sends a trigger or untrigger, optionally one that starts a cinematic, to every object in the list.
void TTriggerObjectList::GlobalSendTrigger(IObject* pSource, bool bUntrigger, bool bCinematicsTrigger, const TString* pCinematic, bool bRelative) // FUNCTION: SHH 0x104de340
{
	for (int i = 0; i < m_dObjects.Length(); ++i)
		IObject::GlobalSendTrigger(m_dObjects.At(i), bUntrigger, pSource, bCinematicsTrigger, pCinematic, bRelative);
}
// Makes pSource trigger (or untrigger) every object in the list, following its own trigger flags.
void TTriggerObjectList::SendTrigger(IObject* pSource, bool bUntrigger) // FUNCTION: SHH 0x104de3c0
{
	ASSERT(pSource);

	for (int i = 0; i < m_dObjects.Length(); ++i)
		pSource->SendTrigger(m_dObjects.At(i), bUntrigger);
}

// Shows a magenta line from pObject to each object in the list in the editor.
void TTriggerObjectList::SlayEd_QueryDrawInfo(IObject* pObject, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104de460
{
	for (int i = 0; i < m_dObjects.Length(); ++i)
		dList.Add(new TInstRenderDataLink(pObject, m_dObjects[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
}








INSTANCE_IMPLEMENT(ITrigger, IEntity) // FUNCTION: SHH 0x104de5f0 // FUNCTION: SHH 0x104de600 // FUNCTION: SHH 0x104de610 // FUNCTION: SHH 0x104de620 // FUNCTION: SHH 0x104de630
















// Starts as a standard trigger that fires once, sends a plain trigger to its objects and has no delay.
ITrigger::ITrigger() : m_triggerOnlyOnce(true), m_TriggerBehavior(0), m_TriggerAction(0), m_MaxInterval(0.0f), m_MinInterval(0.0f), m_hasBeenTriggered(false), m_Time(0.0f), m_Elapsed(0.0f), m_waitTriggerDelay(0.0f), m_MinTime(0.0f), m_bTimedTriggerActive(false), m_bUnTrigger(false), m_numAttachedObjects(0), m_curAttachedObject(0), m_triggerDelay(0.0f), m_nDamageAmount(0) // FUNCTION: SHH 0x104de670
{
}

// Nothing to release beyond the members.
ITrigger::~ITrigger() // FUNCTION: SHH 0x104de820
{
}
// Saves or loads whether the trigger has already fired. Returns false after an archive error.
bool ITrigger::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x104de8b0
{
	Parent::SerializePersistentData(aArchive);
	aArchive << m_hasBeenTriggered;

	return aArchive.errorMessage == 0;
}
// Turns on ticking for timed and delayed triggers and drops empty entries from the object list.
bool ITrigger::Init() // FUNCTION: SHH 0x104de8f0
{
	if (m_TriggerBehavior == TRIGGER_BEHAVIOR_SPORADIC || m_TriggerBehavior == TRIGGER_BEHAVIOR_CONSTANT || m_triggerDelay > 0.0)
	{
		managerFlags |= MANAGERFLAG_UNK8;
		m_Time = m_MaxInterval;
		m_MinTime = m_MinInterval;
	}

	m_numAttachedObjects = dTriggerInstance.Length();
	m_reverse = false;

	if (Parent::Init())
	{
		for (int i = dTriggerInstance.Length() - 1; i >= 0; --i)
		{
			IObject* pInstance = dTriggerInstance.At(i);
			if (!pInstance)
				dTriggerInstance.Remove(i);
		}
		return true;
	}
	else
		return false;
}








// Exposes the objects to act on, who may set off the trigger, its behavior and action, the intervals of timed
// triggers, the delay before it can fire again and the damage amount.
void ITrigger::Prop_Serialize() // FUNCTION: SHH 0x104dea00
{
	Parent::Prop_Serialize();

	const char* pDescTBehavior[] =
	{
		"Standard",
		"Sequential",
		"Random",
		"PingPong",
		"Sporadic",
		"Constant",
		0
	};

	const char* pDescTAction[] =
	{
		"Standard",
		"Destroy",
		"Ghost",
		"Damage",
		"UnGhost",
		0
	};

	GetClassScriptDef()->Prop_AddInstPtrList("Objects", dTriggerInstance, 256, 0);
	GetClassScriptDef()->Prop_AddGrp_("Triggered By", m_triggeredBy, 0, __FILE__, __LINE__)->SetHelpText("All the things which can trigger this object.");
	GetClassScriptDef()->Prop_AddBool("Trigger only once?", m_triggerOnlyOnce, 0);
	GetClassScriptDef()->Prop_AddDrp("Trigger Behavior", m_TriggerBehavior, 0, pDescTBehavior, 6)->SetHelpText("Affects the way events are sent by this trigger");
	GetClassScriptDef()->Prop_AddDrp("Trigger Action", m_TriggerAction, 0, pDescTAction, 5)->SetHelpText("Determines what this trigger does.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Time Interval", m_MaxInterval, 0, -1.0e38f, 1.0e38f)->SetHelpText("Interval for Constant Triggers or max time interval for Sporadic Triggers");
	GetClassScriptDef()->Prop_AddFlt("Min Time Interval", m_MinInterval, 0, -1.0e38f, 1.0e38f)->SetHelpText("Only relevant for Sporadic Triggers");
	GetClassScriptDef()->Prop_AddFlt("Wait Trigger Again", m_triggerDelay, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInt("Damage Amount", m_nDamageAmount, 0, 0, INT_MAX)->SetHelpText("When Action is 'Damage', this is the amount of damage to do.");
}








// Fires a running timed trigger again when its interval is over, and counts down the delay before the trigger
// can fire again. A sporadic trigger may fire earlier: once the minimum time has passed, each tick has a 40%
// chance.
void ITrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104ded50
{
	if (m_bTimedTriggerActive)
	{
		ASSERT(m_pTriggerList);
		if (m_TriggerBehavior == TRIGGER_BEHAVIOR_CONSTANT)
		{
			if (m_Elapsed >= m_Time)
			{
				for (int i = 0; i < m_pTriggerList->Length(); ++i)
					TriggerObject((*m_pTriggerList)[i]);
				m_Elapsed = 0.0f;
				return;
			}
		}
		else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_SPORADIC)
		{
			if (m_Elapsed >= m_Time)
			{
				for (int i = 0; i < m_pTriggerList->Length(); ++i)
					TriggerObject((*m_pTriggerList)[i]);
				m_Elapsed = 0.0f;
				return;
			}
			else if (m_Elapsed >= m_MinTime)
			{
				if (rand() % 10 > 5)
				{
					for (int i = 0; i < m_pTriggerList->Length(); ++i)
						TriggerObject((*m_pTriggerList)[i]);
					m_Elapsed = 0.0f;
					return;
				}
			}
		}
		m_Elapsed += params.elapsed;
	}
	if (m_waitTriggerDelay > 0.0)
	{
		m_waitTriggerDelay -= params.elapsed;
		if (m_waitTriggerDelay <= 0.0)
			WaitTriggerDelayEnded();
	}
}















// Marks the trigger as fired and saves its "Triggered By" settings, leaving the defaults (player only) in their
// place. The callers copy the saved settings back when they are done.
void ITrigger::HandleEditorGrouping() // FUNCTION: SHH 0x104df060
{


	TTriggerGroup triggeredBy;


	saveGroup = m_triggeredBy;
	m_triggeredBy = triggeredBy;

	m_hasBeenTriggered = true;
}
















// Starts the timer: from now on Tick() triggers every object in the list each time the interval has passed.
// Always returns true.
bool ITrigger::HandleConstantTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df0f0
{

	m_bTimedTriggerActive = true;
	m_pTriggerList = &dList;
	HandleEditorGrouping();

	m_triggeredBy = saveGroup;
	return true;
}














// Starts the timer: from now on Tick() triggers every object in the list at random times between the minimum
// and the maximum interval. Always returns true.
bool ITrigger::HandleSporadicTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df140
{

	m_bTimedTriggerActive = true;
	m_pTriggerList = &dList;
	HandleEditorGrouping();

	m_triggeredBy = saveGroup;
	return true;
}














// Triggers (or untriggers) the next object in the list and starts over after the last one. Always returns true.
// With an empty list it returns early and leaves the "Triggered By" settings at their defaults.
bool ITrigger::HandleSequentialTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df190
{
	HandleEditorGrouping();
	if (dList.IsEmpty())
		return true;
	if (m_bUnTrigger)
		UnTriggerObject(dList[m_curAttachedObject]);
	else
		TriggerObject(dList[m_curAttachedObject]);
	m_curAttachedObject++;
	if (m_curAttachedObject >= m_numAttachedObjects)
		m_curAttachedObject = 0;
	m_triggeredBy = saveGroup;
	return true;
}






















// Triggers (or untriggers) the next object in the list. Meant to go back and forth, but the index wraps to 0 at
// the end before the direction can change, so it behaves like the sequential kind. Always returns true.
bool ITrigger::HandlePingPongTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df2b0
{
	if (!m_hasBeenTriggered)
		m_numAttachedObjects = dList.Length();
	HandleEditorGrouping();
	if (m_bUnTrigger)
		UnTriggerObject(dList[m_curAttachedObject]);
	else
		TriggerObject(dList[m_curAttachedObject]);
	if (m_reverse)
	{
		m_curAttachedObject--;
		if (m_curAttachedObject < 0)
			m_curAttachedObject = m_numAttachedObjects - 1;
	}
	else
	{
		m_curAttachedObject++;
		if (m_curAttachedObject == m_numAttachedObjects)
			m_curAttachedObject = 0;
	}
	if (m_curAttachedObject >= m_numAttachedObjects)
		m_reverse = true;
	if (m_curAttachedObject == 0)
		m_reverse = false;
	m_triggeredBy = saveGroup;
	return true;
}








// Triggers (or untriggers) one object of the list, picked at random. The list must not be empty. Always returns
// true.
bool ITrigger::HandleRandomTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df450
{
	HandleEditorGrouping();
	int index = rand() % m_numAttachedObjects;
	if (m_bUnTrigger)
		UnTriggerObject(dList.At(index).GetPtr());
	else
		TriggerObject(dList.At(index).GetPtr());
	m_triggeredBy = saveGroup;
	return true;
}







// Triggers (or untriggers) every object in the list. Asserts if the trigger is about to trigger itself. Always
// returns true.
bool ITrigger::HandleStandardTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df520
{
	HandleEditorGrouping();
	for (int i = 0; i < dList.Length(); ++i)
	{
		if (m_bUnTrigger)
		{
			UnTriggerObject(dList[i]);
		}
		else
		{



			ASSERTMSG(dList[i].GetPtr() != this, TString("ITrigger trying to trigger itself.  This will cause an infinite loop"));
			TriggerObject(dList[i]);
		}
	}
	m_triggeredBy = saveGroup;
	return true;
}





// Same as HandleSequentialTrigger(), which sends an untrigger when m_bUnTrigger is set.
void ITrigger::HandleSequentialUnTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df6e0
{
	HandleSequentialTrigger(dList);
}

// Untriggers one random object, because HandleRandomTrigger() checks m_bUnTrigger.
void ITrigger::HandleRandomUnTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df710
{
	HandleRandomTrigger(dList);
}

// Untriggers the next object, because HandlePingPongTrigger() checks m_bUnTrigger.
void ITrigger::HandlePingPongUnTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df740
{
	HandlePingPongTrigger(dList);
}

// Stops the timer, so the objects are no longer triggered at random times. They get no untrigger.
void ITrigger::HandleSporadicUnTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df770
{

	m_bTimedTriggerActive = false;
	m_pTriggerList = &dList;
	HandleEditorGrouping();

	m_triggeredBy = saveGroup;
}
// Stops the timer, so the objects are no longer triggered at every interval. They get no untrigger.
void ITrigger::HandleConstantUnTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df7c0
{

	m_bTimedTriggerActive = false;
	m_pTriggerList = &dList;
	HandleEditorGrouping();

	m_triggeredBy = saveGroup;
}
// Untriggers every object in the list, because HandleStandardTrigger() checks m_bUnTrigger.
void ITrigger::HandleStandardUnTrigger(TArray<IInstancePtr<IObject> >& dList) // FUNCTION: SHH 0x104df810
{
	HandleStandardTrigger(dList);
}

// Returns false if ghosted, disabled by its enabler, or set off only by objects that may not cause it.
bool ITrigger::ShouldObjectRespondToTrigger() // FUNCTION: SHH 0x104df840
{
	if (Ghosted())
		return false;

	if (!EnablerEnabled())
		return false;

	if (!m_pPreviousTrigger)
		return true;

	for (IObject* pScan = m_pPreviousTrigger; pScan; pScan = pScan->m_pPreviousTrigger)
	{
		if (CanObjectCauseTrigger(pScan))
			return true;
	}
	return false;
}
// Lets any object set off the trigger; subclasses can be stricter.
bool ITrigger::CanObjectCauseTrigger(IObject* pObject) // FUNCTION: SHH 0x104df900
{
	return true;
}
// Saves or loads the running state: already fired, untriggering, direction, and whether the timer runs.
bool ITrigger::SerializeSaveGame(TArchive& aArchive) // FUNCTION: SHH 0x104df910
{
	if (!Parent::SerializeSaveGame(aArchive))
		return false;

	aArchive << m_hasBeenTriggered;
	aArchive << m_bUnTrigger;
	aArchive << m_reverse;
	aArchive << m_bTimedTriggerActive;
	return true;
}






// Returns false once a trigger that may fire only once has fired. calledFromNetCode is ignored.
bool ITrigger::CanTrigger(bool calledFromNetCode) const // FUNCTION: SHH 0x104df9a0
{
	if (m_hasBeenTriggered && m_triggerOnlyOnce)
		return false;

	return true;
}
// Does nothing with the network call.
void __cdecl ITrigger::NetTrigger(RPCParameters* rpcParms) // FUNCTION: SHH 0x104df9d0
{
}

// Fires the trigger: acts on its objects in the way of the chosen behavior (all of them, one after another, at
// random or on a timer). Ignored while ghosted or disabled by its enabler, during the delay after the last
// time, after firing once if that is the limit, or if none of the objects that led to it may set it off.
void ITrigger::Trigger() // FUNCTION: SHH 0x104df9e0
{
	if (!ShouldObjectRespondToTrigger())
		return;
	if (!CanTrigger(false))
		return;
	if (m_waitTriggerDelay > 0.0f)
		return;
	if (m_triggerDelay > 0.0f)
		m_waitTriggerDelay = m_triggerDelay;
	m_hasBeenTriggered = true;
	m_bUnTrigger = (m_triggerFlags & TRIGGERFLAG_UNK8) != 0;
	if (m_TriggerBehavior == TRIGGER_BEHAVIOR_SEQUENTIAL)
		HandleSequentialTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_RANDOM)
		HandleRandomTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_PINGPONG)
		HandlePingPongTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_SPORADIC)
		HandleSporadicTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_CONSTANT)
		HandleConstantTrigger(dTriggerInstance);
	else
		HandleStandardTrigger(dTriggerInstance);
	HasBeenTriggered();
}




// Untriggers the objects in the way of the chosen behavior; a timed trigger only stops its timer. Unlike
// Trigger(), it does not check the once-only setting or the delay, but it does count as firing: a trigger that
// may fire only once can't be triggered after it.
void ITrigger::UnTrigger() // FUNCTION: SHH 0x104dfb90
{
	if (!ShouldObjectRespondToTrigger())
		return;

	m_bUnTrigger = true;
	if (m_TriggerBehavior == TRIGGER_BEHAVIOR_SEQUENTIAL)
		HandleSequentialUnTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_RANDOM)
		HandleRandomUnTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_PINGPONG)
		HandlePingPongUnTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_SPORADIC)
		HandleSporadicUnTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_BEHAVIOR_CONSTANT)
		HandleConstantUnTrigger(dTriggerInstance);
	else
		HandleStandardUnTrigger(dTriggerInstance);
	HasBeenUnTriggered();
}






// Sends an untrigger to one object, whatever the trigger action is.
void ITrigger::UnTriggerObject(IObject* pObj) // FUNCTION: SHH 0x104dfcc0
{
	SendTrigger(pObj, true);
}

// Carries out the trigger action on one object: triggers, destroys, ghosts, unghosts or damages it.
void ITrigger::TriggerObject(IObject* pObj) // FUNCTION: SHH 0x104dfcf0
{
	TGDamage aDamage;
	if (m_TriggerAction == 1 || m_TriggerAction == 3)
	{
		aDamage.damage = 0.0f;
		aDamage.pObject = pObj;
		aDamage.pObjectAttacker = this;
		aDamage.vImpactPoint = pObj->Mtx_GetPosition();
		aDamage.vImpactVelocity.x = 0.0f;
		aDamage.vImpactVelocity.y = 0.0f;
		aDamage.vImpactVelocity.z = 0.0f;
	}
	switch (m_TriggerAction)
	{
	case 1:
		TGO::Object_Destroy(pObj, this, aDamage, false);
		break;
	case 2:
		pObj->Ghost();
		break;
	case 4:
		pObj->UnGhost();
		break;
	case 3:
		aDamage.damage = (float)m_nDamageAmount;
		TGO::Object_Damage(pObj, aDamage);
		break;
	default:
		SendTrigger(pObj, false);
		break;
	}
}
// Restores the saved "Triggered By" settings; unTrigger is ignored.
void ITrigger::CallStatus(bool unTrigger) // FUNCTION: SHH 0x104dfe50
{
	m_triggeredBy = saveGroup;
}

// Passes a trigger given in the editor on to every object in the list.
void ITrigger::SlayEd_Trigger() // FUNCTION: SHH 0x104dfe80
{
	for (int i = 0; i < dTriggerInstance.Length(); ++i)
	{
		IObject* pInstance = dTriggerInstance[i];
		if (pInstance)
		{
			pInstance->m_pPreviousTrigger = this;
			pInstance->SlayEd_Trigger();
		}
	}
}

// Shows magenta lines to the trigger's objects and cyan lines from the specific objects that set it off.
void ITrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104dff30
{
	for (int i = 0; i < dTriggerInstance.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, dTriggerInstance[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	for (int i = 0; i < m_triggeredBy.m_dSpecificObjects.Length(); ++i)
		dList.Add(new TInstRenderDataLink(m_triggeredBy.m_dSpecificObjects[i], this, TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
	IEntity::SlayEd_QueryDrawInfo(dList);
}





// Adds an object to the trigger's list when the two are linked in the editor, unless it is already there.
void ITrigger::SlayEd_Link(IInstance* pInstance) // FUNCTION: SHH 0x104e0270
{
	IObject* pObject = rtti_cast<IObject>(pInstance);
	if (pObject)
	{
		if (!dTriggerInstance.Contains(pObject))
			dTriggerInstance.Add(pObject);
	}
}








INSTANCE_IMPLEMENT(ITriggerMulti, ITrigger) // FUNCTION: SHH 0x104e0370 // FUNCTION: SHH 0x104e0380 // FUNCTION: SHH 0x104e0390 // FUNCTION: SHH 0x104e03a0 // FUNCTION: SHH 0x104e03b0

// Fires like any other trigger; this class adds nothing here.
void ITriggerMulti::Trigger() // FUNCTION: SHH 0x104e03f0
{
	Parent::Trigger();
}
void ITriggerMulti::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104e0410
{
	if (m_TriggerAction == 0 && (m_triggerFlags & TRIGGERFLAG_UNK8))
		dList.Add(new TInstRenderDataSprite("triggermulti_untrigger", 32.0f));
	else if (m_TriggerAction == 2)
		dList.Add(new TInstRenderDataSprite("triggermulti_ghost", 32.0f));
	else if (m_TriggerAction == 4)
		dList.Add(new TInstRenderDataSprite("triggermulti_unghost", 32.0f));
	else
		dList.Add(new TInstRenderDataSprite("triggermulti_trigger", 32.0f));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	ITrigger::SlayEd_QueryDrawInfo(dList);
}
























INSTANCE_IMPLEMENT(ITriggerBound, ITrigger) // FUNCTION: SHH 0x104e0a70 // FUNCTION: SHH 0x104e0a80 // FUNCTION: SHH 0x104e0a90 // FUNCTION: SHH 0x104e0aa0 // FUNCTION: SHH 0x104e0ab0









// Starts with all exit, facing and occupancy options off and a facing threshold of 90 degrees.
ITriggerBound::ITriggerBound() : m_triggerUponExit(false), m_untriggerUponExit(false), m_bRetestAfterWait(false), m_NoTriggerWhenOccupied(false), m_OccupantId(0), m_bTriggerWhenFacing(false), m_fFacingDotCompare(90.0f) // FUNCTION: SHH 0x104e0af0
{
	managerFlags |= MANAGERFLAG_UNK40;
}

// Nothing to release beyond the members.
ITriggerBound::~ITriggerBound() // FUNCTION: SHH 0x104e0bc0
{
}

// Creates the trigger volume, turns gravity off and turns the facing threshold from degrees into a cosine.
bool ITriggerBound::Init() // FUNCTION: SHH 0x104e0c20
{
	m_enableGravity = false;
	if (!ITrigger::Init())
		return false;

	m_boundproperties.m_matrix.Set(Mtx_GetWorld());
	m_boundproperties.CreateBounds(this);


	m_fFacingDotCompare = MCos(static_cast<float>(m_fFacingDotCompare * DEGREES_TO_RADIANS));

	return true;
}

// Builds the physics volume (cylinder, sphere or box) and attaches it to the object. Bound type 0 makes a
// phantom, which only detects touches; bound type 1 makes a fixed rigid body. Spheres and boxes are raised so
// that they rest on the offset point.
void BoundDescriptor::CreateBounds(IObject* pAttachedTo) // FUNCTION: SHH 0x104e0d30
{
	switch (m_boundShape)
	{
	case 0:
		{
			TMatrix4 mtx(m_matrix);
			mtx.ry.Set(0.0f, 1.0f, 0.0f);
			mtx.rx = mtx.ry % mtx.rz;
			mtx.rx.Normalize();
			mtx.rz = mtx.rx % mtx.ry;
			m_matrix.Set(mtx);
		}
		break;
	}

	physics::InitPhysics(pAttachedTo, physics::TObjectParams());

	physics::TShape boundshape(0);
	switch (m_boundShape)
	{
	case 0:
		boundshape = physics::CreateShape(physics::TCylinderProps(m_radius, m_height), physics::TShapeProps());
		break;
	case 1:
		boundshape = physics::CreateShape(physics::TSphereProps(m_radius), physics::TShapeProps());
		break;
	case 2:
		boundshape = physics::CreateShape(physics::TBoxProps(TVector(m_length * 0.5, m_height * 0.5, m_width * 0.5)), physics::TShapeProps());
		break;
	}

	if (m_boundType == 0)
	{
		physics::TPhantomProps PhantomProps(m_physclass);
		switch (m_boundShape)
		{
		case 0:
			PhantomProps.m_offset = m_offset;
			break;
		case 1:
			PhantomProps.m_offset = m_offset;
			PhantomProps.m_offset.y += m_radius;
			break;
		case 2:
			PhantomProps.m_offset = m_offset;
			PhantomProps.m_offset.y += m_height * 0.5;
			break;
		}
		physics::collision::CreatePhantom(pAttachedTo, PhantomProps, boundshape);
	}
	else if (m_boundType == 1)
	{
		physics::TRigidBodyProps RigidProps(m_physclass);
		RigidProps.m_motionType = physics::TRigidBodyProps::Fixed;
		RigidProps.m_data.m_options = physics::TRigidBodyData::CalculateMass;
		switch (m_boundShape)
		{
		case 0:
			RigidProps.m_offset = m_offset;
			break;
		case 1:
			RigidProps.m_offset = m_offset;
			RigidProps.m_offset.y += m_radius;
			break;
		case 2:
			RigidProps.m_offset = m_offset;
			RigidProps.m_offset.y += m_height * 0.5;
			break;
		}
		physics::collision::CreateRigidBody(pAttachedTo, RigidProps, boundshape);
	}
}



































































































































































// Shows the trigger volume with handles for resizing it, the icon, and green lines to the objects that are
// triggered on exit.
void ITriggerBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104e1520
{
	dList.Add(new TInstRenderDataTriggerBoundHandler(this));
	dList.Add(new TInstRenderDataSprite(GetIconName(), 32.0f));
	for (int i = 0, Count = m_dTriggerUponExitList.Length(); i < Count; ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dTriggerUponExitList[i], TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
	ITrigger::SlayEd_QueryDrawInfo(dList);
}



// Exposes the shape and size of the trigger volume, what happens on exit, the facing and occupancy conditions
// and the retest after a wait.
void ITriggerBound::Prop_Serialize() // FUNCTION: SHH 0x104e1820
{
	Parent::Prop_Serialize();

	const char* pDescBounds[] =
	{
		"Cylinder",
		"Sphere",
		"Box",
		"NONE",
		0
	};

	GetClassScriptDef()->Prop_AddFlt("Radius", m_boundproperties.m_radius, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Height", m_boundproperties.m_height, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Width", m_boundproperties.m_width, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Length", m_boundproperties.m_length, 0, 1.0f, 1e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Retest for Trigger After Wait", m_bRetestAfterWait, 0)->SetHelpText("If True, and if 'Wait Trigger Again' is not zero, then at the end of a wait interval this class will trigger if touching something that can activate it.");
	GetClassScriptDef()->Prop_AddBool("Trigger upon exit?", m_triggerUponExit, 0);
	GetClassScriptDef()->Prop_AddBool("UnTrigger upon exit?", m_untriggerUponExit, 0);
	GetClassScriptDef()->Prop_AddBool("No trigger when occupied?", m_NoTriggerWhenOccupied, 0)->SetHelpText("If true no one can trigger an occupied bound until it becomes unoccupied.");
	GetClassScriptDef()->Prop_AddBool("Trigger When Facing", m_bTriggerWhenFacing, 0)->SetHelpText("Trigger only when that character is facing withing 90 degrees of the facing direction of this object")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Facing Degree Threshold", m_fFacingDotCompare, 0, -1e38f, 1e38f)->SetHelpText("The degree threshold that determines if character is aligned to facing or not.");
	GetClassScriptDef()->Prop_AddInstPtrList("Objects to trigger on exit.", m_dTriggerUponExitList, 32, 0)->SetHelpText("This list of objects will receive a trigger when exiting a bound.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddDrp("Bound Type", m_boundproperties.m_boundShape, 0, pDescBounds, 4)->SetHelpText("Determines what geometry to use as the trigger area.")->nSlayEdPropType = 2;
}
// Passes the touching object on to HandleTouch().
void ITriggerBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x104e1b00
{
	HandleTouch(params.m_pObject);
}
// Fires if the object may set it off. Facing the trigger's way and an empty bound are optional conditions.
void ITriggerBound::HandleTouch(IObject* pObject) // FUNCTION: SHH 0x104e1b30
{
	if (!CanObjectCauseTrigger(pObject))
		return;

	if (CanTrigger(false))
	{
		if (m_NoTriggerWhenOccupied)
		{
			if (m_OccupantId)
				return;

			m_OccupantId = pObject->GetID();
		}

		if (m_bTriggerWhenFacing)
		{
			if ((Mtx_GetWorld().rz ^ pObject->Mtx_GetWorld().rz) < m_fFacingDotCompare)
				return;
		}
		m_pPreviousTrigger = pObject;
		Trigger();
	}
}

// Runs the exit actions. If occupancy matters, it waits until the last touching object has left.
void ITriggerBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x104e1c40
{
	if (!CanObjectCauseTrigger(params.m_pObject))
		return;

	if (m_NoTriggerWhenOccupied)
	{
		if (m_OccupantId == params.m_pObject->GetID())
		{
			m_OccupantId = 0;
			bool bFound = false;
			for (int i = 0; i < m_dTouching.Length(); ++i)
			{
				if (params.m_pObject->GetID() != m_dTouching[i].objectId)
				{
					bFound = true;
					m_OccupantId = m_dTouching[i].objectId;
					break;
				}
			}
			if (bFound)
				return;
		}
		else
		{
			return;
		}
	}

	if (m_triggerUponExit)
	{
		if (m_bTriggerWhenFacing && (Mtx_GetWorld().rz ^ params.m_pObject->Mtx_GetWorld().rz) < m_fFacingDotCompare)
			return;
		m_pPreviousTrigger = params.m_pObject;
		Trigger();
	}

	if (m_untriggerUponExit)
	{
		m_pPreviousTrigger = params.m_pObject;
		UnTrigger();
	}

	for (int i = 0, len = m_dTriggerUponExitList.Length(); i < len; ++i)
		TriggerObject(m_dTriggerUponExitList[i]);
}











// Fires again after the delay for objects that still touch the trigger, if retesting is on. A trigger that may
// fire only once is not retested.
void ITriggerBound::WaitTriggerDelayEnded() // FUNCTION: SHH 0x104e1ec0
{
	if (m_bRetestAfterWait && !m_triggerOnlyOnce && m_waitTriggerDelay <= 0.0)
	{
		for (int i = 0; i < m_dTouching.Length(); ++i)
		{
			HandleTouch(TGO::GetObject(m_dTouching[i].objectId, false));
		}
	}
}

// Returns true if pObject matches the "Triggered By" settings and was not set off by this trigger itself.
bool ITriggerBound::CanObjectCauseTrigger(IObject* pObject) // FUNCTION: SHH 0x104e1f70
{
	if (ITrigger::L_TriggerSequenceContains(pObject, this))
		return false;

	if (pObject == TGO::GetPlayer() && m_triggeredBy.m_bPlayer)
		return true;

	if (rtti_cast<ICharacter>(pObject) && m_triggeredBy.m_bCharacters && pObject != TGO::GetPlayer())
		return true;

	if (rtti_cast<IPickup>(pObject) && m_triggeredBy.m_bPickups)
		return true;

	for (int i = 0; i < m_triggeredBy.m_dSpecificObjects.Length(); ++i)
	{
		if (pObject == m_triggeredBy.m_dSpecificObjects[i])
			return true;
	}

	return false;
}

// Returns 1 at the bound's centre, 0 from its edge on. Ignores rotation, offset and the raising of spheres.
float ITriggerBound::GetPointInBoundWeight(const TVector& point) // FUNCTION: SHH 0x104e20a0 // the parenthesised MathMax initialisers copy the result into each weight, as retail and the X360 _d build do
{
	TVector center(Mtx_GetPosition());
	switch (m_boundproperties.m_boundShape)
	{
	case 0:
		{
			center.y += m_boundproperties.m_height * 0.5;
			TVector offset = point - center;
			float radiusWeight = (MathMax(0.0f, 1.0f - offset.LengthHoriz() / m_boundproperties.m_radius));
			float heightWeight = (MathMax(0.0f, (float)(1.0 - MathAbs(offset.y) / (m_boundproperties.m_height * 0.5))));
			return MathMin(radiusWeight, heightWeight);
		}
	case 1:
		{
			TVector offset = point - center;
			float weight = (MathMax(0.0f, 1.0f - offset.Length() / m_boundproperties.m_radius));
			return weight;
		}
	case 2:
		{
			center.y += m_boundproperties.m_height * 0.5;
			TVector offset = point - center;
			float xWeight = (MathMax(0.0f, (float)(1.0 - MathAbs(offset.x) / (m_boundproperties.m_length * 0.5))));
			float zWeight = (MathMax(0.0f, (float)(1.0 - MathAbs(offset.z) / (m_boundproperties.m_width * 0.5))));
			float yWeight = (MathMax(0.0f, (float)(1.0 - MathAbs(offset.y) / (m_boundproperties.m_height * 0.5))));
			return MathMin(xWeight, MathMin(zWeight, yWeight));
		}
	}
	return 0.0f;
}

// Returns the name of the sprite that marks the trigger in the editor.
const char* ITriggerBound::GetIconName() // FUNCTION: SHH 0x104e2660
{
	return "TriggerBound";
}




INSTANCE_IMPLEMENT(ITriggerVisible, ITrigger) // FUNCTION: SHH 0x104e2670 // FUNCTION: SHH 0x104e2680 // FUNCTION: SHH 0x104e2690 // FUNCTION: SHH 0x104e26a0 // FUNCTION: SHH 0x104e26b0


// Turns on ticking and starts with no delays, no action on leaving the view and one ray cast every second tick.
// The maximum viewable distance starts at 0, so the trigger can't fire until it is set.
ITriggerVisible::ITriggerVisible() : m_radius(0.0f), m_inViewportTimer(0.0f), m_outViewportTimer(0.0f), m_maxViewableDistance(0.0f), m_numberOfRayCasts(1), m_numberOfFramesBetweenRayCasts(1), m_bContinuous(false), m_bUnTriggerOnExit(false), m_bTriggerOnExit(false), m_timer(0.0f), m_bInView(false), m_bUseingTimer(false), m_numberOfFramesSinceRayCast(0) // FUNCTION: SHH 0x104e26f0
{
	managerFlags |= MANAGERFLAG_UNK8;
}
// Nothing to release beyond the members.
ITriggerVisible::~ITriggerVisible() // FUNCTION: SHH 0x104e27e0
{
}

// Fires when the object comes into view: in the frustum, within the maximum distance and with a clear line to
// the camera. Can also act when it leaves the view, keep firing while seen, or delay either.
void ITriggerVisible::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104e2800
{
	ITrigger::Tick(params);
	bool bWasInView = m_bInView;
	TVector position(Mtx_GetWorld().rl);
	m_bInView = TGO::InViewFrustum(position, m_radius);

	if (m_bInView)
	{
		IObject* pCamera = TGO::GetCamera();
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (!pCamera || !pPlayer)
		{
			m_bInView = false;
		}
		else if (m_numberOfFramesBetweenRayCasts <= m_numberOfFramesSinceRayCast)
		{
			m_numberOfFramesSinceRayCast = 0;
			TMatrix4 cameraMat(pCamera->Mtx_GetWorld());
			TMatrix4 playerMat(pPlayer->Mtx_GetWorld());

			TVector dir = position - cameraMat.rl;
			float distance = dir.Normalize();

			if (distance > m_maxViewableDistance)
			{
				m_bInView = false;
			}
			else if (MathIsEqual(0.0f, m_radius, 0.01f))
			{
				TCollision collision;
				IObject* pObject = NULL;
				TArray<IObject*> ignoreList;
				ignoreList.Add(pPlayer);
				if (pPlayer->pCapsules)
					ignoreList.Add(pPlayer->pCapsules);
				if (TGO::TestCollision_LineTrace(collision, cameraMat.rl, position, 0.0f, 0x6001c, &pObject, &ignoreList))
					m_bInView = false;
			}
			else
			{
				TVector right = dir % cameraMat.ry;
				right.Normalize();

				bool bVisible = false;
				for (int i = 0; i < m_numberOfRayCasts && !bVisible; ++i)
				{
					float fX = TGO::RandInRange(0.0f, 1.0f);
					float fY = 1.0 - fX;
					if (TGO::RandInt(2) > 0)
						fX *= -1.0;
					if (TGO::RandInt(2) > 0)
						fY *= -1.0;

					float fRadius = TGO::RandInRange(0.0f, m_radius);
					TVector testPosition = (((right * fX) + (cameraMat.ry * fY)) * fRadius) + position;
					if (IStandard->base.pIF->pDynamicParams->bTriggerVisibleDebugRender)
						TRnd3DPrim::Sphere(testPosition, distance * 0.005f, TRGBA(0.99f, 0.0f, 1.0f, 0.0f), 6, 6, false, true, TRndScene::GetDefaultWorldListID());

					TCollision collision;
					IObject* pObject = NULL;
					TArray<IObject*> ignoreList;
					ignoreList.Add(pPlayer);
					if (pPlayer->pCapsules)
						ignoreList.Add(pPlayer->pCapsules);
					if (!TGO::TestCollision_LineTrace(collision, cameraMat.rl, testPosition, 0.0f, 0x6001c, &pObject, &ignoreList))
						bVisible = true;
				}
				m_bInView = bVisible;
			}
		}
		else
		{
			m_bInView = bWasInView;
			++m_numberOfFramesSinceRayCast;
		}
	}
	else
	{
		++m_numberOfFramesSinceRayCast;
	}

	if (m_bInView && !bWasInView)
	{
		if (m_inViewportTimer > 0.0)
		{
			m_bUseingTimer = true;
			m_timer = 0.0f;
		}
		else
		{
			Trigger();
		}
	}
	else if (!m_bInView && bWasInView && m_bUnTriggerOnExit)
	{
		if (m_outViewportTimer > 0.0)
		{
			m_bUseingTimer = true;
			m_timer = 0.0f;
		}
		else
		{
			if (m_bTriggerOnExit)
				Trigger();
			else
				UnTrigger();
		}
	}
	else if (!m_bUseingTimer && m_bInView && m_bContinuous)
	{
		Trigger();
	}

	if (m_bUseingTimer)
	{
		if (m_bInView && m_timer > m_inViewportTimer)
		{
			Trigger();
			m_bUseingTimer = false;
		}
		else if (!m_bInView && m_timer > m_outViewportTimer)
		{
			if (m_bTriggerOnExit)
				Trigger();
			else
				UnTrigger();
			m_bUseingTimer = false;
		}
		else
		{
			m_timer += params.elapsed;
		}
	}

	if (IStandard->base.pIF->pDynamicParams->bTriggerVisibleDebugRender)
		RenderBoundsDebug();
}





























// Exposes the radius and distance of the view test, its ray casts, the enter and exit delays, continuous firing
// and what happens on leaving the view.
void ITriggerVisible::Prop_Serialize() // FUNCTION: SHH 0x104e3430
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Radius", m_radius, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlt("Wait on enter timer", m_inViewportTimer, 0, 0.0f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Wait on exit timer", m_outViewportTimer, 0, 0.0f, 1.0e38f);
	GetClassScriptDef()->Prop_AddFlt("Maximum Viewable Distance", m_maxViewableDistance, 0, 0.0f, 1.0e38f);
	GetClassScriptDef()->Prop_AddInt("Number Of Ray Casts", m_numberOfRayCasts, 0, 0, 10);
	GetClassScriptDef()->Prop_AddBool("Trigger Continuously while in viewport?", m_bContinuous, 0);
	GetClassScriptDef()->Prop_AddBool("UnTrigger On Exit?", m_bUnTriggerOnExit, 0);
	GetClassScriptDef()->Prop_AddBool("Trigger On Exit?", m_bTriggerOnExit, 0);
	GetClassScriptDef()->Prop_AddInt("Number Of Frames  Between Ray Casts", m_numberOfFramesBetweenRayCasts, 0, 1, INT_MAX);
}

// Shows a red sphere with the trigger's radius and the icon, besides the usual trigger lines.
void ITriggerVisible::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104e35f0
{
	dList.Add(new TInstRenderDataSphere(TVector::ZERO, m_radius, TRGB(TRGBA(1.0f, 1.0f, 0.0f, 0.0f))));
	dList.Add(new TInstRenderDataSprite(GetIconName(), 32.0f));
	ITrigger::SlayEd_QueryDrawInfo(dList);
}

// Uses the same editor sprite as the bound trigger.
const char* ITriggerVisible::GetIconName() // FUNCTION: SHH 0x104e3840
{
	return "TriggerBound";
}
// Draws the radius as a half-transparent red sphere for debugging, or a sphere of radius 1 if none is set.
void ITriggerVisible::RenderBoundsDebug() // FUNCTION: SHH 0x104e3850
{
	if (m_radius <= 0.0)
	{
		TRnd3DPrim::Sphere(Mtx_GetWorld().rl, 1.0f, TRGBA(0.5f, 1.0f, 0.0f, 0.0f), 6, 6, false, false, TRndScene::GetDefaultWorldListID());
	}
	else
	{
		TRnd3DPrim::Sphere(Mtx_GetWorld().rl, m_radius, TRGBA(0.5f, 1.0f, 0.0f, 0.0f), 6, 6, false, false, TRndScene::GetDefaultWorldListID());
	}
}






INSTANCE_IMPLEMENT(ITriggerAnimChanger, ITrigger) // FUNCTION: SHH 0x104e3960 // FUNCTION: SHH 0x104e3970 // FUNCTION: SHH 0x104e3980 // FUNCTION: SHH 0x104e3990 // FUNCTION: SHH 0x104e39a0
// Starts with the "Idle" sequence as the target and no tween time.
ITriggerAnimChanger::ITriggerAnimChanger() // FUNCTION: SHH 0x104e39e0
{
	sequenceToSwitchTo = "Idle";
	tweenTime = 0.0f;
}
ITriggerAnimChanger::~ITriggerAnimChanger() // FUNCTION: SHH 0x104e3a70
{
}
// Shows the "AnimChanger" sprite besides the usual trigger lines.
void ITriggerAnimChanger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104e3ad0
{
	dList.Add(new TInstRenderDataSprite("AnimChanger", 32.0f));
	ITrigger::SlayEd_QueryDrawInfo(dList);
}
// Reports the target sequence as used by each character in the object list.
void ITriggerAnimChanger::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x104e3bf0
{
	Parent::GatherSequences(pSequences);
	for (int i = 0; i < dTriggerInstance.Length(); ++i)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(dTriggerInstance[i].GetPtr());
		if (pCharacter)
		{
			pSequences->Mesh_Begin(pCharacter);
			pSequences->Mesh_InsertSequence(*sequenceToSwitchTo);
			pSequences->Mesh_End();
		}
	}
}
// Exposes the sequence to switch to and the tween time.
void ITriggerAnimChanger::Prop_Serialize() // FUNCTION: SHH 0x104e3ca0
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddStr("Target Sequence", sequenceToSwitchTo, 0);
	GetClassScriptDef()->Prop_AddFlt("Tween Seconds", tweenTime, 0, 0.0f, 1.0e38f);
}
// Applies the trigger action and, if the object is a character, switches it to the target sequence.
void ITriggerAnimChanger::TriggerObject(IObject* pObj) // FUNCTION: SHH 0x104e3d20
{
	Parent::TriggerObject(pObj);

	ICharacter* pCharacter = rtti_cast<ICharacter>(pObj);
	if (pCharacter)
	{
		pCharacter->TriggerToSequence(this, *sequenceToSwitchTo, tweenTime, 0, false, 1.0f, false);
	}
	else
	{
		TGMMeshSpec* pSpecs;
		TGMMesh* pMeshes;
		pObj->Mesh_Get(pSpecs, pMeshes);
		// The PC build retains the mesh query from the editor path.
	}
}












INSTANCE_IMPLEMENT(IFilterCounter, ITrigger) // FUNCTION: SHH 0x104e3da0 // FUNCTION: SHH 0x104e3db0 // FUNCTION: SHH 0x104e3dc0 // FUNCTION: SHH 0x104e3dd0 // FUNCTION: SHH 0x104e3de0
// Starts in numeric mode with a count of 2 and without logging.
IFilterCounter::IFilterCounter() // FUNCTION: SHH 0x104e3e20
{
	managerFlags |= MANAGERFLAG_UNK80;
	filterCounter = 2;
	m_allowRepeatedSources = false;
	m_bLogCount = false;
	m_bNumericMode = true;
}
IFilterCounter::~IFilterCounter() // FUNCTION: SHH 0x104e3ec0
{
}
void IFilterCounter::Prop_Serialize() // FUNCTION: SHH 0x104e3f20
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInt("Filter Counter", filterCounter, 0, INT_MIN, INT_MAX)->SetHelpText("When I have been triggered this many times, I will trigger my trigger targets");
	GetClassScriptDef()->Prop_AddBool("Allow repeated sources?", m_allowRepeatedSources, 0)->SetHelpText("This will allow _multiple_ triggers from the same source object to add to the total");
	GetClassScriptDef()->Prop_AddBool("Log Count?", m_bLogCount, 0)->SetHelpText("Set true to get UI messages at each count.");
	GetClassScriptDef()->Prop_AddBool("Numeric Mode", m_bNumericMode, 0)->SetHelpText("When true, 'Allow repeated sources?' will be TRUE and also untriggering will be able to increase the filter count above the value set in SlayEd.");
}

// Counts down and fires at 0; outside numeric mode, fires when enough sources have triggered it.
void IFilterCounter::Trigger() // FUNCTION: SHH 0x104e4010
{
	IObject* pObject = m_pPreviousTrigger;
	if (m_bNumericMode)
	{
		if (filterCounter > 0)
		{
			filterCounter = MathMax(0, filterCounter - 1);
			if (filterCounter == 0)
				ITrigger::Trigger();
			if (m_bLogCount)
			{
				TString strMsg("%s: Filter Count: %i", m_instanceName.ToCharPtr(), filterCounter);
				TGO::UIMessage(strMsg, false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
				Log(strMsg);
			}
		}
	}
	else
	{
		if (m_allowRepeatedSources || !dListTriggeredBy.Contains(pObject->GetID()))
		{
			dListTriggeredBy.Add(pObject->GetID());
			int nTriggeredBy = dListTriggeredBy.Length();
			if (nTriggeredBy == filterCounter)
				ITrigger::Trigger();
			if (m_bLogCount)
			{
				TString strMsg("%s: Filter Count: %i / %i", m_instanceName.ToCharPtr(), nTriggeredBy, filterCounter);
				TGO::UIMessage(strMsg, false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
				Log(strMsg);
			}
		}
	}
}
// Undoes one count: adds 1 in numeric mode, otherwise forgets the last source. Targets get no untrigger.
void IFilterCounter::UnTrigger() // FUNCTION: SHH 0x104e4320
{
	if (m_bNumericMode)
	{
		filterCounter++;
		if (m_bLogCount)
		{
			TString strMsg("%s: Filter Count: %i", m_instanceName.ToCharPtr(), filterCounter);
			TGO::UIMessage(strMsg, false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
			Log(strMsg);
		}
	}
	else if (dListTriggeredBy.Length() != 0)
	{
		dListTriggeredBy.Remove(dListTriggeredBy.Length() - 1);
		if (m_bLogCount)
		{
			TString strMsg("%s: Filter Count: %i", m_instanceName.ToCharPtr(), filterCounter);
			TGO::UIMessage(strMsg, false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
			Log(strMsg);
		}
	}
}










// Shows the "Filter_Counter" sprite besides the usual trigger lines.
void IFilterCounter::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104e4580
{
	dList.Add(new TInstRenderDataSprite("Filter_Counter", 32.0f));
	ITrigger::SlayEd_QueryDrawInfo(dList);
}

// Adds the filter count to the object's debug text in one of the watch modes.
bool IFilterCounter::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x104e46a0
{
	bool bReturn = Parent::GetDebugWatchInfo(dList, mode, worldOrigin);
	switch (mode)
	{
	case WATCHMODE_UNK12:
		{
			TWatchText aText;
			aText.color.Set(0xffffffff);
			aText.string.Set("Filter Count = %d", filterCounter);
			dList.Add(aText);
			bReturn = true;
		}
		break;
	}
	return bReturn;
}




// Also saves or loads the filter count and the ids of the sources counted so far.
bool IFilterCounter::SerializeSaveGame(TArchive& aArchive) // FUNCTION: SHH 0x104e4750
{
	if (!Parent::SerializeSaveGame(aArchive))
		return false;
	aArchive << filterCounter;
	aArchive << dListTriggeredBy;

	return true;
}
// Also saves or loads the filter count, but not the counted sources. Returns false after an archive error.
bool IFilterCounter::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x104e47b0
{
	Parent::SerializePersistentData(aArchive);
	aArchive << filterCounter;
	return aArchive.errorMessage == 0;
}




INSTANCE_IMPLEMENT(ITriggerMessage, ITrigger) // FUNCTION: SHH 0x104e47f0 // FUNCTION: SHH 0x104e4800 // FUNCTION: SHH 0x104e4810 // FUNCTION: SHH 0x104e4820 // FUNCTION: SHH 0x104e4830
// Starts with no extra display time.
ITriggerMessage::ITriggerMessage() // FUNCTION: SHH 0x104e4870
{
	m_additionalDisplayTime = 0.0f;
}
void ITriggerMessage::Trigger() // FUNCTION: SHH 0x104e48e0
{
	Parent::Trigger();

	TString special;
	IObject* pTOS = m_pPreviousTrigger;
	if (m_specialTag.Length())
		special.Set(" (%s)", *m_specialTag);
	TString display("(* Trigger Event *)%s, TRIGGER, triggered by object of type '%s', id 0x%08X", *special, pTOS->GetScriptName(), pTOS->id);
	TGO::UIMessage(*display, false, m_additionalDisplayTime + 10.0, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
}
void ITriggerMessage::UnTrigger() // FUNCTION: SHH 0x104e4a20
{
	Parent::UnTrigger();

	TString special;
	IObject* pTOS = m_pPreviousTrigger;
	if (m_specialTag.Length())
		special.Set(" (%s)", *m_specialTag);
	TString display("(* Trigger Event *)%s, UN-TRIGGER, triggered by object of type '%s', id 0x%08X", *special, pTOS->GetScriptName(), pTOS->id);
	TGO::UIMessage(*display, false, m_additionalDisplayTime + 10.0, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
}
// Exposes the tag shown in the message and the extra display time.
void ITriggerMessage::Prop_Serialize() // FUNCTION: SHH 0x104e4b60
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddStr("Message tag", m_specialTag, 0);
	GetClassScriptDef()->Prop_AddFlt("Extra display time", m_additionalDisplayTime, 0, 0.0f, 100.0f)->SetHelpText("The trigger event message will be displayed for this many additional seconds");
}


// Exposes who may set off a trigger: the player, other characters, pickups and a list of specific objects.
void TTriggerGroup::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104e4be0
{
	pScriptDef->Prop_AddBool("Characters?", m_bCharacters, 0)->SetHelpText("If true, any character other than the player can trigger.");
	pScriptDef->Prop_AddBool("Player?", m_bPlayer, 0)->SetHelpText("If true, the player can trigger.");
	pScriptDef->Prop_AddBool("Pickups?", m_bPickups, 0)->SetHelpText("If true, any pickup can trigger.");
	pScriptDef->Prop_AddInstPtrList("Triggered By", m_dSpecificObjects, 256, 0)->SetHelpText("Any object in this list will trigger.");
}







// By default, starts the cinematic from time 0 at normal speed and leaves its looping alone.
TCinematicTriggerData::TCinematicTriggerData() // FUNCTION: SHH 0x104e4c90
{
	m_pObject = 0;
	m_nTriggerFlags = CINETRIGGER_START | CINETRIGGER_SET_TIME | CINETRIGGER_SET_TIME_SCALE;
	m_bStartAtFirstEventTime = false;
	m_fCineStartTime = 0.0f;
	m_fCineTimeScale = 1.0f;
	m_bLoop = false;
}
// Exposes the target objects, the actions to take, and the cinematic's name, start time, speed and looping.
void TCinematicTriggerData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104e4d60
{
	pScriptDef->Prop_AddInstPtr("Object", m_pObject, 2);
	pScriptDef->Prop_AddInstPtrList("Objects", m_dObject, 16, 0);

	pScriptDef->Prop_AddFlg_Begin_("Actions", (unsigned int&)m_nTriggerFlags, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddFlgBit("Start Cinematic", (unsigned int&)m_nTriggerFlags, 0, CINETRIGGER_START)->SetHelpText("If set to False, it will Stop any running cinematics on the object.");
	pScriptDef->Prop_AddFlgBit("Location Relative", (unsigned int&)m_nTriggerFlags, 0, CINETRIGGER_RELATIVE)->SetHelpText("Plays the cinematic relative to its current position (opposed to playing it exactly where it appeared in the editor).");
	pScriptDef->Prop_AddFlgBit("Set Time", (unsigned int&)m_nTriggerFlags, 0, CINETRIGGER_SET_TIME);
	pScriptDef->Prop_AddFlgBit("Set Time Scale", (unsigned int&)m_nTriggerFlags, 0, CINETRIGGER_SET_TIME_SCALE);
	pScriptDef->Prop_AddFlgBit("Set Loop On/Off", (unsigned int&)m_nTriggerFlags, 0, CINETRIGGER_SET_LOOP);
	pScriptDef->Prop_AddFlg_End();

	pScriptDef->Prop_AddStr("Cinematic Name", m_strCinematic, 0);
	pScriptDef->Prop_AddBool("Start at First Event Time", m_bStartAtFirstEventTime, 0)->SetHelpText("If true, cinematic will be started at the time of the first event.");
	pScriptDef->Prop_AddFlt("Start Time", m_fCineStartTime, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Time scale", m_fCineTimeScale, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddBool("Loop On/Off", m_bLoop, 0)->SetHelpText("If the 'Set Loop On/Off' flag is set, then the cinematic will be set to loop or not loop according to this value.");
}




INSTANCE_IMPLEMENT(ITriggerCinematics, IEntity) // FUNCTION: SHH 0x104e4f90 // FUNCTION: SHH 0x104e4fa0 // FUNCTION: SHH 0x104e4fb0 // FUNCTION: SHH 0x104e4fc0 // FUNCTION: SHH 0x104e4fd0
// Starts with no items.
ITriggerCinematics::ITriggerCinematics() // FUNCTION: SHH 0x104e5010
{
}

// Nothing to release beyond the members.
ITriggerCinematics::~ITriggerCinematics() // FUNCTION: SHH 0x104e5070
{
}
// Exposes a list of up to 16 items, each with its objects, cinematic and actions.
void ITriggerCinematics::Prop_Serialize() // FUNCTION: SHH 0x104e50d0
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddGrpList_("Items", m_dData, 16, 0, __FILE__, __LINE__);
}

// After loading, moves each item's single object to its object list and sets the old field to -1.
void ITriggerCinematics::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x104e5130
{
	IObject::Serialize(aArchive);
	if (aArchive.IsReading())
	{
		for (int i = 0; i < m_dData.Length(); ++i)
		{
			// NOTE: Original pointer-as-signed-int check and (IObject*)-1 sentinel assignment.
			if ((int)m_dData[i].m_pObject.GetPtr() > 0)
			{
				m_dData[i].m_dObject.Add(m_dData[i].m_pObject);
				m_dData[i].m_pObject = (IObject*)-1;
			}
		}
	}
}
void ITriggerCinematics::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x104e5240
{
	dList.Add(new TInstRenderDataSprite("TriggerCinematics", 32.0f));
	for (int i = 0; i < m_dData.Length(); ++i)
	{
		for (int j = 0; j < m_dData[i].m_dObject.Length(); ++j)
		{
			if (m_dData[i].m_dObject[j])
				dList.Add(new TInstRenderDataLink(this, m_dData[i].m_dObject[j], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
		}
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
}












// Starts or stops the cinematics of every item on each of its objects.
void ITriggerCinematics::Trigger() // FUNCTION: SHH 0x104e5570
{
	for (int i = 0; i < m_dData.Length(); ++i)
	{
		for (int j = 0; j < m_dData[i].m_dObject.Length(); ++j)
		{
			DoTrigger(m_dData.At(i), j);
		}
	}
}

// Starts or stops the cinematic on one object, unless a director controls it. Ignores CINETRIGGER_RELATIVE.
void ITriggerCinematics::DoTrigger(const TCinematicTriggerData& aData, int nObjectIndex) // FUNCTION: SHH 0x104e5600
{
	IObject* pObject = aData.m_dObject[nObjectIndex];
	if (pObject && !pObject->Disabled() && pObject->Cine_GetState() != CINESTATE_DIRECTOR_PLAYING)
	{
		if (!(aData.m_nTriggerFlags & CINETRIGGER_START))
		{
			pObject->Cine_Play(CINESTATE_STOP, false);
			return;
		}
		float fTime = pObject->Cine_GetTime();
		if (aData.m_nTriggerFlags & CINETRIGGER_SET_TIME_SCALE)
			pObject->Cine_SetTimeScale(aData.m_fCineTimeScale);
		IObject::GlobalSendTrigger(pObject, false, this, true, &aData.m_strCinematic, true);
		if (aData.m_nTriggerFlags & CINETRIGGER_SET_TIME)
		{
			float fStartTime = aData.m_fCineStartTime;
			if (aData.m_bStartAtFirstEventTime)
			{
				TCinematics* pCines = pObject->m_pCinematics;
				TCinematic* pCine = pCines->GetCinematic(pCines->Find(aData.m_strCinematic.GetBufPtr()));
				if (pCine)
					fStartTime = pCine->GetFirstEventTime();
			}
			pObject->Cine_SetTime(fStartTime);
		}
		else
		{
			pObject->Cine_SetTime(fTime);
		}
		if (aData.m_nTriggerFlags & CINETRIGGER_SET_LOOP)
			pObject->m_pCinematics->GetCurrentCinematic()->SetLooping(aData.m_bLoop);
	}
}




















INSTANCE_IMPLEMENT(IInventoryTrigger, ITriggerBound) // FUNCTION: SHH 0x104e5790 // FUNCTION: SHH 0x104e57a0 // FUNCTION: SHH 0x104e57b0 // FUNCTION: SHH 0x104e57c0 // FUNCTION: SHH 0x104e57d0
IInventoryTrigger::IInventoryTrigger() // FUNCTION: SHH 0x104e5810
{
	m_triggerFlags |= TRIGGERFLAG_UNK40;
}
// Adds itself to its targets so the item gets triggered, but HandleStandardTrigger() asserts on that.
bool IInventoryTrigger::Init() // FUNCTION: SHH 0x104e5880
{
	if (!Parent::Init())
		return false;
	dTriggerInstance.Add(this);
	return true;
}
// Exposes the class of the inventory item that receives the trigger.
void IInventoryTrigger::Prop_Serialize() // FUNCTION: SHH 0x104e5910
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddClass("Item to be triggered", m_inventoryItem, 0, IPickup::GetRTTI())->SetHelpText("This is the inventory item which will receive the trigger");
}
// Untriggers the inventory item instead of pObj, if the object that set off this trigger carries one.
void IInventoryTrigger::UnTriggerObject(IObject* pObj) // FUNCTION: SHH 0x104e5980
{
	IObject* pTrigger = m_pPreviousTrigger;
	IPickup* pItem = GetInventoryItem(pTrigger);
	if (pItem)
		Parent::UnTriggerObject(pItem);
}
void IInventoryTrigger::TriggerObject(IObject* pObj) // FUNCTION: SHH 0x104e59d0
{
	IObject* pTrigger = m_pPreviousTrigger;
	IPickup* pItem = GetInventoryItem(pTrigger);
	if (pItem)
		Parent::TriggerObject(pItem);
}
// Returns the item of the configured class that pObj carries, or null if it has none or is no character.
IPickup* IInventoryTrigger::GetInventoryItem(IObject* pObj) // FUNCTION: SHH 0x104e5a20
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(pObj);
	IPickup* pItem = 0;
	if (pCharacter)
	{
		pItem = pCharacter->Inventory()->Find(m_inventoryItem);
	}
	return pItem;
}













// FUNCTION: SHH 0x104ebee0 ?CreateInstance@?$TScriptDefTemplate@UITrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec060 ?GetTypeInfo@?$TScriptDefTemplate@UITrigger@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec090 ?CreateDefaultInstance@?$TScriptDefTemplate@UITrigger@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec7b0 ?CreateInstance@?$TScriptDefTemplate@UITriggerBound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec930 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerBound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec960 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerBound@@@@MAEPAUIInstance@@XZ







// FUNCTION: SHH 0x104ea000 ??0?$TArray@UTCinematicTriggerData@@@@QAE@XZ

// FUNCTION: SHH 0x104ea080 ??1?$TArray@UTCinematicTriggerData@@@@UAE@XZ

// FUNCTION: SHH 0x104ea180 ?OnHeapSwitch@?$TArray@UTCinematicTriggerData@@@@UAEXXZ

// FUNCTION: SHH 0x104ea1c0 ?OnHeapReset@?$TArray@UTCinematicTriggerData@@@@UAEXXZ

// FUNCTION: SHH 0x104ea2d0 ?At@?$TArray@UTCinematicTriggerData@@@@QAEAAUTCinematicTriggerData@@H@Z

// FUNCTION: SHH 0x104ea3c0 ??$Destroy@PAUTCinematicTriggerData@@@opt@@YAXPAUTCinematicTriggerData@@0@Z

// FUNCTION: SHH 0x104eb430 ?SetLength@?$TArray@UTCinematicTriggerData@@@@QAEXHABUTCinematicTriggerData@@@Z

// FUNCTION: SHH 0x104eb570 ?Add@?$TArray@UTCinematicTriggerData@@@@QAEHABUTCinematicTriggerData@@@Z

// FUNCTION: SHH 0x104eb7a0 ?Remove@?$TArray@UTCinematicTriggerData@@@@QAE_NH@Z

// FUNCTION: SHH 0x104eb960 ?Erase@?$TArray@UTCinematicTriggerData@@@@QAEXPAUTCinematicTriggerData@@0@Z

// FUNCTION: SHH 0x104eba50 ?Expand@?$TArray@UTCinematicTriggerData@@@@AAEXH@Z

// FUNCTION: SHH 0x104ebaf0 ?MoveToNewBuffer@?$TArray@UTCinematicTriggerData@@@@AAEXXZ

// FUNCTION: SHH 0x104ebb70 ?SetAllocLength@?$TArray@UTCinematicTriggerData@@@@QAEXH@Z

// FUNCTION: SHH 0x104ebce0 ?Allocate@?$TArray@UTCinematicTriggerData@@@@CAPAUTCinematicTriggerData@@H@Z

// FUNCTION: SHH 0x104ea290 ??_G?$TArray@UTCinematicTriggerData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ea7b0 ??1?$TProperty_GroupList@UTCinematicTriggerData@@@@UAE@XZ

// FUNCTION: SHH 0x104ea840 ?GetTypeInfo@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ea870 ?IsTypeOf@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x104ea8f0 ?GetParentTypeInfo@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ea920 ?GetTypeName@?$TProperty_GroupList@UTCinematicTriggerData@@@@UAEPBDXZ

// FUNCTION: SHH 0x104ea940 ?NewProperty@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x104eaa20 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x104eaa50 ?GetValue@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBEPAUTCinematicTriggerData@@QAXF@Z

// FUNCTION: SHH 0x104eaaf0 ?SetValue@?$TProperty_GroupList@UTCinematicTriggerData@@@@UAEXPAXABQAUTCinematicTriggerData@@F@Z

// FUNCTION: SHH 0x104eabf0 ?SerializeList@?$TProperty_GroupList@UTCinematicTriggerData@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x104ead40 ?SerializeItem@?$TProperty_GroupList@UTCinematicTriggerData@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x104eada0 ?ConstrainItem@?$TProperty_GroupList@UTCinematicTriggerData@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x104eade0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x104eae90 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x104eaf60 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x104eafa0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z

// FUNCTION: SHH 0x104eafe0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x104eb040 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x104eb0c0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x104eb170 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTCinematicTriggerData@@@@QAX@Z

// FUNCTION: SHH 0x104eb1d0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTCinematicTriggerData@@QAXF@Z

// FUNCTION: SHH 0x104eb290 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x104eb810 ??$rtti_cast@U?$TProperty_GroupList@UTCinematicTriggerData@@@@@@YAPAU?$TProperty_GroupList@UTCinematicTriggerData@@@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x104e7870 ?GetTypeInfo@ITrigger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e78a0 ?GetParentTypeInfo@ITrigger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e78d0 ?GetTypeName@ITrigger@@UAEPBDXZ
// FUNCTION: SHH 0x104e78f0 ?IsEditorType@ITrigger@@UBE_NXZ
// FUNCTION: SHH 0x104e7900 ??_EITrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x104e7940 ??1TTriggerGroup@@QAE@XZ
// FUNCTION: SHH 0x104e7960 ??4TTriggerGroup@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104e7ac0 ?GetTypeInfo@ITriggerBound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e7af0 ?GetParentTypeInfo@ITriggerBound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e7b20 ?GetTypeName@ITriggerBound@@UAEPBDXZ
// FUNCTION: SHH 0x104e7b40 ?IsEditorType@ITriggerBound@@UBE_NXZ
// FUNCTION: SHH 0x104e7b50 ??_GITriggerBound@@UAEPAXI@Z
// FUNCTION: SHH 0x104e9730 ?GetTypeInfo@ITriggerVisible@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9760 ?IsTypeOf@ITriggerVisible@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104e9800 ?GetParentTypeInfo@ITriggerVisible@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9830 ?GetTypeName@ITriggerVisible@@UAEPBDXZ
// FUNCTION: SHH 0x104e9850 ?IsEditorType@ITriggerVisible@@UBE_NXZ
// FUNCTION: SHH 0x104e9860 ??_GITriggerVisible@@UAEPAXI@Z
// FUNCTION: SHH 0x104e98a0 ?GetTypeInfo@ITriggerAnimChanger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e98d0 ?IsTypeOf@ITriggerAnimChanger@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104e9970 ?GetParentTypeInfo@ITriggerAnimChanger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e99a0 ?GetTypeName@ITriggerAnimChanger@@UAEPBDXZ
// FUNCTION: SHH 0x104e99c0 ?IsEditorType@ITriggerAnimChanger@@UBE_NXZ
// FUNCTION: SHH 0x104e99d0 ??_GITriggerAnimChanger@@UAEPAXI@Z
// FUNCTION: SHH 0x104e9a10 ?GetTypeInfo@IFilterCounter@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9a40 ?IsTypeOf@IFilterCounter@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104e9ae0 ?GetParentTypeInfo@IFilterCounter@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9b10 ?GetTypeName@IFilterCounter@@UAEPBDXZ
// FUNCTION: SHH 0x104e9b30 ?IsEditorType@IFilterCounter@@UBE_NXZ
// FUNCTION: SHH 0x104e9b40 ??_GIFilterCounter@@UAEPAXI@Z
// FUNCTION: SHH 0x104e9b80 ?GetTypeInfo@ITriggerMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9bb0 ?IsTypeOf@ITriggerMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104e9c50 ?GetParentTypeInfo@ITriggerMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9c80 ?GetTypeName@ITriggerMessage@@UAEPBDXZ
// FUNCTION: SHH 0x104e9ca0 ?IsEditorType@ITriggerMessage@@UBE_NXZ
// FUNCTION: SHH 0x104e9cb0 ??_EITriggerMessage@@UAEPAXI@Z
// FUNCTION: SHH 0x104e9d30 ?GetTypeInfo@ITriggerCinematics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9d60 ?IsTypeOf@ITriggerCinematics@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104e9df0 ?GetParentTypeInfo@ITriggerCinematics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9e20 ?GetTypeName@ITriggerCinematics@@UAEPBDXZ
// FUNCTION: SHH 0x104e9e40 ?IsEditorType@ITriggerCinematics@@UBE_NXZ
// FUNCTION: SHH 0x104e9e50 ??_EITriggerCinematics@@UAEPAXI@Z
// FUNCTION: SHH 0x104e9e90 ?GetTypeInfo@IInventoryTrigger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9ec0 ?IsTypeOf@IInventoryTrigger@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104e9f60 ?GetParentTypeInfo@IInventoryTrigger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104e9f90 ?GetTypeName@IInventoryTrigger@@UAEPBDXZ
// FUNCTION: SHH 0x104e9fb0 ?IsEditorType@IInventoryTrigger@@UBE_NXZ
// FUNCTION: SHH 0x104e9fc0 ??_GIInventoryTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x104ec5e0 ?GetTypeInfo@ITriggerMulti@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec610 ?IsTypeOf@ITriggerMulti@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104ec6b0 ?GetParentTypeInfo@ITriggerMulti@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec6e0 ?GetTypeName@ITriggerMulti@@UAEPBDXZ
// FUNCTION: SHH 0x104ec700 ?IsEditorType@ITriggerMulti@@UBE_NXZ
// FUNCTION: SHH 0x104ec710 ??_GITriggerMulti@@UAEPAXI@Z

// FUNCTION: SHH 0x104ec280 ?CreateInstance@?$TScriptDefTemplate@UITriggerMulti@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ec400 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerMulti@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ec430 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerMulti@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ecb50 ?CreateInstance@?$TScriptDefTemplate@UITriggerVisible@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104eccd0 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerVisible@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ecd00 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerVisible@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ecef0 ?CreateInstance@?$TScriptDefTemplate@UITriggerAnimChanger@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ed070 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerAnimChanger@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ed0a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerAnimChanger@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ed290 ?CreateInstance@?$TScriptDefTemplate@UIFilterCounter@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ed410 ?GetTypeInfo@?$TScriptDefTemplate@UIFilterCounter@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ed440 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFilterCounter@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ed630 ?CreateInstance@?$TScriptDefTemplate@UITriggerMessage@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ed7b0 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerMessage@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104ed7e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerMessage@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104ed9d0 ?CreateInstance@?$TScriptDefTemplate@UITriggerCinematics@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104edb50 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerCinematics@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104edb80 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerCinematics@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104edd70 ?CreateInstance@?$TScriptDefTemplate@UIInventoryTrigger@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104edef0 ?GetTypeInfo@?$TScriptDefTemplate@UIInventoryTrigger@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104edf20 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInventoryTrigger@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104eb310 ??_G?$TProperty_GroupList@UTCinematicTriggerData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ea7d0 ??1TCinematicTriggerData@@QAE@XZ
// FUNCTION: SHH 0x104eb350 ??4TCinematicTriggerData@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104eb880 ??0TCinematicTriggerData@@QAE@ABU0@@Z

// FUNCTION: SHH 0x104ec230 ??_G?$TScriptDefTemplate@UITrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104ec760 ??_G?$TScriptDefTemplate@UITriggerMulti@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104ecb00 ??_G?$TScriptDefTemplate@UITriggerBound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104ecea0 ??_E?$TScriptDefTemplate@UITriggerVisible@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104ed240 ??_G?$TScriptDefTemplate@UITriggerAnimChanger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104ed5e0 ??_G?$TScriptDefTemplate@UIFilterCounter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104ed980 ??_E?$TScriptDefTemplate@UITriggerMessage@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104edd20 ??_G?$TScriptDefTemplate@UITriggerCinematics@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104ee0c0 ??_E?$TScriptDefTemplate@UIInventoryTrigger@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ea470 ??$Prop_AddGrpList__@UTCinematicTriggerData@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTCinematicTriggerData@@@@FG0H@Z

// FUNCTION: SHH 0x104eb3f0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ebd30 ??$UninitializedCopy@PAUTCinematicTriggerData@@PAU1@@opt@@YAXPAUTCinematicTriggerData@@00@Z
// FUNCTION: SHH 0x104ebdf0 ??$MoveOpt@PAUTCinematicTriggerData@@PAU1@@detail@opt@@YAXPAUTCinematicTriggerData@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x104e96f0 ??_GTInstRenderDataTriggerBoundHandler@@UAEPAXI@Z
inline TInstRenderDataTriggerBoundHandler::TInstRenderDataTriggerBoundHandler(ITriggerBound* pTriggerBound) // FUNCTION: SHH 0x104e7b90
{
	m_piTriggerBound = pTriggerBound;
	switch (m_piTriggerBound->m_boundproperties.m_boundShape)
	{
	case 0:
		{
			TInstRenderDataCylinder* pCyl = new TInstRenderDataCylinder(
				TVector(0.0f, 0.0f, 0.0f),
				TVector(0.0f, m_piTriggerBound->m_boundproperties.m_height, 0.0f),
				m_piTriggerBound->m_boundproperties.m_radius, 4, false);
			pCyl->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pCyl);

			TInstHandleDataPosition* pHandle1 = new TInstHandleDataPosition(TVector(m_piTriggerBound->m_boundproperties.m_radius, 0.0f, 0.0f));
			pHandle1->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle1);

			TInstHandleDataPosition* pHandle2 = new TInstHandleDataPosition(TVector(0.0f, m_piTriggerBound->m_boundproperties.m_height, 0.0f));
			pHandle2->m_nHandleAxis = 2;
			m_aInstHandleDataArray.Add(pHandle2);
		}
		break;
	case 1:
		{
			TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(
				TVector(0.0f, m_piTriggerBound->m_boundproperties.m_radius, 0.0f),
				m_piTriggerBound->m_boundproperties.m_radius);
			pSphere->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pSphere);

			TInstHandleDataPosition* pHandle = new TInstHandleDataPosition(TVector(m_piTriggerBound->m_boundproperties.m_radius, 0.0f, 0.0f));
			pHandle->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle);
		}
		break;
	case 2:
		{
			TInstRenderDataBox* pBox = new TInstRenderDataBox(
				TVector(m_piTriggerBound->m_boundproperties.m_length, m_piTriggerBound->m_boundproperties.m_height, m_piTriggerBound->m_boundproperties.m_width),
				true,
				TVector(0.0f, m_piTriggerBound->m_boundproperties.m_height * 0.5, 0.0f));
			pBox->originaAtBase = false;
			pBox->m_nFilter = RENDER_BOUND;
			m_aInstRenderDataArray.Add(pBox);

			TInstHandleDataPosition* pHandle1 = new TInstHandleDataPosition(TVector(m_piTriggerBound->m_boundproperties.m_length * 0.5, 0.0f, 0.0f));
			pHandle1->m_nHandleAxis = 1;
			m_aInstHandleDataArray.Add(pHandle1);

			TInstHandleDataPosition* pHandle2 = new TInstHandleDataPosition(TVector(0.0f, m_piTriggerBound->m_boundproperties.m_height, 0.0f));
			pHandle2->m_nHandleAxis = 2;
			m_aInstHandleDataArray.Add(pHandle2);

			TInstHandleDataPosition* pHandle3 = new TInstHandleDataPosition(TVector(0.0f, 0.0f, m_piTriggerBound->m_boundproperties.m_width * 0.5));
			pHandle3->m_nHandleAxis = 4;
			m_aInstHandleDataArray.Add(pHandle3);
		}
		break;
	}

	if (m_piTriggerBound->m_bTriggerWhenFacing)
		m_aInstRenderDataArray.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
}
// Applies a dragged editor handle to the bound's size (at least 1) and its outline. Always returns true.
inline bool TInstRenderDataTriggerBoundHandler::OnHandleUpdate(TInstHandleData* pInstHandleData) // FUNCTION: SHH 0x104e8fe0
{
	switch (m_piTriggerBound->m_boundproperties.m_boundShape)
	{
	case 0:
		{
			TInstRenderDataCylinder* pCyl = rtti_cast<TInstRenderDataCylinder>(m_aInstRenderDataArray[0]);
			switch (pInstHandleData->m_nHandleAxis)
			{
			case 1:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_piTriggerBound->m_boundproperties.m_radius = MathRange(1.0f, pPos->m_vPosition.Length(), 1.0e38f);
					pCyl->radius = m_piTriggerBound->m_boundproperties.m_radius;
				}
				break;
			case 2:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_piTriggerBound->m_boundproperties.m_height = MathRange(1.0f, pPos->m_vPosition.y, 1.0e38f);
					pCyl->v2.y = m_piTriggerBound->m_boundproperties.m_height;
				}
				break;
			}
		}
		break;
	case 1:
		{
			TInstRenderDataSphere* pSphere = rtti_cast<TInstRenderDataSphere>(m_aInstRenderDataArray[0]);
			TInstHandleDataPosition* pPosition = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
			m_piTriggerBound->m_boundproperties.m_radius = MathRange(1.0f, pPosition->m_vPosition.Length(), 1.0e38f);
			pSphere->radius = m_piTriggerBound->m_boundproperties.m_radius;
		}
		break;
	case 2:
		{
			TInstRenderDataBox* pBox = rtti_cast<TInstRenderDataBox>(m_aInstRenderDataArray[0]);
			switch (pInstHandleData->m_nHandleAxis)
			{
			case 1:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_piTriggerBound->m_boundproperties.m_length = MathRange(1.0f, (float)(pPos->m_vPosition.x * 2.0), 1.0e38f);
					pBox->vSize.x = m_piTriggerBound->m_boundproperties.m_length;
				}
				break;
			case 2:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_piTriggerBound->m_boundproperties.m_height = MathRange(1.0f, pPos->m_vPosition.y, 1.0e38f);
					pBox->vSize.y = m_piTriggerBound->m_boundproperties.m_height;
				}
				break;
			case 4:
				{
					TInstHandleDataPosition* pPos = rtti_cast<TInstHandleDataPosition>(pInstHandleData);
					m_piTriggerBound->m_boundproperties.m_width = MathRange(1.0f, (float)(pPos->m_vPosition.z * 2.0), 1.0e38f);
					pBox->vSize.z = m_piTriggerBound->m_boundproperties.m_width;
				}
				break;
			}
		}
		break;
	}
	return true;
}
