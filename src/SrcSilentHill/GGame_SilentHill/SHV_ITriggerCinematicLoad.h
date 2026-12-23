#ifndef SHV_ITRIGGERCINEMATICLOAD_H
#define SHV_ITRIGGERCINEMATICLOAD_H
#include "SHV_CharClassNames.h"
#include "IEntity.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct IStreamedCinematicManager;
struct ITriggerCinematicLoad : public IEntity
{
	INSTANCE_DECLARE(ITriggerCinematicLoad, IEntity, true) // FUNCTION: SHH 0x10ee2290 // FUNCTION: SHH 0x10ee22c0 // FUNCTION: SHH 0x10ee2350 // FUNCTION: SHH 0x10ee2380 // FUNCTION: SHH 0x10ee23a0
protected:
	IInstancePtr<IStreamedCinematicManager> m_pTriggerCinematic;

public:
	ITriggerCinematicLoad();
	virtual bool Init();
	virtual void Trigger();
	virtual void Prop_Serialize();
	static void LoadCinematicAtIndex(int index);
};

#endif
