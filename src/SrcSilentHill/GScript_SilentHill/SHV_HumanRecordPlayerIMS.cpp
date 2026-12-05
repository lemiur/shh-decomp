// SHV_HumanRecordPlayerIMS.cpp
#include "SHV_HumanRecordPlayerIMS.h"
#include "SHV_BaseCharacter.h"
#include "../../Slayer/Standard/StdMathTrig.h"

void RecordPlayerVariables::UptateRotation(bool bGoingBackward) // STUB: SHH 0x10bc2e20 // 98.1% (2076/2076): unnamed local slots and addsd operand order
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
			bool bCurrLow = (Input_CurrAngle < 20.0) ? true : false;
			bool bCurrHigh = (Input_CurrAngle > 340.0) ? true : false;
			bool bLastLow = (Input_LastAngle < 20.0) ? true : false;
			bool bLastHigh = (Input_LastAngle > 340.0) ? true : false;
			bool bNearZero = ((bCurrLow || bCurrHigh) && (bLastLow || bLastHigh)) ? true : false;
			bool bWrapCW = (bCurrLow && bLastHigh) ? true : false;
			bool bWrapCCW = (bCurrHigh && bLastLow) ? true : false;

			if (bNearZero && (bWrapCW || bWrapCCW))
				Input_RotateDir = bWrapCW ? 1 : -1;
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
	float rAccel = (rSpeedDiff + 1.0) * 1.5;

	if (Input_RotateDir == 0)
	{
		if (MAbs(Input_Speed) > rAccel)
			Input_Speed += (Input_Speed < 0.0) ? rAccel : -rAccel;
		else
			Input_Speed = 0.0f;
	}
	else
	{
		Input_Speed += (Input_RotateDir == 1) ? rAccel : -rAccel;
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

	int iCurTick = pMe->Sequence_GetTick(0);
	if (iCurTick >= 1610)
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
		pMe->Anim_SetSpeed((2.0 - rMinSpeed) * (MAbs(Input_Speed) / 45.0) + rMinSpeed, 0);
	}

	if (Input_RotateDir != 0)
	{
		bool bPlayZero = (Playback_Speed == 0.0) ? true : false;
		bool bPlayPos = (Playback_Speed > 0.0) ? true : false;
		bool bPlayNeg = (Playback_Speed < 0.0) ? true : false;
		bool bInputPos = (Input_Speed > 0.0) ? true : false;
		bool bInputNeg = (Input_Speed < 0.0) ? true : false;
		bool bSwitchDir = bGoingBackward ? (!bPlayPos || (bPlayZero && bInputPos)) : (!bPlayNeg || (bPlayZero && bInputNeg));
	}
}
