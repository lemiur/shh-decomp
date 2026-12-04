#ifndef HAVOKCONSTRAINTAPI_H
#define HAVOKCONSTRAINTAPI_H

#include "../../Slayer/Tools/HavokTools/HavokReflection.h"

// The constraint interfaces used by the engine wrapper.
class hkpConstraintData : public hkReferencedObject
{
};

class hkpConstraintInstance : public hkReferencedObject
{
public:
	enum ConstraintPriority
	{
		PRIORITY_INVALID = 0,
		PRIORITY_PSI,
		PRIORITY_TOI,
		PRIORITY_TOI_HIGHER,
		PRIORITY_TOI_FORCED
	};
protected: class hkpConstraintOwner* m_owner; public:
	void setPriority(ConstraintPriority priority); class hkpConstraintOwner* getOwner() const { return m_owner; }
};

#endif
