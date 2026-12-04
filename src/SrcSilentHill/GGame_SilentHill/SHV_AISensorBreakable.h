#ifndef SHV_AISENSORBREAKABLE_H
#define SHV_AISENSORBREAKABLE_H

#include "../../SrcCore/GCore/AISensorBase.h"
#include "StdDynArray.hpp"

struct IObject;
struct TAISensorBreakables : public TAISensorBase
{
	typedef TAISensorBase Parent;
	TAISensorBreakables(); // shv_aisensorbreakable.cpp:30
	virtual ~TAISensorBreakables(); // override, shv_aisensorbreakable.cpp:35
	virtual bool UpdateSensor(); // override, shv_aisensorbreakable.cpp:47
protected:
	void CreateBreakableMemoryFacts(const TArray<IObject *>& dList); // shv_aisensorbreakable.cpp:77
	void FilterBreakables(TArray<IObject *>& dList); // shv_aisensorbreakable.cpp:119
	TArray<IObject *> m_dListTemp; /* +0x020 */
}; // sizeof 0x40

#endif
