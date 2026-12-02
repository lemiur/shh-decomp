#ifndef SHV_IINVESTIGATION_H
#define SHV_IINVESTIGATION_H

#include "StdString.h"
#include "../../SrcCore/GCore/GObjects/ITriggerSequence.h"

struct TScriptDef;

struct TInvestigationAnimationEvent {
	TInvestigationAnimationEvent(); // shv_iinvestigation.cpp:2368
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_iinvestigation.cpp:2374
	TSequenceController m_controller; /* +0x000 */
	float m_TweenValue; /* +0x014 */
	TString m_LimitToChar; /* +0x018 */
}; // sizeof 0x1C

enum TInvestigationInputEnum
{
	INPUT_NONE,
	INPUT_INTERRUPT,
	INPUT_ACTION2,
	INPUT_ACTION,
	INPUT_BACK,
	INPUT_LSTICK_UP,
	INPUT_LSTICK_DN,
	INPUT_LSTICK_LT,
	INPUT_LSTICK_RT,
	INPUT_LDPAD_UP,
	INPUT_LDPAD_DN,
	INPUT_LDPAD_LT,
	INPUT_LDPAD_RT,
	INPUT_RSTICK_UP,
	INPUT_RSTICK_DN,
	INPUT_RSTICK_LT,
	INPUT_RSTICK_RT
};

#endif
