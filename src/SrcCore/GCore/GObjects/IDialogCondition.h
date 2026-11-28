#ifndef IDIALOGCONDITION_H
#define IDIALOGCONDITION_H

#include "ITrigger.h"

struct IDialogCondition : public ITrigger
{











	INSTANCE_DECLARE(IDialogCondition, ITrigger, true) // FUNCTION: SHH 0x104d8340 // FUNCTION: SHH 0x104d8370 // FUNCTION: SHH 0x104d8410 // FUNCTION: SHH 0x104d8440 // FUNCTION: SHH 0x104d8460
	IDialogCondition(); // idialogcondition.cpp:21
	virtual void Trigger(); // idialogcondition.cpp:39
	virtual void UnTrigger(); // idialogcondition.cpp:57
	virtual void Prop_Serialize(); // idialogcondition.cpp:63
	virtual bool Init(); // idialogcondition.cpp:29
	const char* Description() { return *m_description; } // idialogcondition.h:26
	bool State() { return m_bState; } // idialogcondition.h:27
private:
	bool m_bState; /* +0x2D0 */
	TString m_description; /* +0x2D4 */
	unsigned int m_triggerMode; /* +0x2D8 */
}; // sizeof 0x2E0 (X360: 0x2D0)

#endif
