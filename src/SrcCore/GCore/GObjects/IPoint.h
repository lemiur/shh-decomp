#ifndef IPOINT_H
#define IPOINT_H

#include "IEntity.h"

struct ICharacter;

// Partial: the run-time types and the members the units in this tree use. The X360 PDB records both classes
// (ipoint.h); their virtuals and the rest of IPointSpawnPlayer are open work. The offsets are the PC ones.
struct IPoint : public IEntity /* +0x0 */ {
	RTTI_DECLARE(IPoint, IEntity) // ipoint.h:20
	IPoint();
	virtual ~IPoint();
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	bool m_bShowDirection; /* +0x220 */
}; // sizeof 0x230 (X360: 0x220)

struct IPointSpawnPlayer : public IPoint /* +0x0 */ {
	RTTI_DECLARE(IPointSpawnPlayer, IPoint)
	bool ShouldSpawnPlayer() const; // ipoint.cpp:302
	TArray<IInstancePtr<IObject> > m_dInitialTriggerList; /* +0x230 */
	IInstancePtr<ICharacter> m_pPlayer; /* +0x250 */
	IInstancePtr<IObject> m_pPlayerDeathTrigger; /* +0x254 */
	IInstancePtr<IObject> m_pSpawnTrigger; /* +0x258 */
};

#endif
