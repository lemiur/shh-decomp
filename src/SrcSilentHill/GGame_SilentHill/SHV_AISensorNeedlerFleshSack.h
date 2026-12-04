#ifndef SHV_AISENSORNEEDLERFLESHSACK_H
#define SHV_AISENSORNEEDLERFLESHSACK_H

#include "../../SrcCore/GCore/AISensorBase.h"

struct TAI;
struct TAISensorNeedlerFleshSack : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorNeedlerFleshSack(); // shv_aisensorneedlerfleshsack.cpp:44
	virtual ~TAISensorNeedlerFleshSack(); // override, shv_aisensorneedlerfleshsack.cpp:48
	virtual void InitSensor(EAISensorType eSensorType, TAI* pAI); // override, shv_aisensorneedlerfleshsack.cpp:61
	virtual bool UpdateSensor(); // override, shv_aisensorneedlerfleshsack.cpp:99
	virtual void NotifyDatabaseRefreshed(); // override, shv_aisensorneedlerfleshsack.cpp:75
protected:
	bool CheckAimingAtFleshSack(); // shv_aisensorneedlerfleshsack.cpp:128
	bool CheckAggressionLevel(); // shv_aisensorneedlerfleshsack.cpp:246
	int m_nFleshSackBoneIndex; /* +0x020 */
	float m_fLastTimeAimedAt; /* +0x024 */
}; // sizeof 0x28

#endif
