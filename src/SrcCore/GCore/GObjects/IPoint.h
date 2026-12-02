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

struct IPointWarp : public IPoint
{
	INSTANCE_DECLARE(IPointWarp, IPoint, true) // ipoint.h:35
	TString m_desc; /* +0x230 */
	int m_index; /* +0x234 */
	TArray<IInstancePtr<IObject> > m_dTriggerList; /* +0x238 */
	IPointWarp(); // ipoint.cpp:70
	virtual ~IPointWarp(); // override, ipoint.cpp:74
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // ipoint.cpp:77
	virtual const char* SlayEd_QueryDrawSpriteID(); // override, ipoint.cpp:85
	virtual void Prop_Serialize(); // override, ipoint.cpp:90
	struct TWarpData
	{
		int index; /* +0x000 */
		int id; /* +0x004 */
		IPointWarp* pData; /* +0x008 */
	}; // sizeof 0xC
	static void GetList(TArray<IPointWarp::TWarpData>& dList); // ipoint.cpp:100
	static IPointWarp* First(); // ipoint.cpp:154
	static IPointWarp* Next(); // ipoint.cpp:166
	static IPointWarp* Prev(); // ipoint.cpp:187
	static IPointWarp* Get(int idx); // ipoint.cpp:208
	static void WarpTo(IPointWarp* pTarget); // ipoint.cpp:223
protected:
	static int iMarker;
}; // sizeof 0x260

#endif
