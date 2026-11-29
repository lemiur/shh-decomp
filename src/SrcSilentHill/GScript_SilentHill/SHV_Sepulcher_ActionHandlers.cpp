// SHV_Sepulcher_ActionHandlers.cpp
#include "SHV_SepulcherCharacter.h"
void char_script_Sepulcher::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10a66610
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) { default: break; }
		break;
	case ACTIONTYPE_FaceTarget:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionTick: c.HandleSepulRotation(); break;
		}
		break;
	case ACTIONTYPE_AttackMelee:
		switch (event)
		{
		break;
		case SE_ActionTick: c.HandleSepulRotation(); break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}

}
