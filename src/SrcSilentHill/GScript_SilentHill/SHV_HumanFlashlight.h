#ifndef SHV_HUMANFLASHLIGHT_H
#define SHV_HUMANFLASHLIGHT_H

#include "../../Slayer/Standard/StdMathVector.h"
#include "../../SrcCore/GScriptCore/ScriptTimer.h"

struct char_script_Alex;
struct GSound;
struct AlexFlashlightVariables
{
	char_script_Alex* pMe;
	int TargetState;
	int TargetTimerMax;
	ScriptTimer TargetTimer;
	TVector TargetLoc;
	TVector TargetOldLoc;
	bool HasBeenSetUp;
	bool IsOn;
	bool PlayerInputBlocked;
	bool PreBlockState;
	bool IsPrecisionOn;
	bool IsSuspended;
	bool IsLocked;
	int iCurStalkTargID;
	int iCurFLTargBoneID;
	bool bInGrappleKeepOnTargBone;
	bool IsInFlicker;
	bool IsFlickeringOff;
	int FlickerCount;
	ScriptTimer FlickerDelay;
	ScriptTimer FlickerDuration;
	float ColorMaxRed;
	float ColorMaxGreen;
	float ColorMaxBlue;
	float FlashlightPower;
	GSound* SwitchSound;
	AlexFlashlightVariables();
	void Init(char_script_Alex* pChar);
	void SetInitialStatus();
	void UpdateStatus(bool bFlashlightToggle);
	bool IsInSuspendedState();
	void SetSuspendedState(bool);
	bool UpdateTarget(int iTargetState, TVector& vDefaultTargetLoc);
	bool SmoothToTarget(TVector& vIntendedTargetLoc);
	void SetFlashlightFOV(float rFOV);
	void SetGrappleFLTarget(bool bOnTargBone);
};

// shv_humanflashlight.h:118
inline AlexFlashlightVariables::AlexFlashlightVariables() // FUNCTION: SHH 0x108d3fe0
	: pMe(0), TargetState(0), TargetTimerMax(30), TargetTimer(0), TargetLoc(0.0f, 0.0f, 0.0f), TargetOldLoc(0.0f, 0.0f, 0.0f),
	HasBeenSetUp(false), IsOn(false), PlayerInputBlocked(false), PreBlockState(false), IsPrecisionOn(false), IsSuspended(false),
	IsLocked(false), iCurStalkTargID(0), iCurFLTargBoneID(0), bInGrappleKeepOnTargBone(true), IsInFlicker(false),
	IsFlickeringOff(false), FlickerCount(0), FlickerDelay(0), FlickerDuration(500), ColorMaxRed(1.0f), ColorMaxGreen(1.0f),
	ColorMaxBlue(1.0f), FlashlightPower(100.0f), SwitchSound(0)
{
}

#endif
