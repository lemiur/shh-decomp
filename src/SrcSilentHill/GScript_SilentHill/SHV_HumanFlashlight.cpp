// SHV_HumanFlashlight.cpp
#include "SHV_HumanFlashlight.h"
#include "SHV_AlexCharacter.h"






// Sets up the flashlight state of Alex: aim point at the origin, no flicker, and on or off as his light already
// is. There is no switch sound until one is set later.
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




// Takes over the current on/off state of Alex's light at the start of a level, and stops any flicker.
void AlexFlashlightVariables::SetInitialStatus() // FUNCTION: SHH 0x10bc0480
{
	HasBeenSetUp = true;
	IsOn = pMe->Flashlight_IsOn();
	pMe->Flashlight_EnableFlicker(false);











}

// Switches Alex's flashlight on or off when bFlashlightToggle is true, with a click, and brings the real light
// in line with the wanted state. Forces it off inside a "Flashlight Disabled" bound; toggling is ignored while
// player input is blocked.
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




// Returns true while the flashlight is marked as suspended.
bool AlexFlashlightVariables::IsInSuspendedState() // FUNCTION: SHH 0x10bc0570
{
	return IsSuspended;


}

// Changes what the flashlight aims at: 1 ahead of the camera, 2 precision aim, 3 the combat target, 4 a facing
// bone. Returns true if the mode changed. State 0 takes over the caller's point at once, without smoothing, and
// is stored as 2, so a repeated call with 0 also returns true. In mode 3 small target movements (5 units or
// less) are ignored.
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

























































































// Moves the flashlight's aim point smoothly from the old target to the new one. The caller's vector receives
// the point for this tick. Returns true while the light is still on its way.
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







































// Sets the opening angle of Alex's flashlight beam.
void AlexFlashlightVariables::SetFlashlightFOV(float rFOV) // FUNCTION: SHH 0x10bc0e10
{ pMe->Flashlight_SetFOV(rFOV); }







// During a grapple, chooses whether the flashlight follows the enemy's target bone or Alex's own facing.
// Ignored outside a grapple.
void AlexFlashlightVariables::SetGrappleFLTarget(bool bOnTargBone) // FUNCTION: SHH 0x10bc0e30
{
	if (pMe->IsInGrapple())
	{
		bInGrappleKeepOnTargBone = bOnTargBone;
	}
}
