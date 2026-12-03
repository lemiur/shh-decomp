#include "StdDynArray.hpp"
#include <TPropertySystem.h>
#include "ITriggerSequence.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdSimple.h"
#include "../SequenceUsageTracker.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "IPoint.h"
#include "IPickup.h"


enum
{
	SEQUENCE_SEQUENTIAL,
	SEQUENCE_RANDOM,
	SEQUENCE_RANDOM_PICK_ALL
};





INSTANCE_IMPLEMENT(ITriggerSequence, IEntity) // FUNCTION: SHH 0x104f62b0 // FUNCTION: SHH 0x104f62c0 // FUNCTION: SHH 0x104f62d0 // FUNCTION: SHH 0x104f62e0 // FUNCTION: SHH 0x104f62f0





ITriggerSequence::ITriggerSequence() // FUNCTION: SHH 0x104f6330
{
	m_pCharacter = 0;
	m_mode = 0;
	m_loopCount = 0;
	m_loop = 1;
	m_bActive = false;
	managerFlags |= MANAGERFLAG_UNK8;
	m_lastAnimIndex = -1;
	m_bWaitingOnSequence = false;
	m_taskTick = 0;
	m_blockedInput = false;
	m_pTrigger = 0;
	m_bLog = false;
	m_pLaunchTarget = 0;
	m_bAutoWieldWeapon = true;
	m_weaponClass = TTypeInfoPrim();
	m_bStopAnimsIfEnemy = false;
	m_bTriggerWhenDead = false;
	Sleep_Allow(false);
}

ITriggerSequence::~ITriggerSequence() // FUNCTION: SHH 0x104f6590
{
}


bool ITriggerSequence::Init() // FUNCTION: SHH 0x104f6610
{
	if (!Parent::Init())
		return false;

	if (m_pCharacter && !rtti_cast<ICharacter>(m_pCharacter.GetPtr()) && !rtti_cast<IPointSpawnPlayer>(m_pCharacter.GetPtr()))
	{
		Warning(WARNING_LevelDesign, TString("ITriggerSequence (%d) not linked to character or spawn point.", GetID()));
		return false;
	}

	Ghost();

	return true;
}

void ITriggerSequence::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x104f6780
{
	for (int i = 0; i < m_dAnimations.Length(); i++)
		m_dAnimations.At(i).m_controller.Serialize();

	Parent::SerializeProperties(aArchive);
}
// STUB: SHH 0x104f67e0 // Needs the character sequence, homing and projectile transition helpers.




































































ICharacter* ITriggerSequence::GetCharacter() // STUB: SHH 0x104f6ef0 // Needs the inline IPointSpawnPlayer::GetPlayer body in IPoint.h.
{
	IPointSpawnPlayer* pSpawn = rtti_cast<IPointSpawnPlayer>(m_pCharacter.GetPtr());
	if (pSpawn) return pSpawn->GetPlayer();
	ICharacter* pCharacter = static_cast<ICharacter*>(m_pCharacter ? m_pCharacter.GetPtr() : TGO::GetPlayer());
	ASSERTMSG(pCharacter, TErrorString("ITriggerSequence can't get character."));
	return pCharacter;
}
void ITriggerSequence::Unlock() // FUNCTION: SHH 0x104f7010
{
	m_lastAnimIndex = -1;
	m_bActive = false;
	Ghost();
	SetInputState(true);
}

void ITriggerSequence::Lock() // FUNCTION: SHH 0x104f7050
{
	if (GetCharacter())
		GetCharacter()->LockToTriggerSequence(this);
}


void ITriggerSequence::SetInputState(bool bState) // FUNCTION: SHH 0x104f7080
{
	if (m_blockedInput != bState)
		return;

	m_blockedInput = !bState;

	if (GetCharacter() == TGO::GetPlayer())
		return;











	GetCharacter()->EnableAI(bState);
}


void ITriggerSequence::Finish() // STUB: SHH 0x104f70e0 // The log-call temporaries and character unlock sequence still differ.
{
	if (m_bLog)
		Log(TErrorString(TString("Finished ITriggerSequence for: %s", GetCharacter()->GetScriptName())));
	SetInputState(true);
	if (GetCharacter())
		GetCharacter()->LockToTriggerSequence(0);
	Unlock();
	if (m_pTrigger)
		SendTrigger(m_pTrigger, false);
}


void ITriggerSequence::UnTrigger() // STUB: SHH 0x104f7230 // The inline instance-pointer access emits an extra member adjustment.
{
	Finish();

	if (m_untriggerSequenceName.Length())
	{
		for (int i = 0; i < m_dAnimations.Length(); i++)
		{
			TAnimationEvent& event = m_dAnimations.At(i);
			ICharacter* pCharacter = rtti_cast<ICharacter>(event.m_pTrigger.GetPtr());
			if (pCharacter)
				pCharacter->TriggerToSequence(this, *m_untriggerSequenceName, 0.1f, 0, false, 1.0f, false);
		}
	}
}
void ITriggerSequence::PickNextSequence() // STUB: SHH 0x104f7300 // Verify the repeat checks and cycle-selection branches.
{

	if (m_lastAnimIndex != -1)
	{
		if (m_animLoopCount > 1)
		{
			m_animLoopCount--;
			ExecuteSequence(m_lastAnimIndex, true);
			return;
		}
		else if (m_animLoopCount == 0)
		{
			ExecuteSequence(m_lastAnimIndex, true);
			return;
		}
	}
	m_animCount++;

	if (m_animCount >= m_dAnimations.Length())
	{
		if (m_loopCount > 0)
		{
			m_loopCount--;
			if (m_loopCount <= 0)
			{
				Finish();
				return;
			}
		}

		ResetCycle();
		m_animCount++;
	}

	TArray<int> dUnused;

	switch (m_mode)
	{

	case SEQUENCE_SEQUENTIAL:
		if (m_lastAnimIndex + 1 >= m_dAnimations.Length())
			ResetCycle();
		ExecuteSequence(m_lastAnimIndex + 1, false);
		return;
	case SEQUENCE_RANDOM:
		ExecuteSequence(rand() % m_dAnimations.Length(), false);
		break;
	case SEQUENCE_RANDOM_PICK_ALL:
		for (int i = 0; i < m_dAnimations.Length(); i++)
		{
			bool bUsed = false;
			for (int n = 0; n < m_dExecutedSequences.Length(); n++)
			{
				if (m_dExecutedSequences.At(n) == i)
					bUsed = true;
			}
			if (!bUsed)
				dUnused.Add(i);
		}
		ExecuteSequence(dUnused.At(rand() % dUnused.Length()), false);
		break;
	default:
		ASSERTMSG(FALSE, TErrorString("Bad mode for ITriggerSequence."));
		break;
	}
}

// STUB: SHH 0x104f7680 // Needs the script character transition and enemy-acquisition accessors.

























void ITriggerSequence::InformLeavingSequence(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x104f7790
{
	SequenceCompleted();
}

void ITriggerSequence::InformLoopedSequence(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x104f77b0
{
	SequenceCompleted();
}


void ITriggerSequence::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104f77d0
{
	if (m_taskTick > 0)
	{
		m_taskTick--;
		if (!m_taskTick)
		{
			Ghost();
			m_bWaitingOnSequence = true;
		}
	}
	else
	{
		m_delay -= params.elapsed;

		if (m_delay <= 0.0)
		{
			Ghost();
			PickNextSequence();
		}
	}
}
void ITriggerSequence::ResetCycle() // FUNCTION: SHH 0x104f7880
{
	m_animCount = -1;
	m_dExecutedSequences.Clear();
	m_animLoopCount = 0;
	m_lastAnimIndex = -1;
	m_delay = 0.0f;
}


void ITriggerSequence::Trigger() // FUNCTION: SHH 0x104f78e0 // Verify the warning and health checks.
{
	if (m_dAnimations.Length() == 0)
	{
		TGO::UIMessage("ITriggerSequence doesn't have any animations. The format was changed from 1 animation to a list by Michel", false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return;
	}
	if (m_bActive)
		return;


	ICharacter* pCharacter = GetCharacter();
	if (!m_bTriggerWhenDead && (pCharacter->m_health.isDead || pCharacter->m_health.current == 0.0))

		return;



	ResetCycle();
	m_loopCount = m_loop;
	m_bActive = true;

	PickNextSequence();
}

// STUB: SHH 0x104f79d0 // Needs the editor render-data construction and object-link draw helpers.



























void ITriggerSequence::Prop_Serialize() // STUB: SHH 0x104f81c0 // The controller and animation property registration sequence still differs.
{
	Parent::Prop_Serialize();








	const char* modes[] = { "Sequential", "Random", "Random Pick All" };
	GetClassScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0)->SetHelpText("Link to the character.");
	GetClassScriptDef()->Prop_AddInstPtr("Trigger", m_pTrigger, 0)->SetHelpText("Trigger event when all cycles are completed.");
	GetClassScriptDef()->Prop_AddDrp("Order", m_mode, 0, modes, sizeof(modes) / sizeof(modes[0]))->SetHelpText("Choose what order to play animations.");
	GetClassScriptDef()->Prop_AddGrpList_("Animations", m_dAnimations, 256, 0, __FILE__, __LINE__)->SetHelpText("Add each animation you want to play.");
	GetClassScriptDef()->Prop_AddInt("Cycles to Play", m_loop, 0x100, 0, INT_MAX)->SetHelpText("How many times to run through a complete cycle - 0 means infinite");
	GetClassScriptDef()->Prop_AddClass("Projectile Class", m_weaponClass, 0, IPickup::GetRTTI())->SetHelpText("The character will wield this weapon if they have it - or create on if they don't.");
	GetClassScriptDef()->Prop_AddInstPtr("Throw Target", m_pLaunchTarget, 0)->SetHelpText("If the sequence is a throw sequence, this will be the target.");
	GetClassScriptDef()->Prop_AddBool("Log Events", m_bLog, 0)->SetHelpText("Set true to have log messages for each animation played.");
	GetClassScriptDef()->Prop_AddStr("UnTrigger to sequence", m_untriggerSequenceName, 0)->SetHelpText("When this object is untriggered, the target objects will be transitioned to this sequence");
	GetClassScriptDef()->Prop_AddBool("Stop If Enemy", m_bStopAnimsIfEnemy, 0)->SetHelpText("Set true to have the character stop playing animations as soon as it acquires an enemy.");
	GetClassScriptDef()->Prop_AddBool("Allow Trigger When Dead", m_bTriggerWhenDead, 0)->SetHelpText("If false, dead characters are ignored.");
}

void ITriggerSequence::SortCharList(TArray<const char*>& dList) // FUNCTION: SHH 0x104f84c0
{
	struct TInline
	{
		static int SortCharList(const char* const* lhs, const char* const* rhs) // FUNCTION: SHH 0x104f84e0
		{
			return StrICmp(*lhs, *rhs);
		}
	};
	dList.Sort(TInline::SortCharList);
}



















void ITriggerSequence::GatherSequences(TSequenceUsageTracker* pSequences) // STUB: SHH 0x104f8500 // The collector calls and temporary ordering still differ.
{
	Parent::GatherSequences(pSequences);
	ICharacter* pCharacter = GetCharacter();
	if (pCharacter)
	{
		pSequences->Mesh_Begin(pCharacter);
		for (int i = 0; i < m_dAnimations.Length(); i++)
		{
			TSequenceController& controller = m_dAnimations.At(i).m_controller;
			pSequences->Mesh_InsertSequence(*controller.GetSequence());
		}
		if (m_untriggerSequenceName.Length())
			pSequences->Mesh_InsertSequence(*m_untriggerSequenceName);
		pSequences->Mesh_End();
	}
}










// STUB: SHH 0x104f8610 // Needs the shared controller property registration template.

























































void TSequenceController::Serialize() // FUNCTION: SHH 0x104f8950
{
	Update();
}



void TSequenceController::Update() // STUB: SHH 0x104f8970 // The character and sequence selection branches still differ.
{
	bool bLimitCharacter = m_LimitToSpecificCharacter.Length() > 0;
	TSequenceControllerItem* pItem = rtti_cast<TSequenceControllerItem>(GetData());
	if (!pItem)
		return;

	TArray<const char*> dCharacterNames;
	if (bLimitCharacter)
	{
		const char* pName = *m_LimitToSpecificCharacter;
		dCharacterNames.Add(pName);
		ITriggerSequence::SortCharList(dCharacterNames);
	}
	else
	{
		ICharacter::GetCharacterNames(dCharacterNames);
		ITriggerSequence::SortCharList(dCharacterNames);
	}

	const char* pCharacterName;
	if (bLimitCharacter)
		pCharacterName = dCharacterNames.At(0);
	else
		pCharacterName = dCharacterNames.At(GetTrait() - 1);

	TArray<const char*> dSequenceNames;
	TArray<const char*> dAnimNames;
	ICharacter::GetCharacterSequences(pCharacterName, dSequenceNames, dAnimNames);

	bool bFound = false;
	for (int i = 0, n = dSequenceNames.Length(); i < n; i++)
	{
		if (!StrICmp(dSequenceNames.At(i), *pItem->m_sequenceName))
		{
			bFound = true;
			break;
		}
	}

	if (bFound)
		m_stringName = pItem->m_sequenceName;
	else
		m_stringName = "";
}














TString TSequenceController::GetSequence() // FUNCTION: SHH 0x104f8ba0
{
	if (IStandard->base.pIF->pStaticParams)
	{
		return m_stringName;
	}

	else if (GetData())
		return GetData()->m_sequenceName;
	else
		return "";

}


























TSequenceControllerItem::TSequenceControllerItem(const TString& name) // FUNCTION: SHH 0x104f8c40
{
	m_CharacterName = name;
}

TSequenceControllerItem::TSequenceControllerItem(const TString& name, const TString& limitToSeq) // FUNCTION: SHH 0x104f8cd0
{
	m_CharacterName = name;
	m_LimitToSeq = limitToSeq;
}


void TSequenceControllerItem::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x104f8d70 // The character and sequence property lists still differ.
{
	TArray<const char*> dSequences;
	if (TGO::RunningEditor())
	{
		TArray<const char*> dAnimations;
		ICharacter::GetCharacterSequences(*m_CharacterName, dSequences, dAnimations);
		if (m_LimitToSeq.Length())
		{
			const char* pPrefix = *m_LimitToSeq;
			unsigned int length = StrLen(pPrefix);
			const char** pSequence = dSequences.Begin();
			while (pSequence != dSequences.End())
			{
				if (StrNICmp(pPrefix, *pSequence, length - 1))
					dSequences.Erase(pSequence, pSequence + 1);
				else
					pSequence++;
			}
		}
		ITriggerSequence::SortCharList(dSequences);
	}
	else
	{
		dSequences.Add("None");
	}

	TProperty* pProperty = pScriptDef->Prop_AddDrpStr("Animation", m_sequenceName, 0, dSequences);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("This is the sequence name.");
}


















void TSequenceControllerItem::Update() // FUNCTION: SHH 0x104f8f10
{
}










TAnimationEvent::TAnimationEvent() // FUNCTION: SHH 0x104f8f20
{
	m_delay = 0.0f;
	m_loopCount = 1;
	m_pTrigger = 0;
	m_speedScale = 1.0f;
	m_tweenTime = 0.2f;
}

void TAnimationEvent::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104f8ff0
{
	m_controller.Prop_SerializeSequenceController(pScriptDef, "Animation", "m_controller");
	pScriptDef->Prop_AddFlt("Tween Time", m_tweenTime, 0, 0.0f, 1.0e38f)->SetHelpText("Animation tween time.");
	pScriptDef->Prop_AddFlt("Delay", m_delay, 0, 0.0f, 1.0e38f)->SetHelpText("Delay after this animation completes.");
	pScriptDef->Prop_AddFlt("Speed Scale", m_speedScale, 0, 0.0f, 50.0f)->SetHelpText("How fast animation plays.");
	pScriptDef->Prop_AddInt("Times to Play.", m_loopCount, 0, 0, 1000)->SetHelpText("Times to repeat this sequence.");
	pScriptDef->Prop_AddInstPtr("Trigger", m_pTrigger, 0)->SetHelpText("Trigger event when anim starts.");

}


// Retail template instances and compiler-generated functions.
// FUNCTION: SHH 0x104f9dc0 ??_EITriggerSequence@@UAEPAXI@Z
// STUB: SHH 0x104f9e00 ??0THoming@@QAE@XZ // Needs the sequence execution caller that emits the inline homing constructor.
// FUNCTION: SHH 0x104fa050 ??_GTSequenceControllerItem@@UAEPAXI@Z
// FUNCTION: SHH 0x104fa090 ??0?$TArray@UTAnimationEvent@@@@QAE@XZ
template TArray<TAnimationEvent>::TArray();
// FUNCTION: SHH 0x104fa110 ??1?$TArray@UTAnimationEvent@@@@UAE@XZ
template TArray<TAnimationEvent>::~TArray();
// FUNCTION: SHH 0x104fa230 ?OnHeapSwitch@?$TArray@UTAnimationEvent@@@@UAEXXZ
template void TArray<TAnimationEvent>::OnHeapSwitch();
// FUNCTION: SHH 0x104fa270 ?OnHeapReset@?$TArray@UTAnimationEvent@@@@UAEXXZ
template void TArray<TAnimationEvent>::OnHeapReset();
// FUNCTION: SHH 0x104fa360 ?Sort@?$TArray@PBD@@QAEXP6AHPBQBD0@Z@Z
template void TArray<char const*>::Sort(int (__cdecl*)(char const* const*, char const* const*));
// FUNCTION: SHH 0x104fa390 ??$rtti_cast@UTSequenceControllerItem@@@@YAPAUTSequenceControllerItem@@PAUTRTTI@@@Z
template TSequenceControllerItem* rtti_cast<TSequenceControllerItem>(TRTTI*);
// FUNCTION: SHH 0x104fa400 ??_E?$TArray@UTAnimationEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104fa440 ?PropConstructor@?$TControllerItemInterface@UTSequenceControllerItem@@@@SAPAXXZ
template void* TControllerItemInterface<TSequenceControllerItem>::PropConstructor();
// FUNCTION: SHH 0x104fa460 ?Destructor@?$TControllerItemInterface@UTSequenceControllerItem@@@@SAXPAX@Z
template void TControllerItemInterface<TSequenceControllerItem>::Destructor(void*);
// FUNCTION: SHH 0x104fa4b0 ?Constructor@?$TControllerItemInterface@UTSequenceControllerItem@@@@SAPAUTSequenceControllerItem@@XZ
template TSequenceControllerItem* TControllerItemInterface<TSequenceControllerItem>::Constructor();
// FUNCTION: SHH 0x104fa5e0 ?At@?$TArray@UTAnimationEvent@@@@QAEAAUTAnimationEvent@@H@Z
template TAnimationEvent& TArray<TAnimationEvent>::At(int);
// FUNCTION: SHH 0x104fa6d0 ?Sort@?$TArray@PBD@@QAEXHHP6AHPBQBD0@Z@Z
template void TArray<char const*>::Sort(int, int, int (__cdecl*)(char const* const*, char const* const*));
// STUB: SHH 0x104fa7e0 ??$Prop_AddGrpList__@UTAnimationEvent@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAnimationEvent@@@@FG0H@Z // The assertion embeds the original TPropertySystem.h path spelling.
template TProperty* TPropertySystem::Prop_AddGrpList__<TAnimationEvent, TScriptDef>(const char*, TArray<TAnimationEvent>&, short, unsigned short, const char*, int);
// FUNCTION: SHH 0x104fab30 ??1?$TProperty_GroupList@UTAnimationEvent@@@@UAE@XZ
// FUNCTION: SHH 0x104fab50 ??1TAnimationEvent@@QAE@XZ
// FUNCTION: SHH 0x104fabd0 ?GetTypeInfo@?$TProperty_GroupList@UTAnimationEvent@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAnimationEvent>::GetTypeInfo() const;
// FUNCTION: SHH 0x104fac00 ?IsTypeOf@?$TProperty_GroupList@UTAnimationEvent@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TAnimationEvent>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x104fac80 ?GetParentTypeInfo@?$TProperty_GroupList@UTAnimationEvent@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAnimationEvent>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x104facb0 ?GetTypeName@?$TProperty_GroupList@UTAnimationEvent@@@@UAEPBDXZ
template char const* TProperty_GroupList<TAnimationEvent>::GetTypeName();
// FUNCTION: SHH 0x104facd0 ?NewProperty@?$TProperty_GroupList@UTAnimationEvent@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TAnimationEvent>::NewProperty() const;
// FUNCTION: SHH 0x104fadb0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAnimationEvent@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TAnimationEvent>::GetPropertyDataPtrForItem(void* const, short) const;
// FUNCTION: SHH 0x104fade0 ?GetValue@?$TProperty_GroupList@UTAnimationEvent@@@@UBEPAUTAnimationEvent@@QAXF@Z
template TAnimationEvent* TProperty_GroupList<TAnimationEvent>::GetValue(void* const, short) const;
// FUNCTION: SHH 0x104fae80 ?SetValue@?$TProperty_GroupList@UTAnimationEvent@@@@UAEXPAXABQAUTAnimationEvent@@F@Z
template void TProperty_GroupList<TAnimationEvent>::SetValue(void*, TAnimationEvent* const&, short);
// FUNCTION: SHH 0x104faf90 ?SerializeList@?$TProperty_GroupList@UTAnimationEvent@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TAnimationEvent>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x104fb0f0 ?SerializeItem@?$TProperty_GroupList@UTAnimationEvent@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TAnimationEvent>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104fb150 ?ConstrainItem@?$TProperty_GroupList@UTAnimationEvent@@@@MAEXPAXF@Z
template void TProperty_GroupList<TAnimationEvent>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x104fb190 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::NewProperty() const;
// FUNCTION: SHH 0x104fb240 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x104fb330 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x104fb370 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::GetListLength(void* const) const;
// FUNCTION: SHH 0x104fb3b0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x104fb410 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104fb490 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::Constrain(void*, short);
// FUNCTION: SHH 0x104fb540 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAnimationEvent@@@@QAX@Z
template TArray<TAnimationEvent>& TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::GetList(void* const) const;
// FUNCTION: SHH 0x104fb5a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAnimationEvent@@QAXF@Z
template TAnimationEvent& TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::GetData(void* const, short) const;
// FUNCTION: SHH 0x104fb660 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TAnimationEvent>, TAnimationEvent, TProperty_GroupInterface, TAnimationEvent*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x104fb6e0 ??_G?$TProperty_GroupList@UTAnimationEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104fb720 ??4TAnimationEvent@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104fb7a0 ??4TSequenceController@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104fb810 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAnimationEvent@@@@UTAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x104fb850 ?SetLength@?$TArray@UTAnimationEvent@@@@QAEXHABUTAnimationEvent@@@Z
template void TArray<TAnimationEvent>::SetLength(int, TAnimationEvent const&);
// FUNCTION: SHH 0x104fb990 ?Add@?$TArray@UTAnimationEvent@@@@QAEHABUTAnimationEvent@@@Z
template int TArray<TAnimationEvent>::Add(TAnimationEvent const&);
// FUNCTION: SHH 0x104fbb50 ?Remove@?$TArray@UTAnimationEvent@@@@QAE_NH@Z
template bool TArray<TAnimationEvent>::Remove(int);
// STUB: SHH 0x104fbbc0 ??$Prop_Controller_Add__@UTSequenceControllerItem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTSequenceControllerItem@@P6APAXXZP6AXPAX@Z0H@Z // Needs the shared controller property template definition.
// FUNCTION: SHH 0x104fbcc0 ??$rtti_cast@U?$TProperty_GroupList@UTAnimationEvent@@@@@@YAPAU?$TProperty_GroupList@UTAnimationEvent@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TAnimationEvent>* rtti_cast<TProperty_GroupList<TAnimationEvent> >(TRTTI*);
// FUNCTION: SHH 0x104fbd30 ??0TAnimationEvent@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104fbdb0 ??_GTAnimationEvent@@QAEPAXI@Z
// FUNCTION: SHH 0x104fbe50 ??0TSequenceController@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104fbf00 ?Erase@?$TArray@UTAnimationEvent@@@@QAEXPAUTAnimationEvent@@0@Z
template void TArray<TAnimationEvent>::Erase(TAnimationEvent*, TAnimationEvent*);
// FUNCTION: SHH 0x104fc020 ?Expand@?$TArray@UTAnimationEvent@@@@AAEXH@Z
template void TArray<TAnimationEvent>::Expand(int);
// FUNCTION: SHH 0x104fc0c0 ?MoveToNewBuffer@?$TArray@UTAnimationEvent@@@@AAEXXZ
template void TArray<TAnimationEvent>::MoveToNewBuffer();
// FUNCTION: SHH 0x104fc140 ?SetAllocLength@?$TArray@UTAnimationEvent@@@@QAEXH@Z
template void TArray<TAnimationEvent>::SetAllocLength(int);
// FUNCTION: SHH 0x104fc2a0 ?Allocate@?$TArray@UTAnimationEvent@@@@CAPAUTAnimationEvent@@H@Z
template TAnimationEvent* TArray<TAnimationEvent>::Allocate(int);
// FUNCTION: SHH 0x104fc2f0 ??$UninitializedCopy@PAUTAnimationEvent@@PAU1@@opt@@YAXPAUTAnimationEvent@@00@Z
template void opt::UninitializedCopy<TAnimationEvent*, TAnimationEvent*>(TAnimationEvent*, TAnimationEvent*, TAnimationEvent*);
// FUNCTION: SHH 0x104fc3b0 ??$Move@PAUTAnimationEvent@@PAU1@@opt@@YAXPAUTAnimationEvent@@00@Z
template void opt::Move<TAnimationEvent*, TAnimationEvent*>(TAnimationEvent*, TAnimationEvent*, TAnimationEvent*);
// FUNCTION: SHH 0x104fc480 ?CreateInstance@?$TScriptDefTemplate@UITriggerSequence@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ITriggerSequence>::CreateInstance();
// FUNCTION: SHH 0x104fc600 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerSequence@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ITriggerSequence>::GetTypeInfo();
// FUNCTION: SHH 0x104fc630 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerSequence@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ITriggerSequence>::CreateDefaultInstance();
// FUNCTION: SHH 0x104fc7d0 ??_E?$TScriptDefTemplate@UITriggerSequence@@@@UAEPAXI@Z
