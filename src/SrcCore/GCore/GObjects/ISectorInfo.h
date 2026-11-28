#ifndef ISECTORINFO_H
#define ISECTORINFO_H

#include "IEntity.h"

// Partial: only the class's run-time type, which Prop_AddInstPtr<ISectorInfo> needs. The X360 PDB records the
// whole class (isectorinfo.h, sizeof 0x260 on X360); its members and virtuals are open work.
struct ISectorInfo : public IEntity /* +0x0 */ {
	RTTI_DECLARE(ISectorInfo, IEntity) // isectorinfo.h:57
};

#endif
