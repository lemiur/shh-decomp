// SHV_HumanFlashlight.cpp
#include "SHV_HumanFlashlight.h"
#include "SHV_AlexCharacter.h"








void AlexFlashlightVariables::Init(char_script_Alex* pChar) // FUNCTION: SHH 0x10bc02f0
{
	pMe = pChar;
	TargetState = 0;
	TargetTimerMax = 30;
	TargetTimer = 0;
	TargetLoc = TVector(0.0f, 0.0f, 0.0f);
	TargetOldLoc = TVector(0.0f, 0.0f, 0.0f);
	HasBeenSetUp = false;
	IsOn = pMe->Flashlight_IsOn();
	IsSuspended = false;
	IsLocked = false;
	IsInFlicker = false;
	IsFlickeringOff = false;
	FlickerCount = 0;
	FlickerDelay = 0;
	FlickerDuration = 500;
	ColorMaxRed = 0.5f;
	ColorMaxGreen = 0.5f;
	ColorMaxBlue = 0.5f;
	SwitchSound = 0;





}





void AlexFlashlightVariables::SetInitialStatus() // FUNCTION: SHH 0x10bc0480
{
	HasBeenSetUp = true;
	IsOn = pMe->Flashlight_IsOn();
	pMe->Flashlight_EnableFlicker(false);











}




void AlexFlashlightVariables::UpdateStatus(bool bFlashlightToggle) // FUNCTION: SHH 0x10bc04b0
{
	pMe->Flashlight_EnableDebug(char_script_BaseCharacter::bFlashDisplayed);
	if (pMe->IsInInfoBound(30, 0, 0, 0))
	{
		IsOn = false;
	}
	else if (bFlashlightToggle && !PlayerInputBlocked)
	{
		IsOn = !IsOn;
		pMe->SoundPlay(SwitchSound, 1.0f);
	}
	// The retail code computes the opposite state before comparing the current states.
	bool bResetFlicker = !IsOn;
	if (IsOn != pMe->Flashlight_IsOn())
	{
		pMe->Flashlight_Enable(IsOn);
	}





















}





bool AlexFlashlightVariables::IsInSuspendedState() // FUNCTION: SHH 0x10bc0570
{
	return IsSuspended;


}





bool AlexFlashlightVariables::UpdateTarget(int iTargetState, TVector& vDefaultTargetLoc) // FUNCTION: SHH 0x10bc0590
{
	bool bModeChange = false;

	switch (iTargetState)
	{
	case 0:
		if (TargetState != 0)
			bModeChange = true;
		TargetState = 2;
		pMe->GetTargetLocUnderFlashlight(&vDefaultTargetLoc);
		TargetTimerMax = 30;
		TargetTimer = 0;
		TargetLoc = vDefaultTargetLoc;
		TargetOldLoc = TargetLoc;
		break;

	case 3:
		if (TargetState != 3)
		{
			TargetState = 3;
			TargetTimerMax = 30;
			TargetTimer = TargetTimerMax;
			TargetOldLoc = TargetLoc;
			bModeChange = true;
		}
		else if (TargetTimer == 0)
		{
			TVector vDeltaVector = vDefaultTargetLoc - TargetOldLoc;
			if (vDeltaVector.LengthHorizSquared() > 25.0)
			{
				TargetTimerMax = 40;
				TargetTimer = TargetTimerMax;
				TargetOldLoc = TargetLoc;
			}
			else
			{
				vDefaultTargetLoc = TargetOldLoc;
			}
		}
		else if (TargetTimer <= 10)
		{
			TargetOldLoc = vDefaultTargetLoc;
		}
		break;

	case 2:
		if (TargetState != 2)
		{
			TargetState = 2;
			TargetTimerMax = 30;
			TargetTimer = TargetTimerMax;
			TargetOldLoc = TargetLoc;
			bModeChange = true;
		}
		break;

	case 1:
		if (TargetState != 1)
		{
			vDefaultTargetLoc = pMe->Camera_Position() + (pMe->Camera_LookDirection() * 500.0f);
			TargetState = 1;
			TargetTimerMax = 30;
			TargetTimer = TargetTimerMax;
			TargetOldLoc = TargetLoc;
			bModeChange = true;
		}
		break;

	case 4:
		if (TargetState != 4)
		{
			bModeChange = true;
			TargetState = 4;
			TargetTimerMax = 30;
			TargetTimer = TargetTimerMax;
			TargetOldLoc = TargetLoc;
		}
		break;
	}

	return bModeChange;
}



























































































bool AlexFlashlightVariables::SmoothToTarget(TVector& vIntendedTargetLoc) // FUNCTION: SHH 0x10bc0970
{
	TargetLoc = vIntendedTargetLoc;

	if (char_script_BaseCharacter::bFlashDisplayed)
		pMe->ScriptDebug_Barbell(TargetOldLoc, TargetLoc, 0.5f, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 1.0f));

	if (TargetTimer > 10)
	{
		TargetTimer--;
		float iDeltaRange = TargetTimer.time - TTickTime::TicksToTime(10);
		float rDeltaScale = iDeltaRange / (TTickTime::TicksToTime(TargetTimerMax) - TTickTime::TicksToTime(10));
		TVector vDeltaVector = TargetOldLoc - TargetLoc;
		vIntendedTargetLoc = TargetLoc + (vDeltaVector * rDeltaScale);

		if (char_script_BaseCharacter::bFlashDisplayed)
		{
			pMe->ScriptDebug_Sphere(vIntendedTargetLoc, 2.0f, TRGB(0.0f, 1.0f, 0.0f));
			pMe->ScriptDebug_Line(vIntendedTargetLoc, TargetLoc, 1.0f, TRGB(1.0f, 1.0f, 0.0f));
		}
		return true;
	}
	else
	{
		TargetTimer = 0;
		TargetOldLoc = TargetLoc;
		return false;
	}
}








































void AlexFlashlightVariables::SetFlashlightFOV(float rFOV) // FUNCTION: SHH 0x10bc0e10
{ pMe->Flashlight_SetFOV(rFOV); }









void AlexFlashlightVariables::SetGrappleFLTarget(bool bOnTargBone) // FUNCTION: SHH 0x10bc0e30
{
	if (pMe->IsInGrapple())
	{
		bInGrappleKeepOnTargBone = bOnTargBone;
	}
}
