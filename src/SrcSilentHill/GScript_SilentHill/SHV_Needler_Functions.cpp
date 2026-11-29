// SHV_Needler_Functions.cpp
#include "SHV_NeedlerCharacter.h"
#include "AutoGenCharSeq.h"
#include "../../Slayer/Standard/StdDynArray.hpp"





void char_script_Needler::TickStateManager(float elapsed) // FUNCTION: SHH 0x109f2870
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
	{
		c.ExecuteFirstScriptTick(elapsed);
	}
	c.ExecuteConditionalScripts(elapsed);


}



// The ceiling and damage branches agree. The inline state checks leave a four-byte stack-frame difference.
void char_script_Needler::UpdateVariables(float elapsed) // STUB: SHH 0x109f28f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	parent::UpdateVariables(elapsed);


























	c.bIsUsingCeilingNav = c.IsSqCat(_sqcat_ceiling, -1);
	c.bInTransToCeilingSeq = c.IsCurSequence(sq_idx_Needler_Ceil_Loop);
	c.rDistanceToCeiling = c.DistToCeiling(false, 0);

	if ((!c.GetCurrentState() || c.GetCurrentState()->GetScore() != 10) && c.rDeferredDmgValue > 0.0)
	{



		if (c.bIsUsingCeilingNav && !c.IsCurSequence(sq_idx_NDL_Ceil_Release))
		{
			c.Blend(sq_idx_NDL_Ceil_Death_Release, 0, 10, false);
		}
		else if (!c.bIsUsingCeilingNav && c.rDistanceToCeiling < 40.0)
		{
			c.Damage(c.rDeferredDmgValue, 0);

			c.rDeferredDmgValue = 0.0f;
		}
	}






























	if (c.bNDLSwitchBetwStunSeqs && !c.CurSequence_IsCategory(_sqcat_stunned, -1))
		c.bNDLSwitchBetwStunSeqs = false;

}






void char_script_Needler::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109f2ab0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	parent::ExecuteFirstScriptTick(elapsed);

}





// STUB: SHH 0x109f2ae0 ?ExecuteConditionalScripts@char_script_Needler@@UAEXM@Z
// ExecuteConditionalScripts - The state and sequence checks around ceiling transitions still need reconstruction.





































































// STUB: SHH 0x109f3080 ?Bounds_Update@char_script_Needler@@UAEXXZ
// Bounds_Update - The collision bound toggles and timers still need reconstruction.











































































void char_script_Needler::Bounds_SetEndPoints(bool bInvertedYValue) // FUNCTION: SHH 0x109f32a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (bInvertedYValue)
	{
		c.RenderBound_SetOffset(-TVector::UNITY * 40.0f);
		c.RemoveBoundFromWorld(m_onGroundBoundHandle);
		c.AddBoundToWorld(m_onCeilingBoundHandle);
	}
	else
	{
		c.RenderBound_Reset();
		c.RemoveBoundFromWorld(m_onCeilingBoundHandle);
		c.AddBoundToWorld(m_onGroundBoundHandle);
	}









































}





void char_script_Needler::HandleNeedlerNavSeqs() // FUNCTION: SHH 0x109f33b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	if (c.bCylinderIsInverted)
	{
		sIdle = sq_idx_Needler_Ceil_Idle;
		sOmni_Walk = sq_idx_Needler_Ceil_WalkF;
		sOmni_Run = sq_idx_Needler_Ceil_RunF;
		sTurnL = sq_idx_Needler_Ceil_TurnL;
		sTurnR = sq_idx_Needler_Ceil_TurnR;
		sOmni_Stalk = sq_idx_Needler_Ceil_Omni_Stalk;
		sTurnL_Stalk = sq_idx_Needler_Ceil_TurnL;
		sTurnR_Stalk = sq_idx_Needler_Ceil_TurnR;
	}
	else
	{
		sIdle = sq_idx_Needler_Idle;
		sOmni_Walk = sq_idx_Needler_WalkF;
		sOmni_Run = sq_idx_Needler_RunF;
		sTurnL = sq_idx_Needler_TurnL;
		sTurnR = sq_idx_Needler_TurnR;
		sOmni_Stalk = sq_idx_Needler_Omni_Stalk;
		sTurnL_Stalk = sq_idx_Needler_TurnL;
		sTurnR_Stalk = sq_idx_Needler_TurnR;
	}



}




// STUB: SHH 0x109f34f0 ?TauntFromCeiling@char_script_Needler@@QAEXXZ
// TauntFromCeiling - The call to TGO::GetPlayer requires the game module import declaration.



















bool char_script_Needler::Nav_IsOnCeiling() // FUNCTION: SHH 0x109f35d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	return c.bCylinderIsInverted;

}




// STUB: SHH 0x109f35f0 ?Nav_PrefersCeiling@char_script_Needler@@QAE_NXZ
// Nav_PrefersCeiling - Requires TAIBrain target range and combat timing fields, plus the game import for TGO::GetTotalElapsedGameTime.























































void char_script_Needler::Nav_DropFromCeiling() // FUNCTION: SHH 0x109f3790
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	c.bCeilingNavIntended = false;

}




void char_script_Needler::Nav_JumpToCeiling() // FUNCTION: SHH 0x109f37b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	c.bCeilingNavIntended = true;

}




// STUB: SHH 0x109f37d0 ?Nav_HandleCeilingTransition@char_script_Needler@@QAE_NXZ
// Nav_HandleCeilingTransition - Requires TAIBrain target range and ceiling-bound tests.















































































// STUB: SHH 0x109f3990 ?UpdateNeedlerFacing@char_script_Needler@@QAEXXZ
// UpdateNeedlerFacing - The turning vectors and animation transitions still need reconstruction.
