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

#endif
