#ifndef ISTREAMBUCKET_H
#define ISTREAMBUCKET_H

#include "IEntity.h"

struct IStreamBucket : public IEntity
{



	INSTANCE_DECLARE(IStreamBucket, IEntity, true) // FUNCTION: SHH 0x102b6f60 // FUNCTION: SHH 0x102b6f90 // FUNCTION: SHH 0x102b7020 // FUNCTION: SHH 0x102b7050 // FUNCTION: SHH 0x102b7070
	IStreamBucket(); // istreambucket.cpp:11
	virtual ~IStreamBucket(); // istreambucket.cpp:20
	virtual void Trigger(); // istreambucket.cpp:26
	virtual void Prop_Serialize(); // istreambucket.cpp:35
	bool m_triggered; /* +0x220 */
	float m_bucketSize; /* +0x224 */
	int m_index; /* +0x228 */
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
}; // sizeof 0x230 (X360: 0x220)

#endif
