#include "AIActionTargetScripted.h"
#include "AI.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "GObjects/GO.h"
#include "ICharacter.h"
#include "StdAssert.h"
#include "VariableOperationNames.h"
























// Creates the action that takes the target set by a script.
TAIActionTargetScripted::TAIActionTargetScripted() // FUNCTION: SHH 0x106825c0
{

}
// Nothing to release beyond the members.
TAIActionTargetScripted::~TAIActionTargetScripted() // FUNCTION: SHH 0x106825e0
{

}








// Allows the action if a script has set a target for this AI and that target is not dead.
bool TAIActionTargetScripted::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10682600
{
	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
		return false;

	if (pAI->GetBrain()->Get_ScriptedTargetObject() && !TAITools::ObjectIsDead(pAI->GetBrain()->Get_ScriptedTargetObject()))
		return true;

	return false;
}







// Makes the object chosen by the script the AI's target. If the AI does not know the object yet, it is added to
// its memory first.
void TAIActionTargetScripted::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10682670
{
	if (!pAI)
		return;

	TAIWMFact* pFact = 0;
	unsigned int hTarget = pAI->GetBrain()->Get_ScriptedTargetObject();
	if (hTarget)
	{
		TAIWMFact factQuery;
		factQuery.SetTargetObject(hTarget, 1.0f);
		pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (!pFact)
		{
			pFact = pAI->GetWorkingMemory()->CreateWMFact(FACT_Object);
			pFact->SetTargetObject(hTarget, 1.0f);
		}
	}

	if (!pFact)
	{
















		ASSERTMSG(0, "TAIActionTargetScripted::ActivateAction(): We're trying to target something we couldn't find or create a fact for.");
		return;
	}

	TargetObject(pAI, pFact);
	Parent::ActivateAction(pAI, worldStateGoal);
}








// Makes the object the AI's target, either as a character or as a plain object, at its real current position.
void TAIActionTargetScripted::TargetObject(TAI* pAI, TAIWMFact* pFact) // FUNCTION: SHH 0x10682840
{
	if (!pAI)
		return;

	float fTime = TAITools::GetElapsedTime();
	unsigned int hTarget = pFact->GetTargetObject();
	if (!hTarget)
		return;

	ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(hTarget, false));
	if (pChar)
	{
		pAI->GetBrain()->Set_TargetType(TARGET_Character);
	}
	else
	{
		pAI->GetBrain()->Set_TargetType(TARGET_Object);
	}

	pAI->GetBrain()->Set_TargetChangeTime(fTime);
	pAI->GetBrain()->Set_PreviousTargetObject(pAI->GetBrain()->Get_TargetObject());
	pAI->GetBrain()->Set_TargetObject(hTarget);

	TVector vPos;
	TAITools::GetObjectPosition(hTarget, vPos);
	pAI->GetBrain()->Set_TargetPosition(vPos);

	pAI->GetWorldState()->SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);
}








// Keeps the target while the script's choice stands and is not dead.
bool TAIActionTargetScripted::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x106829a0
{


	if (!pAI)
	{
		return false;
	}



	if (!pAI->GetBrain()->Get_ScriptedTargetObject())
	{
		return false;
	}



	if (TAITools::ObjectIsDead(pAI->GetBrain()->Get_ScriptedTargetObject()))
	{
		return false;
	}


	return true;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10682b20 ??_ETAIActionTargetScripted@@UAEPAXI@Z
