#ifndef ICHARACTER_H
#define ICHARACTER_H

#include "IEntity.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "StdIDString.hpp"

namespace scripting { struct TSequence; }

// Partial: only the members that the units in this tree call. The X360 PDB records the whole class
// (icharacter.h, sizeof 0xA60 on X360); its layout and vtable are open work.
struct ICharacter : public IEntity /* +0x0 */ {
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("ICharacter", sizeof("ICharacter"), (unsigned char*)"ICharacter"); }
	bool IsCurrentState(const char* name) const;
	void Immunity_Clear(unsigned int options);
	void ExecuteScript(const TIDString& ScriptName, float delayTime, void* pData); // icharacter.cpp:7367
	void Rumble(const char* pName, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range); // icharacter.cpp:5024
	void StopRumble(const char* pName); // icharacter.cpp:5029
	void Health_InitialSetup(float health);
	float Health_Get() const;
	float Health_GetMax() const;
	void Health_SetAmount(float amount);
	void EnableFootstepsHACK();
	bool Phys_SetEnvironCollisions(bool enabled);
	bool Phys_SetDeathCollision(bool enabled);
	void Momentum_Clear();
	bool Phys_TurnOffAllCollisions();
	bool Phys_RestoreCollisions();
	int CreateGrowingBoundSet(float extraRadius, float extraHeight, int numBounds, float YOffset);
	int CreateGrowingBoundSet(float innerRadius, float outerRadius, float innerHeight, float outerHeight, int numBounds, float YOffset);
	bool EnableGrowingBound(bool bEnable, int boundSet, float growSpeed);
	void Stun_Change(float amount);
	bool IsAIControlled() const;
	void EnableAI(bool bEnabled);
	void OfferDodgeToTarget(const char* key, bool bActivate, int index);
	bool ExecutingGoto(IObject* pObject) const;
	void BindSequenceTrigger(int objectID, const scripting::TSequence* seq, int triggerAnimTick, int unTriggerAnimTick, bool triggerOnEnter, bool unTriggerOnExit);
};

struct TXMLPropertyFormatter;
struct TCharacterLoadInfo {
	// vfptr /* +0x000 */, 3-slot vtable
	static const char* XML_GetRootName(); // icharacter.h:117
	TCharacterLoadInfo(); // icharacter.cpp:198
	virtual ~TCharacterLoadInfo(); // vtbl slot 0, icharacter.cpp:202
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 1, icharacter.cpp:206
	virtual void PreCache(); // vtbl slot 2, icharacter.cpp:214
	TArray<TString> m_eventFiles; /* +0x004 */
	TArray<TString> m_capsuleFiles; /* +0x024 */
	TString m_customFootstepRuleFile; /* +0x044 */
	TString m_customBoneInfoFile; /* +0x048 */
}; // sizeof 0x4C

struct TCharacterBoneInfo {
	// vfptr /* +0x000 */, 3-slot vtable
	static const char* XML_GetRootName(); // icharacter.h:131
	TCharacterBoneInfo(); // icharacter.cpp:264
	virtual ~TCharacterBoneInfo(); // vtbl slot 0, icharacter.cpp:268
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 1, icharacter.cpp:272
	virtual void PreCache(); // vtbl slot 2, icharacter.cpp:281
	TIDString m_headBoneName; /* +0x004 */
	TIDString m_chestBoneName; /* +0x010 */
	TIDString m_targetingBone; /* +0x01C */
	TIDString m_rightWeaponAttachment; /* +0x028 */
	TIDString m_leftWeaponAttachment; /* +0x034 */
}; // sizeof 0x40

#endif
