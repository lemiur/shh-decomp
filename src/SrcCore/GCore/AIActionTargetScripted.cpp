#include "AIActionTargetScripted.h"
#include "GObjects/AI.h"
#include "AITools.h"
































TAIActionTargetScripted::TAIActionTargetScripted() // FUNCTION: SHH 0x106825c0
{

}

TAIActionTargetScripted::~TAIActionTargetScripted() // FUNCTION: SHH 0x106825e0
{

}









bool TAIActionTargetScripted::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // STUB: SHH 0x10682600
{







	// Recover the condition checks and early returns.

	return false;






}









void TAIActionTargetScripted::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // STUB: SHH 0x10682670
{



	// Recover the activation and state-machine calls.





























}









void TAIActionTargetScripted::TargetObject(TAI* pAI, TAIWMFact* pFact) // STUB: SHH 0x10682840
{


	// Recover the retail control flow and call sites.






































}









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
