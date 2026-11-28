#ifndef IOBJECTDELETER_H
#define IOBJECTDELETER_H

#include "IEntity.h"

struct IObjectDeleter : public IEntity
{









	INSTANCE_DECLARE(IObjectDeleter, IEntity, true) // FUNCTION: SHH 0x104d47a0 // FUNCTION: SHH 0x104d47d0 // FUNCTION: SHH 0x104d4860 // FUNCTION: SHH 0x104d4890 // FUNCTION: SHH 0x104d48b0
	IObjectDeleter(); // iobjectdeleter.cpp:36
	virtual ~IObjectDeleter(); // iobjectdeleter.cpp:49
	virtual void Prop_Serialize(); // iobjectdeleter.cpp:54
	virtual void Trigger(); // iobjectdeleter.cpp:79
	virtual bool Init(); // iobjectdeleter.cpp:71
	void ApplyTrigger(IObject* pObject); // iobjectdeleter.cpp:152
	TArray<IInstancePtr<IObject> > m_aObjectList; /* +0x220 */
	bool m_bDestroyDelayed; /* +0x240 */
	float m_destroyDelayTime; /* +0x244 */
	unsigned int m_visibilityTraceSource; /* +0x248 */
	bool m_bCheckVisibility; /* +0x24C */
	float m_maxRange; /* +0x250 */
	float m_minRange; /* +0x254 */
	bool m_bDeleteWhenInvisible; /* +0x258 */
	TArray<TTypeInfoPrim> m_dClassTypes; /* +0x25C */
	bool m_bClassTypesAffectGhosted; /* +0x27C */
	TArray<IInstancePtr<IObject> > m_dpDeleteAssociatedObjects; /* +0x280 */
	TArray<unsigned int> m_dDeleteAssociatedObjectsID; /* +0x2A0 */
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
}; // sizeof 0x2C0 (X360: 0x2B0)

extern const char* g_dObjectDeleterTraceSourceDesc[4];

#endif
