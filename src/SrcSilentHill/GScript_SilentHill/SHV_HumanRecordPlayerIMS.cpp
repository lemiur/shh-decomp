// SHV_HumanRecordPlayerIMS.cpp
#include "SHV_HumanRecordPlayerIMS.h"
#include "SHV_BaseCharacter.h"
#include "../../Slayer/Standard/StdMathTrig.h"
// Turns stick rotation into the playing speed of the record player animation. bGoingBackward has no effect.
void RecordPlayerVariables::UptateRotation(bool bGoingBackward) // FUNCTION: SHH 0x10bc2e20
{
	char_script_BaseCharacter* c = (char_script_BaseCharacter*)this; // RULE-EXCEPTION: R36, original casts this to script character to call grCtrlAngle

	if (pMe->replicatedControls.ctrlSpeed != 0.0)
	{
		Input_CurrAngle = c->grCtrlAngle(pMe->replicatedControls.ctrlX, pMe->replicatedControls.ctrlZ);
		if (Input_CurrAngle < 0.0)
			Input_CurrAngle += 360.0;

		Input_AngleDiff = Input_LastAngle - Input_CurrAngle;
		if (Input_AngleDiff > 180.0)
			Input_AngleDiff -= 360.0;
		else if (Input_AngleDiff < -180.0)
			Input_AngleDiff += 360.0;

		Input_AngleDiff = MAbs(Input_AngleDiff);
		Input_RotateDir = 0;

		if (Input_AngleDiff > 15.0)
		{
			bool bNewNearLow = (Input_CurrAngle < 20.0) ? true : false;
			bool bNewNearHigh = (Input_CurrAngle > 340.0) ? true : false;
			bool bOldNearLow = (Input_LastAngle < 20.0) ? true : false;
			bool bOldNearHigh = (Input_LastAngle > 340.0) ? true : false;
			bool bNearZero = ((bNewNearLow || bNewNearHigh) && (bOldNearLow || bOldNearHigh)) ? true : false;
			bool bCW = (bNewNearLow && bOldNearHigh) ? true : false;
			bool bCCW = (bNewNearHigh && bOldNearLow) ? true : false;

			if (bNearZero && (bCW || bCCW))
				Input_RotateDir = bCW ? 1 : -1;
			else
				Input_RotateDir = (Input_CurrAngle > Input_LastAngle) ? 1 : -1;

			Input_LastAngle = Input_CurrAngle;
		}
	}
	else
	{
		Input_CurrAngle = 1.0e38f;
		Input_LastAngle = 1.0e38f;
		Input_AngleDiff = 0.0f;
		Input_RotateDir = 0;
	}

	float rSpeedDiff = MAbs(Input_Speed - Playback_Speed) / 2.0;
	float rAccelSpeed = (rSpeedDiff + 1.0) * 1.5;

	if (Input_RotateDir == 0)
	{
		if (MAbs(Input_Speed) > rAccelSpeed)
			Input_Speed += (Input_Speed < 0.0) ? rAccelSpeed : -rAccelSpeed;
		else
			Input_Speed = 0.0f;
	}
	else
	{
		Input_Speed += (Input_RotateDir == 1) ? rAccelSpeed : -rAccelSpeed;
		Input_Speed = MClamp(Input_Speed, -45.0f, 45.0f);
	}

	if (Input_PollTimer > 0)
		Input_PollTimer--;
	else if (Input_PollTimer < 0)
		Input_PollTimer = 0;
	else
	{
		Input_PollTimer = 5;
		Playback_Speed = Input_Speed;
	}

	int iTick = pMe->Sequence_GetTick(0);
	if (iTick >= 1610)
	{
		if (!AtEnd)
		{
			AtEnd = true;
			Input_Speed = 0.0f;
			Playback_Speed = 0.0f;
			pMe->Anim_SetSpeed(0.0f, 0);
		}
	}
	else
	{
		float rMinSpeed = (Input_RotateDir == 0) ? 0.0f : 0.25f;
		pMe->Anim_SetSpeed(rMinSpeed + (2.0f - rMinSpeed) * (MAbs(Input_Speed) / 45.0f), 0);
	}

	if (Input_RotateDir != 0)
	{
		bool bPlaybackStopped = (Playback_Speed == 0.0) ? true : false;
		bool bPlaybackFwd = (Playback_Speed > 0.0) ? true : false;
		bool bPlaybackBwd = (Playback_Speed < 0.0) ? true : false;
		bool bStickFwd = (Input_Speed > 0.0) ? true : false;
		bool bStickBwd = (Input_Speed < 0.0) ? true : false;
		bool bChangeDirection = bGoingBackward ? (!bPlaybackFwd || (bPlaybackStopped && bStickFwd)) : (!bPlaybackBwd || (bPlaybackStopped && bStickBwd));
	}
}
