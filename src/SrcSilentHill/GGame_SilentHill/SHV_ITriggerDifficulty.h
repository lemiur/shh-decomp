#ifndef SHV_ITRIGGERDIFFICULTY_H
#define SHV_ITRIGGERDIFFICULTY_H

#include "ITrigger.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct ITriggerDifficulty : public ITrigger
{
	INSTANCE_DECLARE(ITriggerDifficulty, ITrigger, true) // FUNCTION: SHH 0x10e38c60 // FUNCTION: SHH 0x10e38c90 // FUNCTION: SHH 0x10e38d30 // FUNCTION: SHH 0x10e38d60 // FUNCTION: SHH 0x10e38d80
	ITriggerDifficulty() : m_difficulty(0) {}
	virtual void Prop_Serialize(); // override, shv_itriggerdifficulty.cpp:12
	virtual bool ShouldObjectRespondToTrigger(); // override, shv_itriggerdifficulty.cpp:21
	virtual const char* SlayEd_QueryDrawSpriteID(); // shv_itriggerdifficulty.cpp:31
protected:
	unsigned int m_difficulty; /* +0x2C0 */
}; // sizeof 0x2D0

#endif
