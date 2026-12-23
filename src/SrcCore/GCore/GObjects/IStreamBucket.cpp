#include "IStreamBucket.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include <limits.h>
INSTANCE_IMPLEMENT(IStreamBucket, IEntity) // FUNCTION: SHH 0x102b6c10 // FUNCTION: SHH 0x102b6c20 // FUNCTION: SHH 0x102b6c30 // FUNCTION: SHH 0x102b6c40 // FUNCTION: SHH 0x102b6c50



// Starts without an index or size. The size, in megabytes, is set in the editor.
IStreamBucket::IStreamBucket() // FUNCTION: SHH 0x102b6c90
{
	m_index = -1;
	m_bucketSize = 0.0f;
	m_triggered = false;
}


// Nothing to release beyond the members.
IStreamBucket::~IStreamBucket() // FUNCTION: SHH 0x102b6ce0
{
}


// Only notes that the bucket has been triggered; nothing is loaded.
void IStreamBucket::Trigger() // FUNCTION: SHH 0x102b6d00
{
	Parent::Trigger();

	m_triggered = true;
}


// Exposes the bucket's size in megabytes, and stores its index.
void IStreamBucket::Prop_Serialize() // FUNCTION: SHH 0x102b6d20
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddFlt("Bucket Size (in MB)", m_bucketSize, 0, 1.0f, 200.0f);
	GetClassScriptDef()->Prop_AddInt("__BucketIndex", m_index, 2, INT_MIN, INT_MAX);
}



// Draws the bucket's icon in the editor.
void IStreamBucket::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x102b6da0
{
	dList.Add(new TInstRenderDataSprite("StreamBucket", 32.0f));
	Parent::SlayEd_QueryDrawInfo(dList);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x102b7080 ??_GIStreamBucket@@UAEPAXI@Z
// FUNCTION: SHH 0x102b7410 ??_E?$TScriptDefTemplate@UIStreamBucket@@@@UAEPAXI@Z
