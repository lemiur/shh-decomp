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





// STUB: SHH 0x10bc0590 ?UpdateTarget@AlexFlashlightVariables@@QAE_NHAAUTVector@@@Z
// UpdateTarget - The target mode switch, interpolation state and timer updates still need reconstruction.



























































































// STUB: SHH 0x10bc0970 ?SmoothToTarget@AlexFlashlightVariables@@QAE_NAAUTVector@@@Z
// SmoothToTarget - The target smoothing expression and its debug-drawing paths still need reconstruction.








































void AlexFlashlightVariables::SetFlashlightFOV(float rFOV) // FUNCTION: SHH 0x10bc0e10
{ pMe->Flashlight_SetFOV(rFOV); }









void AlexFlashlightVariables::SetGrappleFLTarget(bool bOnTargBone) // FUNCTION: SHH 0x10bc0e30
{
	if (pMe->IsInGrapple())
	{
		bInGrappleKeepOnTargBone = bOnTargBone;
	}
}
