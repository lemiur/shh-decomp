#ifndef AIEVENTS_H
#define AIEVENTS_H

#include "StdDynArray.h"
#include "StdIDString.hpp"
#include "IInstancePtr.hpp"

enum EAIEvent
{
	AIEVENT_INVALID = -1,
	AIEVENT_FirstThreatDetected = 0,
	AIEVENT_FirstThreatSpotted = 1,
	AIEVENT_TookDamage = 2,
	AIEVENT_SquadMemberTookDamage = 3,
	AIEVENT_SquadMemberDied = 4,
	AIEVENT_Suppressed = 5,
	AIEVENT_HeardEnemy = 6,
	AIEVENT_DamagedEnemy = 7,
	AIEVENT_AttackedEnemyMelee = 8,
	AIEVENT_WeaponAcquired = 9,
	AIEVENT_NewThreatSpotted = 10,
	AIEVENT_NewThreatDetected = 11,
	AIEVENT_HeardNoise = 12,
	AIEVENT_EveryFrame = 13,
	AIEVENT_CantPathToEnemy = 14,
	AIEVENT_MAX_CORE = 15,
};

struct TScriptDef;
struct TAI;
struct TAITriggerBase;
struct TAIConditionProps;
struct IObject;
struct IAIHint;
struct TAIEventHandler {
	// vfptr /* +0x000 */, 1-slot vtable
	TAIEventHandler(); // aievents.cpp:383
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, aievents.cpp:388
	void UpdateProperties(); // aievents.cpp:395
	void ExecuteIfValid(TAI* pAI); // aievents.cpp:413
	TArray<TAITriggerBase> m_dTriggers; /* +0x004 */
	bool m_bExecuteOnce; /* +0x024 */
	bool m_bExecuted; /* +0x025 */
protected:
	TArray<TAIConditionProps> m_dConditionProps; /* +0x028 */
}; // sizeof 0x48

struct TAIEventDef {
	TAIEventDef() : pTriggerObject(0), szDlgType(0) {} // FUNCTION: SHH 0x105f7aa0
	IInstancePtr<IObject> pTriggerObject; /* +0x000 */
	TIDString sScriptName; /* +0x004 */
	TIDString idsEventName; /* +0x010 */
	char* szDlgType; /* +0x01C */
}; // sizeof 0x20

struct TAIEvents {
	// vfptr /* +0x000 */, 6-slot vtable
	TAIEvents(); // aievents.cpp:59
	~TAIEvents(); // aievents.h:80
	virtual bool Initialize(TAI* pAI); // vtbl slot 0, aievents.cpp:78
	virtual void UpdateProperties(); // vtbl slot 1, aievents.cpp:359
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 2, aievents.cpp:97
	virtual void HandleEvent(int eEvent, void* pScriptData); // vtbl slot 3, aievents.cpp:116
	virtual void AttachScript(int eEvent, const TIDString& scriptName); // vtbl slot 4, aievents.cpp:179
protected:
	virtual void HandleEventSpecial(int eEvent, void* pScriptData); // vtbl slot 5, aievents.cpp:196
	void ApplyConfidenceEffects(const TAIEventDef& eventDef); // aievents.cpp:153
	void TriggerObject(IObject* pObject); // aievents.cpp:292
	void TriggerScript(const TIDString& scriptName, void* pScriptData); // aievents.cpp:276
	void TriggerDialog(char* dlgType); // aievents.cpp:308
	void ClearHintTasks(); // aievents.cpp:324
	IAIHint* GetDestinationHint(); // aievents.cpp:340
	IAIHint* GetCurrentHint(); // aievents.cpp:354
	TAI* m_pAI; /* +0x004 */
	TAIEventDef m_dEventDefs[15]; /* +0x008 */
	TArray<TAIEventHandler> m_dEventHandlerArrays[15]; /* +0x1E8 */
}; // sizeof 0x3C8

extern const char* s_AIEventNamesCore[];

enum EAIEvent
{
	AIEVENT_INVALID = -1,
	AIEVENT_FirstThreatDetected = 0,
	AIEVENT_FirstThreatSpotted = 1,
	AIEVENT_TookDamage = 2,
	AIEVENT_SquadMemberTookDamage = 3,
	AIEVENT_SquadMemberDied = 4,
	AIEVENT_Suppressed = 5,
	AIEVENT_HeardEnemy = 6,
	AIEVENT_DamagedEnemy = 7,
	AIEVENT_AttackedEnemyMelee = 8,
	AIEVENT_WeaponAcquired = 9,
	AIEVENT_NewThreatSpotted = 10,
	AIEVENT_NewThreatDetected = 11,
	AIEVENT_HeardNoise = 12,
	AIEVENT_EveryFrame = 13,
	AIEVENT_CantPathToEnemy = 14,
	AIEVENT_MAX_CORE = 15,
};

#endif
