#ifndef AICONDITIONMGR_H
#define AICONDITIONMGR_H

#include "StdMap.h"
#include "AIConditions.h"
#include "TGCoreInterface.h"

struct TAI;
struct TIDString;
struct TScriptDef;
// Registry of the conditions that designers can attach to AI hints and events, keyed by a hash of the name.
struct TAIConditionMgr {
	// vfptr /* +0x000 */, 3-slot vtable
	TAIConditionMgr(); // aiconditionmgr.cpp:116
	~TAIConditionMgr(); // aiconditionmgr.cpp:121
	static TAIConditionMgr* GetInstance(); // aiconditionmgr.h:41
	void Destroy(); // aiconditionmgr.h:51
	virtual void InitializeConditions(); // vtbl slot 0, aiconditionmgr.cpp:37
	void RegisterCondition(TAIConditionBase* pCondition); // aiconditionmgr.cpp:146
	bool EvaluateCondition(TAI* pAI, const TAIConditionProps* pConditionProps); // aiconditionmgr.cpp:162
	TAIConditionBase* FindCondition(const TIDString& conditionName); // aiconditionmgr.cpp:277
	TAIConditionBase* FindCondition(unsigned int conditionID); // aiconditionmgr.cpp:284
	virtual void SerializeConditionControllers(TScriptDef* pScriptDef); // vtbl slot 1, aiconditionmgr.cpp:55
	virtual void SerializeTriggers(TScriptDef* pScriptDef); // vtbl slot 2, aiconditionmgr.cpp:76
protected:
	bool EvaluateCondition_Bool(TAI* pAI, const TAIConditionProps* pProps, TAIConditionBase* pCondition); // aiconditionmgr.cpp:189
	bool EvaluateCondition_Float(TAI* pAI, const TAIConditionProps* pProps, TAIConditionBase* pCondition); // aiconditionmgr.cpp:221
	TMap<unsigned int,TAIConditionBase *> m_dRegisteredConditions; /* +0x004 */
	static TAIConditionMgr* s_pConditionMgr;
}; // sizeof 0x44







// Returns the one condition manager. The first call has the game's core interface create it, so a game can
// supply its own subclass.
inline TAIConditionMgr* TAIConditionMgr::GetInstance()
{
	if (!s_pConditionMgr)
	{
		s_pConditionMgr = TGCoreInterface::GetGCoreInterface()->AI_AllocateConditionManager();
		ASSERTMSG(s_pConditionMgr, "Failed to allocate AIConditionManager.");
	}
	return s_pConditionMgr;
}
// Deletes the condition manager. The next GetInstance() call creates a new, empty one.
inline void TAIConditionMgr::Destroy() // FUNCTION: SHH 0x106069d0
{
	if (s_pConditionMgr)
	{
		delete s_pConditionMgr;
		s_pConditionMgr = 0;
	}
}

#endif
