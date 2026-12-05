#ifndef ICONTAINMENTREGION_H
#define ICONTAINMENTREGION_H

#include "IAIHintRegion.h"
#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct ICharacter;
struct TArchive;
struct TInstRenderData;
struct TAI;
struct TVector;
struct IAIHint;

// The sort record of the hint list; its home is not recorded, and only this unit uses it.
struct THintSortInfo {
	float fRandValue; /* +0x000 */
	IAIHint* pHint; /* +0x004 */
}; // sizeof 0x8

struct IContainmentRegion : public IAIHintRegion /* +0x0 */ {
	INSTANCE_DECLARE(IContainmentRegion, IAIHintRegion, true) // FUNCTION: SHH 0x106c04c0 // FUNCTION: SHH 0x106c04f0 // FUNCTION: SHH 0x106c0590 // FUNCTION: SHH 0x106c05c0 // FUNCTION: SHH 0x106c05e0
	IContainmentRegion(); // icontainmentregion.cpp:62
	// [compiler-generated] IContainmentRegion(const IContainmentRegion&);
	virtual ~IContainmentRegion(); // override, icontainmentregion.cpp:82
	virtual bool Init(); // override, icontainmentregion.cpp:96
	virtual bool ValidForCharacter(ICharacter* pCharacter); // override, icontainmentregion.cpp:241
	virtual void TriggerCharacter(ICharacter* pCharacter); // override, icontainmentregion.cpp:177
	virtual void UnTriggerCharacter(ICharacter* pCharacter); // override, icontainmentregion.cpp:183
	virtual void Trigger(); // override, icontainmentregion.cpp:160
	virtual void UnTrigger(); // override, icontainmentregion.cpp:171
	virtual void UnclaimHint(TAI* pAI); // PC only
	virtual void InitInLevel(); // override, icontainmentregion.cpp:122
	virtual bool SerializePersistentData(TArchive& aArchive); // override, icontainmentregion.cpp:140
	virtual void Prop_Serialize(); // override, icontainmentregion.cpp:482
	virtual void Script_Setup(); // override, icontainmentregion.cpp:472
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override, icontainmentregion.cpp:507
	const char* SlayEd_QueryDrawSpriteID(); // icontainmentregion.cpp:527
	virtual IAIHint* SelectDelegateHint(TAI* pAI, const TVector* pAttractPos, const TVector* pRepelPos, bool bClaimAutomatically); // override, icontainmentregion.cpp:387
	void NotifyAIInCombat(TAI* pAI); // icontainmentregion.cpp:256
	void AssignCharacter(ICharacter* pCharacter); // icontainmentregion.cpp:189
	bool SelectHintRandomly() const { return m_bSelectRandomHint; } // icontainmentregion.h:69
	TArray<IInstancePtr<IAIHint> >& GetHintList() { return m_dHintList; } // icontainmentregion.h:70
	bool ContainsSenses() const { return m_bContainSenses; } // icontainmentregion.h:71
protected:
	void SetEnabledForCharacters(bool bEnabled); // icontainmentregion.cpp:210
	void ShuffleHintList(); // icontainmentregion.cpp:292
	IAIHint* GetCurrentlySelectedDelegate(TAI* pAI); // icontainmentregion.cpp:323
	IAIHint* GetFirstValidDelegate(TAI* pAI, bool bClaimAutomatically); // icontainmentregion.cpp:348
	bool m_bIgnoreAfterCombat; /* +0x3B0 */
	bool m_bFirstTick; /* +0x3B1 */
	bool m_bEnableInitially; /* +0x3B2 */
	bool m_bContainSenses; /* +0x3B3 */
	TArray<IInstancePtr<ICharacter> > m_dAssignedChars; /* +0x3B4 */
	TArray<IInstancePtr<IAIHint> > m_dHintList; /* +0x3D4 */
	bool m_bSelectRandomHint; /* +0x3F4 */
	// [compiler-generated] IContainmentRegion& operator=(const IContainmentRegion&);
	// [compiler-generated] void __local_vftable_ctor_closure();
	// [compiler-generated] virtual void* __vecDelDtor(unsigned int); // vtbl slot 4
}; // sizeof 0x400

#endif
