#ifndef SHV_HUMANRECORDPLAYERIMS_H
#define SHV_HUMANRECORDPLAYERIMS_H

#include "../../SrcCore/GScriptCore/ScriptTimer.h"

struct char_script_BaseCharacter;
struct RecordPlayerVariables
{
	char_script_BaseCharacter* pMe;
	float Input_CurrAngle;
	float Input_LastAngle;
	float Input_AngleDiff;
	int Input_RotateDir;
	ScriptTimer Input_PollTimer;
	float Input_Speed;
	float Playback_Speed;
	bool AtStart;
	bool AtEnd;
	RecordPlayerVariables() {}
	void Init(char_script_BaseCharacter* pChar);
	void UptateRotation(bool bGoingBackward);
};

#endif
