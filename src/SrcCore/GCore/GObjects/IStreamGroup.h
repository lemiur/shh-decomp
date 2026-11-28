#ifndef ISTREAMGROUP_H
#define ISTREAMGROUP_H

#include "IEntity.h"

struct IStreamBucket;
struct IStreamGroup : public IEntity
{



	INSTANCE_DECLARE(IStreamGroup, IEntity, true) // FUNCTION: SHH 0x102b8260 // FUNCTION: SHH 0x102b8290 // FUNCTION: SHH 0x102b8320 // FUNCTION: SHH 0x102b8350 // FUNCTION: SHH 0x102b8370
	IStreamGroup(); // istreamgroup.cpp:14
	virtual ~IStreamGroup(); // istreamgroup.cpp:23
	virtual void Trigger(); // istreamgroup.cpp:73
	virtual void Prop_Serialize(); // istreamgroup.cpp:107
	virtual bool Init(); // istreamgroup.cpp:56
	bool ShouldLoadAtLevelLoad() const; // istreamgroup.cpp:82
	IInstancePtr<IStreamBucket> m_pStreamBucket; /* +0x220 */
	TArray<IInstancePtr<IObject> > m_dSpawnPointList; /* +0x224 */
	TArray<IInstancePtr<IObject> > m_dTriggerOnLoad; /* +0x244 */
	TArray<IInstancePtr<IObject> > m_dUnTriggerOnLoad; /* +0x264 */
	int m_index; /* +0x284 */
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
private:
	bool m_bLoadAtLevelLoad; /* +0x288 */
	static void StreamGroupLoadCallback(int groupIndex, void* pData); // istreamgroup.cpp:29
}; // sizeof 0x290 (X360: 0x280)

#endif
