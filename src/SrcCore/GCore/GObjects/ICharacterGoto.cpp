#include "ICharacterGoto.h"
#include "InstanceManager.h"
#include "AI.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdSimple.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../AIWorkingMemory.h"
#include "AIBrain.h"
#include "../SequenceUsageTracker.h"
#include "GWatchState.h"
// GLOBAL: SHH 0x118e89d0
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include "VariableOperationNames.h"
static const char* s_dSkipActionDesc[] =
{
	"None",
	"Abort",
	"Teleport",
	0
};
INSTANCE_IMPLEMENT(ICharacterGoto, IAIHint) // FUNCTION: SHH 0x107541b0 // FUNCTION: SHH 0x107541c0 // FUNCTION: SHH 0x107541d0 // FUNCTION: SHH 0x107541e0 // FUNCTION: SHH 0x107541f0 // Script registration and instance size await matching.







































































// Starts as a point where facing does not matter, with no next point, arrival trigger or skip action. By
// default characters may not attack on the way, and being attacked does not cancel the walk.
ICharacterGoto::ICharacterGoto() // FUNCTION: SHH 0x10754230 // Array construction and member-initialization unwind states await matching.
	: m_bKillOffScreen(false), m_bWaitingForKill(false)
{
	m_bKill = false;
	m_pTriggeredWhenReached = static_cast<IObject*>(0);
	m_pNextPoint = static_cast<ICharacterGoto*>(0);

	m_taskFlags &= ~TASKFLAG_AllowAttacking;
	m_taskFlags &= ~TASKFLAG_CancelIfAttacked;
	m_nSkipAction = SKIP_NONE;
	m_bInitSkipLocation = true;
	managerFlags = MANAGERFLAG_UNK80;
	m_eHintType = HINTTYPE_CharacterGoto;
	m_bObeyFacing = false;
}
void ICharacterGoto::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10754420 // The controller and base serialization calls await matching.
{
	controller.Serialize();
	IAIHint::SerializeProperties(aArchive);
}
// Exposes the kill-on-arrival options, the next point, the arrival trigger and the cutscene skip action.
void ICharacterGoto::Prop_Serialize() // FUNCTION: SHH 0x10754450
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Kill Character", m_bKill, 0)->SetHelpText("Should we destroy the character when they arrive.");
	GetClassScriptDef()->Prop_AddBool("Kill Character Offscreen", m_bKillOffScreen, 0)->SetHelpText("Character must be off screen before being killed.");

	GetClassScriptDef()->Prop_AddInstPtr("Next Point", m_pNextPoint, 0)->SetHelpText("The point to send the character to after it reaches this one.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtr("Trigger Upon Arrival", m_pTriggeredWhenReached, 0)->SetHelpText("Object to be triggered when the character arrives at this object.")->nSlayEdPropType = 2;

	GetClassScriptDef()->Prop_AddDrp("Skip Action", reinterpret_cast<unsigned int&>(m_nSkipAction), 0, s_dSkipActionDesc, sizeof(s_dSkipActionDesc) / sizeof(s_dSkipActionDesc[0]) - 1);
}
// Draws links to the arrival trigger and the next point in the editor, and an arrow when facing matters.
void ICharacterGoto::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10754590
{
	if (m_bObeyFacing)
	{
		dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	}

	if (m_pTriggeredWhenReached)
	{
		dList.Add(new TInstRenderDataLink(this, m_pTriggeredWhenReached, TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
	}

	if (m_pNextPoint)
	{
		dList.Add(new TInstRenderDataLink(this, m_pNextPoint, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	IAIHint::SlayEd_QueryDrawInfo(dList);
}

// Returns the name of the icon that marks a goto point in the editor.
const char* ICharacterGoto::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10754a00 // The sprite string referent awaits matching.
{
	return "CharacterGoto";
}
bool ICharacterGoto::Init() // FUNCTION: SHH 0x10754a10
{
	if (!Parent::Init())
		return false;

	if (m_bKillOffScreen)
		m_bKill = true;

	m_groundPoint = Mtx_GetPosition();
	if (TGO::GetPlayer() && IStandard->base.pIF->pStaticParams)
	{
		if (m_dTaskCharacters.Length() == 0)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
			if (!pCharacter)
			{
				Warning(WARNING_Programming, "ICharacterGoto::Init : Error getting reference to player.");
			}
			m_dTaskCharacters.Add(pCharacter);
		}
	}
	return !m_dTaskCharacters.IsEmpty();
}
// Adds a character to those that are sent here on a trigger, besides the task characters. Ignores duplicates.
void ICharacterGoto::AddFactoryCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x10754bb0
{
	bool bFound = false;
	for (int i = 0; i < m_dMoreCharacters.Length(); ++i)
	{
		if (m_dMoreCharacters[i] == pCharacter->GetID())
			bFound = true;
	}
	if (!bFound)
		m_dMoreCharacters.Add(pCharacter->GetID());
}
// Returns this point's animation sequence name, which is always empty: no property lets it be set.
TString ICharacterGoto::GetSequence() // FUNCTION: SHH 0x10754c50 // The controller's returned string awaits matching.
{
	return controller.GetSequence();
}
// Sends a character here, or runs the skip action, if one is set, while a cutscene is being skipped.
void ICharacterGoto::TriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x10754c90
{
	if (pCharacter)
	{
		if (m_nSkipAction != SKIP_NONE && TGO::Cine_IsCutsceneSkipping())
		{
			OnSkip(pCharacter);
		}
		else
		{
			if (pCharacter->GetAI())
			{
				Parent::TriggerCharacter(pCharacter);
			}
			Activate(pCharacter);
		}
	}
}

// Sends the task characters and the added characters to this point and starts its tick.
void ICharacterGoto::Trigger() // FUNCTION: SHH 0x10754d10
{

	Parent::Trigger();

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (int i = 0; i < m_dMoreCharacters.Length(); ++i)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_dMoreCharacters[i], false));
		if (pCharacter)
			TriggerCharacter(pCharacter);
	}
}
// Notes that a character is on its way here and rearms its arrival events. Returns false if already noted.
bool ICharacterGoto::Activate(ICharacter* pCharacter) // FUNCTION: SHH 0x10754db0
{
	ResetOneTimeEvents(pCharacter);

	bool bFound = false;

	for (int i = 0; i < m_dMovingCharacters.Length(); ++i)
	{
		if (m_dMovingCharacters[i] == pCharacter->GetID())
			bFound = true;
	}

	if (!bFound)
		m_dMovingCharacters.Add(pCharacter->GetID());

	return !bFound;
}

// Forgets that a character has arrived here before, so that its arrival trigger and actions can run again.
void ICharacterGoto::ResetOneTimeEvents(ICharacter* pCharacter) // FUNCTION: SHH 0x10754e70
{
	for (int i = m_dDidTriggerWhenReachedForTheseCharacters.Length() - 1; i >= 0; --i)
	{
		if (m_dDidTriggerWhenReachedForTheseCharacters[i] == pCharacter->GetID())
			m_dDidTriggerWhenReachedForTheseCharacters.Remove(i);
	}

	for (int i = m_dDidOnReachedGotoForTheseCharacters.Length() - 1; i >= 0; --i)
	{
		if (m_dDidOnReachedGotoForTheseCharacters[i] == pCharacter->GetID())
			m_dDidOnReachedGotoForTheseCharacters.Remove(i);
	}
}
// Removes a character from those on their way here. Returns false if it was not one of them.
bool ICharacterGoto::Deactivate(ICharacter* pCharacter) // FUNCTION: SHH 0x10754f50
{
	for (int i = 0; i < m_dMovingCharacters.Length(); ++i)
	{
		if (m_dMovingCharacters[i] == pCharacter->GetID())
		{
			m_dMovingCharacters.Remove(i);
			return true;
		}
	}
	return false;
}

// Stops characters on their way here and ends the tick. Every second one is missed as the list shrinks.
void ICharacterGoto::UnTrigger() // FUNCTION: SHH 0x10754fd0
{
	for (int i = 0; i < m_dMovingCharacters.Length(); ++i)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_dMovingCharacters[i], false));
		if (pCharacter)
			StopMoving(pCharacter);
	}

	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

// Runs the skip action while a cutscene is skipped. Drops characters with an enemy if attacks cancel the task.
void ICharacterGoto::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10755060
{
	if (params.elapsed == 0.0)
		return;

	TTimerManager::PushTimer(__FILE__, __LINE__, "ICharacterGotoTick");

	if (m_nSkipAction != SKIP_NONE && TGO::Cine_IsCutsceneSkipping())
	{

		for (int n = 0; n < m_dMovingCharacters.Length(); ++n)
		{
			ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_dMovingCharacters[n], false));

			if (pCharacter && !pCharacter->WaitingForDeletion() && pCharacter->ExecutingGoto(this))
				OnSkip(pCharacter);
		}
	}

	if (m_taskFlags & TASKFLAG_CancelIfAttacked)
	{
		for (int n = m_dMovingCharacters.Length() - 1; n >= 0; --n)
		{
			ICharacter* pChar = static_cast<ICharacter*>(TGO::GetObject(m_dMovingCharacters[n], false));

			if (pChar && pChar->GetAI()->Enemy())
			{
				Deactivate(pChar);
			}
		}
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Returns where a skipped character is put: on the ground at this point, keeping its own rotation.
TMatrix4 ICharacterGoto::SkipLocation(ICharacter* pCharacter) // FUNCTION: SHH 0x10755200
{
	ASSERTMSG(pCharacter, "Invalid Character! Do not call Skip Location. Internal Error - Tell Michel.");

	TMatrix4 mat(pCharacter ? pCharacter->Mtx_GetWorld() : Mtx_GetWorld());

	if (m_bInitSkipLocation)
	{
		m_groundPoint = pCharacter->Phys_GetGroundPosition(Mtx_GetPosition());
		m_bInitSkipLocation = false;
	}

	mat.rl = m_groundPoint;

	return mat;
}
// Clears the character's order to come here, makes its AI choose a new action and drops it from the list.
void ICharacterGoto::StopMoving(ICharacter* pCharacter) // FUNCTION: SHH 0x10755370
{


	if (pCharacter)
	{
		TAIWMFact fact;
		fact.SetFactType(FACT_Task, 1.0f);
		fact.SetTaskType(TASK_UseHint, 1.0f);
		fact.SetTargetObject(GetID(), 1.0f);
		pCharacter->GetAI()->GetWorkingMemory()->ClearWMFact(fact);


		pCharacter->GetAI()->GetBrain()->Set_SelectAction(true);
	}


	Deactivate(pCharacter);
}

// Does the same as TriggerWhenReached: fires the arrival trigger. Nothing in the game calls it.
void ICharacterGoto::Pausing(ICharacter* pCharacter) // FUNCTION: SHH 0x10755490 // The virtual TriggerWhenReached call awaits matching.
{
	TriggerWhenReached(pCharacter);
}
// Fires the arrival trigger, once per character until that character is sent here again.
void ICharacterGoto::TriggerWhenReached(ICharacter* pCharacter) // FUNCTION: SHH 0x107554c0
{

	for (int i = 0; i < m_dDidTriggerWhenReachedForTheseCharacters.Length(); ++i)
	{
		if (m_dDidTriggerWhenReachedForTheseCharacters[i] == pCharacter->GetID())
			return;
	}

	if (m_pTriggeredWhenReached)
	{
		SendTrigger(m_pTriggeredWhenReached, false);

		m_dDidTriggerWhenReachedForTheseCharacters.Add(pCharacter->GetID());
	}
}

// Does only what every AI hint does on arrival. This point's own actions run in HandleUseComplete.
void ICharacterGoto::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x10755590 // The base arrival call awaits matching.
{
	IAIHint::HandleArrival(pAI);
}
// Runs the arrival actions and sends the character on to the next point, if there is one.
void ICharacterGoto::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x107555b0
{
	IAIHint::HandleUseComplete(pAI);

	OnReachedGoto(pAI->m_pCharacter);

	if (m_pNextPoint)
		m_pNextPoint->TriggerCharacter(pAI->GetCharacter());
}














// Fires the arrival trigger and, if the point is set to kill, deletes the character, once until it is sent here
// again. With the off-screen option a character in view is only added to a waiting list that nothing reads, so
// it stays alive.
void ICharacterGoto::OnReachedGoto(ICharacter* pCharacter) // FUNCTION: SHH 0x10755630
{
	if (!pCharacter)
		return;

	bool bDoTriggers = true;
	for (int n = 0; n < m_dDidOnReachedGotoForTheseCharacters.Length(); ++n)
	{
		if (m_dDidOnReachedGotoForTheseCharacters[n] == pCharacter->GetID())
			bDoTriggers = false;
	}

	if (bDoTriggers)
	{
		m_dDidOnReachedGotoForTheseCharacters.Add(pCharacter->GetID());

		TriggerWhenReached(pCharacter);

		if (m_bKill)
		{
			bool bCanBeKilled = true;

			if (m_bKillOffScreen)
			{
				if (TGO::InViewFrustum(pCharacter->Mtx_GetPosition(), pCharacter->GetPrimaryBoundHeight() * 0.5))
				{
					bCanBeKilled = false;
					m_bWaitingForKill = true;
					if (!m_dDeleteCharacters.Contains(pCharacter->GetID()))
						m_dDeleteCharacters.Add(pCharacter->GetID());
				}
			}

			if (bCanBeKilled)
			{
				TGO::Object_Delete(pCharacter);
				int iAt;
				if (m_dTaskCharacters.FindItem(pCharacter, iAt))
				{
					m_dTaskCharacters.Erase(m_dTaskCharacters.Begin() + iAt);
				}
			}
		}
	}
}





































// Returns the first task character, or 0 if there is none.
ICharacter* ICharacterGoto::GetPrimaryCharacter() const // FUNCTION: SHH 0x10755870 // The array access and instance-pointer expansion await matching.
{
	if (m_dTaskCharacters.Length() > 0)
		return m_dTaskCharacters[0];

	return 0;
}
void ICharacterGoto::OnSkip(ICharacter* pCharacter) // FUNCTION: SHH 0x107558c0
{
	switch (m_nSkipAction)
	{
	case SKIP_TELEPORT:

		if (pCharacter)
			pCharacter->Teleport(SkipLocation(pCharacter), false, true, true, false, true, true);
		StopMoving(pCharacter);
		OnReachedGoto(pCharacter);
		break;

	case SKIP_ABORT:

		StopMoving(pCharacter);
		break;
	}
}
// Adds a debug watch line for each character on its way here.
bool ICharacterGoto::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10755980
{
	IObject::GetDebugWatchInfo(dList, mode, worldOrigin);
	for (int i = 0; i < m_dMovingCharacters.Length(); ++i)
	{
		IObject* pObject = TGO::GetObject(m_dMovingCharacters[i], false);
		if (pObject)
		{
			TWatchText text;
			text.color = TColor(255, 0, 255, 0);
			text.string = TString("Attracting '%s'", pObject->m_instanceName.ToCharPtr());
			dList.Add(text);
		}
	}
	return true;
}
void ICharacterGoto::GatherSequences(TSequenceUsageTracker* pTracker) // FUNCTION: SHH 0x10755ab0
{
	TArray<ICharacter*> dCharacters;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dCharacters), TProximity(), ICharacter::GetClassScriptDef(), true, -1, true);
	dCharacters.Add(static_cast<ICharacter*>(TGO::GetPlayer()));

	IObject::GatherSequences(pTracker);

	for (int i = 0; i < dCharacters.Length(); ++i)
	{
		if (!dCharacters[i])
			continue;

		pTracker->Mesh_Begin(dCharacters[i]);
		pTracker->Mesh_InsertSequence(GetSequence().GetBufPtr());
		pTracker->Mesh_End();
	}
}

// FUNCTION: SHH 0x10756420 ??_EICharacterGoto@@UAEPAXI@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756460 ??1ICharacterGoto@@UAE@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756580 ?FindItem@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QBE_NABU?$IInstancePtr@UICharacter@@@@AAH@Z

// FUNCTION: SHH 0x10756620 ??$Prop_AddInstPtr@UICharacterGoto@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UICharacterGoto@@@@G@Z

// FUNCTION: SHH 0x107566e0 ?CreateInstance@?$TScriptDefTemplate@UICharacterGoto@@@@UAEPAUIInstance@@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756860 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterGoto@@@@UAE?AUTTypeInfoPrim@@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756890 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterGoto@@@@MAEPAUIInstance@@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756a30 ??_G?$TScriptDefTemplate@UICharacterGoto@@@@UAEPAXI@Z // The character-goto behavior, property bindings or generated body needs retail verification.
