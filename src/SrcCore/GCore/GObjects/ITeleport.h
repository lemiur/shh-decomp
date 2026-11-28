#ifndef ITELEPORT_H
#define ITELEPORT_H

#include "IEntity.h"

















struct ICharacter;
struct ITeleportTarget : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ITeleportTarget, IEntity, true) // FUNCTION: SHH 0x10381ac0 // FUNCTION: SHH 0x10381af0 // FUNCTION: SHH 0x10381b80 // FUNCTION: SHH 0x10381bb0 // FUNCTION: SHH 0x10381bd0
	bool m_affectRotation; /* +0x220 */
	bool m_teleportCamera; /* +0x221 */
	ITeleportTarget(); // iteleport.cpp:27
	virtual ~ITeleportTarget(); // override, iteleport.cpp:36
	virtual bool Init(); // override, iteleport.cpp:39
	virtual void Trigger(); // override, iteleport.cpp:58
	virtual void Prop_Serialize(); // override, iteleport.cpp:97
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iteleport.cpp:107
	virtual void TeleportCharacter(ICharacter* pChar, bool bClearSequence); // vtbl slot 130, iteleport.cpp:71
	ICharacter* GetCharacter() const; // iteleport.cpp:117
protected:
	IInstancePtr<IObject> m_pCharacter; /* +0x224 */
	int m_triggeredCount; /* +0x228 */
	bool m_bSnapToGround; /* +0x22C */
	bool m_bResetSequence; /* +0x22D */
}; // sizeof 0x230 (X360: 0x220)

#endif
