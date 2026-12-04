#ifndef SHV_ICHANGECLIPPLANE_H
#define SHV_ICHANGECLIPPLANE_H

#include "IEntity.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TRndCamera;
struct IChangeClipPlane : public IEntity
{
	INSTANCE_DECLARE(IChangeClipPlane, IEntity, true) // FUNCTION: SHH 0x10e28250 // FUNCTION: SHH 0x10e28280 // FUNCTION: SHH 0x10e28310 // FUNCTION: SHH 0x10e28340 // FUNCTION: SHH 0x10e28360
	IChangeClipPlane(); // shv_ichangeclipplane.cpp:15
	virtual void Prop_Serialize(); // override, shv_ichangeclipplane.cpp:61
	virtual void Trigger(); // override, shv_ichangeclipplane.cpp:20
	virtual void UnTrigger(); // override, shv_ichangeclipplane.cpp:47
protected:
	float m_fNearClipValue; /* +0x210 */
	float m_fFarClipValue; /* +0x214 */
	float m_fOldNearClipValue; /* +0x218 */
	float m_fOldFarClipValue; /* +0x21C */
	TRndCamera* m_pSetOnCamera; /* +0x220 */
}; // sizeof 0x230

#endif
