#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "TInstRenderData.h"
#include "ITriggerSequence.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdSimple.h"
#include "../SequenceUsageTracker.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "IPoint.h"
#include "IPickup.h"
// include: c:\slayer\PC
#include "TargetHoming.h"
#include "CharacterInventory.h"
#include "CharScriptImplement.h"
#include "AI.h"
#include "../AIBrain.h"
#include "../../GScriptCore/ScriptCharacter.h"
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
void ITriggerSequence::ExecuteSequence(int index, bool bRepeat) // STUB: SHH 0x104f67e0 // /Ob1 budget: with sequenceName != TString("") ours declines the nested operator==; one extra out-of-line call statement of caller IL (more budget) makes the whole function exact, frame included, so the original has slightly more caller IL than ours (X360 _d lines 107-113 hold no code). // permuter (160 states) and `!= NULL`/`== false` forms on lines 90-131 leave both slots; operator== parameter names do not move them
{
	TString sequenceName = m_dAnimations[index].m_controller.GetSequence();

	m_taskTick = 2;
	m_bWaitingOnSequence = false;

	ICharacter* pCharacter = GetCharacter();

	if (!m_bTriggerWhenDead && (pCharacter->m_health.isDead || pCharacter->m_health.current == 0.0f))
		return;

	if (!(sequenceName == TString("")))
		pCharacter->TriggerToSequence(this, *sequenceName, m_dAnimations[index].m_tweenTime, 0, true, m_dAnimations[index].m_speedScale, true);

	if (m_pLaunchTarget.GetPtr() && pCharacter->Inventory())
	{

		ASSERTMSG(m_pLaunchTarget->GetID() != pCharacter->GetID(), TErrorString("Targeting Self - Tell Michel. m_pLaunchTarget->GetID()=%i", m_pLaunchTarget->GetID()));


		THoming homing;
		homing.idTarget = m_pLaunchTarget->GetID();
		homing.m_homeTime = (float)(TTickTime::m_tickTime * 12.0);
		pCharacter->pScriptData->m_pTargetHomer->LockOnTarget(homing);

		pCharacter->GetAI()->SetLaunchTarget(m_pLaunchTarget.GetPtr());
		if ((m_weaponClass != TTypeInfoPrim() && !pCharacter->Inventory()->HeldItem()) || pCharacter->Inventory()->HeldItem()->GetTypeInfo() != m_weaponClass)
		{
			IPickup* pPickup = pCharacter->Inventory()->Find(m_weaponClass);
			if (!pPickup)
				pPickup = rtti_cast<IPickup>(TGO::Object_Spawn(m_weaponClass, NULL, m4Identity));
			if (pPickup)
				pCharacter->Inventory()->Equip(pPickup, false, false);
		}
	}

	if (m_bLog)
		Log(TString("Executing ITriggerSequence: %s", *sequenceName));

	SetInputState(false);

	m_delay = m_dAnimations[index].m_delay;
	UnGhost();

	if (!bRepeat)
	{
		m_dExecutedSequences.Add(index);
		m_lastAnimIndex = index;
		m_animLoopCount = m_dAnimations[index].m_loopCount;
		if (m_dAnimations[index].m_pTrigger.GetPtr())
			SendTrigger(m_dAnimations[index].m_pTrigger.GetPtr(), false);
	}

	Lock();
}












ICharacter* ITriggerSequence::GetCharacter() // FUNCTION: SHH 0x104f6ef0
{
	if (IPointSpawnPlayer* p = rtti_cast<IPointSpawnPlayer>(m_pCharacter.GetPtr()))
		return p->GetPlayer();
	ICharacter* pCharacter = static_cast<ICharacter*>(m_pCharacter ? m_pCharacter.GetPtr() : TGO::GetPlayer());
	ASSERTMSG(pCharacter, "ITriggerSequence can't get character.");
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


void ITriggerSequence::Finish() // FUNCTION: SHH 0x104f70e0 // The log-call temporaries and character unlock sequence still differ.
{
	if (m_bLog)
		Log(TString("Finished ITriggerSequence for: %s", GetCharacter()->GetScriptName()));
	SetInputState(true);
	if (GetCharacter())
		GetCharacter()->LockToTriggerSequence(0);
	Unlock();
	if (m_pTrigger)
		SendTrigger(m_pTrigger, false);
}


void ITriggerSequence::UnTrigger() // FUNCTION: SHH 0x104f7230
{
	Finish();

	if (m_untriggerSequenceName.Length())
	{
		for (int i = 0; i < m_dAnimations.Length(); i++)
		{

			ICharacter* pCharacter = rtti_cast<ICharacter>(m_dAnimations[i].m_pTrigger.GetPtr());
			if (pCharacter)
				pCharacter->TriggerToSequence(this, *m_untriggerSequenceName, 0.1f, 0, false, 1.0f, false);
		}
	}
}
void ITriggerSequence::PickNextSequence() // FUNCTION: SHH 0x104f7300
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
		return; break;
	case SEQUENCE_RANDOM:
		ExecuteSequence(rand() % m_dAnimations.Length(), false);
		break;
	case SEQUENCE_RANDOM_PICK_ALL:
		for (int i = 0; i < m_dAnimations.Length(); i++)
		{
			bool bUsed = false;
			for (int n = 0; n < m_dExecutedSequences.Length(); n++)
			{
				if (m_dExecutedSequences[n] == i)
					bUsed = true;
			}
			if (!bUsed)
				dUnused.Add(i);
		}
		ExecuteSequence(dUnused[rand() % dUnused.Length()], false);
		break;
	default:
		ASSERTMSG(FALSE, "Bad mode for ITriggerSequence.");
		break;
	}
}

void ITriggerSequence::SequenceCompleted() // FUNCTION: SHH 0x104f7680
{
	bool stopped = false;
	ICharacter* pChar = GetCharacter();
	if (m_bStopAnimsIfEnemy && pChar && pChar->GetAI()->GetBrain()->Get_TargetObject() && !TGO::Cine_IsCutsceneRunning())
	{
		Ghost();
		Finish();
		pChar->m_script->ExecuteTransition(pChar->m_script->GetDefaultSequence(), 4, 4, 0, 6, 0.0f, false, false);
		stopped = true;
	}
	if (!m_bWaitingOnSequence)
		return;
	if (!stopped)
	{
		if (m_delay > 0.0f)
			UnGhost();
		else
			PickNextSequence();
	}






}void ITriggerSequence::InformLeavingSequence(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x104f7790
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

void ITriggerSequence::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104f79d0
{
	dList.Add(new TInstRenderDataSprite("AnimChanger", 32.0f));
	if (m_pCharacter.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pCharacter, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (m_pTrigger.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pTrigger, TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
	if (m_pLaunchTarget.GetPtr())
		dList.Add(new TInstRenderDataLink(this, m_pLaunchTarget, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
	for (int i = 0; i < m_dAnimations.Length(); i++)
	{
		if (m_dAnimations[i].m_pTrigger.GetPtr())
			dList.Add(new TInstRenderDataLink(this, m_dAnimations[i].m_pTrigger, TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
	for (int i = 0; i < m_dAnimations.Length(); i++)
		m_dAnimations.At(i).m_controller.Update();
	Parent::SlayEd_QueryDrawInfo(dList);
}










void ITriggerSequence::Prop_Serialize() // FUNCTION: SHH 0x104f81c0
{
	Parent::Prop_Serialize();







	const char* modes[] = { "Sequential", "Random", "Random Pick All", NULL };
	GetClassScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0)->SetHelpText("Link to the character.");
	GetClassScriptDef()->Prop_AddInstPtr("Trigger", m_pTrigger, 0)->SetHelpText("Trigger event when all cycles are completed.");
	GetClassScriptDef()->Prop_AddDrp("Order", m_mode, 0, modes, 3)->SetHelpText("Choose what order to play animations.");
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



















void ITriggerSequence::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x104f8500
{
	Parent::GatherSequences(pSequences);
	ICharacter* pCharacter = GetCharacter();
	if (pCharacter)
	{
		pSequences->Mesh_Begin(pCharacter);
		for (int i = 0; i < m_dAnimations.Length(); i++)
		{

			pSequences->Mesh_InsertSequence(m_dAnimations[i].m_controller.GetSequence().GetBufPtr());
		}
		if (m_untriggerSequenceName.Length())
			pSequences->Mesh_InsertSequence(*m_untriggerSequenceName);
		pSequences->Mesh_End();
	}
}










void TSequenceController::Prop_SerializeSequenceController(TScriptDef* pScriptDef, const char* pszPropName, const char* pszHidden) // FUNCTION: SHH 0x104f8610
{


	pScriptDef->Prop_AddStr(pszHidden, m_stringName, 2)->SetHelpText("Ignore this property.");

	if (!IStandard->base.pIF->pStaticParams)
	{
		pScriptDef->Prop_Controller_Begin_(pszPropName, *(TControllerInterface<int, void>*)this, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
		pScriptDef->Prop_Controller_AddNull("None");

		TArray<const char*> sCharacterNames;
		bool bLimitChars = m_LimitToSpecificCharacter.Length() > 0;
		ICharacter::GetCharacterNames(sCharacterNames);
		if (bLimitChars && sCharacterNames.Length() > 1)
		{
			const char* pChar = m_LimitToSpecificCharacter.GetBufPtr();
			for (const char** pIt = sCharacterNames.Begin(); pIt != sCharacterNames.End(); )
			{
				if (StrICmp(*pIt, pChar))
					sCharacterNames.Erase(pIt, pIt + 1);
				else
					pIt++;
			}

		}

		ITriggerSequence::SortCharList(sCharacterNames);

		bool bLimitAnims = m_LimitToSpecificCharacter.Length() > 0;
		for (int i = 0; i < sCharacterNames.Length(); i++)
		{
			if (bLimitAnims)
			{








				TSequenceControllerItem item(sCharacterNames[i], *m_LimitToSpecificAnimations);
				pScriptDef->Prop_Controller_Add_(sCharacterNames[i], item, __FILE__, __LINE__);
			}
			else
			{
				TSequenceControllerItem item(sCharacterNames[i]);
				pScriptDef->Prop_Controller_Add_(sCharacterNames[i], item, __FILE__, __LINE__);
			}
		}

		pScriptDef->Prop_Controller_End();
	}
}

void TSequenceController::Serialize() // FUNCTION: SHH 0x104f8950
{
	Update();
}



void TSequenceController::Update() // FUNCTION: SHH 0x104f8970
{
	bool bLimit = m_LimitToSpecificCharacter.Length() > 0;
	TSequenceControllerItem* item = rtti_cast<TSequenceControllerItem>(GetData());
	if (!item)
		return;

	TArray<const char*> dCharacterNames;
	if (bLimit)
	{
		dCharacterNames.Add(m_LimitToSpecificCharacter.GetBufPtr());
		ITriggerSequence::SortCharList(dCharacterNames);
	}
	else
	{
		ICharacter::GetCharacterNames(dCharacterNames);
		ITriggerSequence::SortCharList(dCharacterNames);
	}

	const char* pCharacterName;
	if (bLimit)
		pCharacterName = dCharacterNames[0];
	else
		pCharacterName = dCharacterNames[GetTrait() - 1];

	TArray<const char*> dSequenceNames;
	TArray<const char*> dAnimNames;
	ICharacter::GetCharacterSequences(pCharacterName, dSequenceNames, dAnimNames);

	bool bFound = false;
	for (int i = 0, len = dSequenceNames.Length(); i < len; i++)
	{
		if (!StrICmp(dSequenceNames[i], item->m_sequenceName.GetBufPtr()))
		{
			bFound = true;
			break;
		}
	}

	if (bFound)
		m_stringName = item->m_sequenceName;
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


void TSequenceControllerItem::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104f8d70
{
	TArray<const char*> seqList;
	if (TGO::RunningEditor())
	{
		TArray<const char*> dAnimations;
		ICharacter::GetCharacterSequences(*m_CharacterName, seqList, dAnimations);
		if (m_LimitToSeq.Length())
		{
			const char* filter = m_LimitToSeq.GetBufPtr();
			unsigned int len = StrLen(filter);
			const char** iter = seqList.Begin();
			while (iter != seqList.End())
			{
				if (StrNICmp(filter, *iter, len - 1))
					seqList.Erase(iter, iter + 1);
				else
					iter++;
			}
		}
		ITriggerSequence::SortCharList(seqList);
	}
	else
	{
		seqList.Add("None");
	}

	TProperty* pProp = pScriptDef->Prop_AddDrpStr("Animation", m_sequenceName, 0, seqList);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("This is the sequence name.");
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
// FUNCTION: SHH 0x104f9e00 ??0THoming@@QAE@XZ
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
// FUNCTION: SHH 0x104fa7e0 ??$Prop_AddGrpList__@UTAnimationEvent@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAnimationEvent@@@@FG0H@Z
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
// FUNCTION: SHH 0x104fbbc0 ??$Prop_Controller_Add__@UTSequenceControllerItem@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTSequenceControllerItem@@P6APAXXZP6AXPAX@Z0H@Z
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
