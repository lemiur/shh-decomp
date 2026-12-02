#ifndef GAMECHARSTATE_H
#define GAMECHARSTATE_H

#include "TargetHoming.h"
#include "StdString.h"

namespace scripting { struct TSequence; }

struct TAITrans
{
	scripting::TSequence* pSequence;
	bool pass;
	short tween;
	short skip;
	THoming homing;
	unsigned int states;
	float tweenAnimSpeed;
	bool bValidRange;
	float minRange;
	float maxRange;
	float minVertRange;
	float maxVertRange;
	float selectionBias;
	short power;
	short openLevel;

	TAITrans();
	TAITrans(scripting::TSequence* pSequence, bool pass, int tween, int skip, float bias, float tweenanimspeed);
};

struct TAICounterRule
{
	TString m_key;
	scripting::TSequence* m_pCounterSequence;
	float m_chanceUse;
};

bool& ScriptFunc_GetStreamMode();

#endif
