// SHV_PyrHead_ActionHandlers.cpp
#include "SHV_PyramidHeadCharacter.h"
#include "../../SrcCore/GCore/AIBrain.h"
void char_script_PyramidHead::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10a612e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	float urgency;
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) { default: break; }
		break;
	case ACTIONTYPE_GotoCharacterGoto:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionStart:
			Brain.Set_MovementRigidity(10.0f);
			c.eAINavMode = SCRIPTNAV_Normal;
			c.bIsUsingGoto = true;
			c.bPyramidHeadJog = false;
			break;
		case SE_ActionTick:
			if (c.IMS_CheckDisengage()) return;
			urgency = UrgencyToMagnitude(Brain.Get_MoveUrgency());
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), urgency, !c.AI_IsSuppressed(0.0f));
			if (urgency >= 0.7f && urgency < 1.0)
				c.bPyramidHeadJog = true;
			break;
		case SE_ActionEnd:
			c.bPyramidHeadJog = false;
			c.eAINavMode = SCRIPTNAV_Normal;
			c.bIsUsingGoto = false;
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
}
