#ifndef ISEQUENCER_H
#define ISEQUENCER_H

#include "IEntity.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "InstanceManager.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct IObject;
struct TGTickParams;
struct TInstRenderData;
// Triggers a list of objects at set times after it is triggered itself, or just one random item.
struct ISequencer_x : public IEntity /* +0x0 */
{
	INSTANCE_DECLARE(ISequencer_x, IEntity, true) // FUNCTION: SHH 0x104dbce0 // FUNCTION: SHH 0x104dbd10 // FUNCTION: SHH 0x104dbda0 // FUNCTION: SHH 0x104dbdd0 // FUNCTION: SHH 0x104dbdf0

	struct TSeqReference
	{
		int pId_safe; /* +0x000 */
		IInstancePtr<IObject> pId; /* +0x004 */
		TArray<IInstancePtr<IObject> > dObjects; /* +0x008 */
		TArray<int> dObjects_safe; /* +0x028 */
		float time; /* +0x048 */
		bool unTrigger; /* +0x04C */
		// Starts without objects, set to fire at time 0 and to trigger its objects rather than untrigger them.
		TSeqReference() { pId = 0; time = 0.0f; unTrigger = false; } // FUNCTION: SHH 0x104dc7c0
		// Exposes the item's time, its objects, the extra single object and whether to untrigger the list.
		void Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104dc8b0
		{
			pScriptDef->Prop_AddFlt("Time", time, 0, 0.0f, 1e38f);
			pScriptDef->Prop_AddInstPtrList("Objects", dObjects, 32, 0);
			pScriptDef->Prop_AddInstPtr("Item", pId, 0);
			pScriptDef->Prop_AddBool("UnTrigger object?", unTrigger, 0);
		}
	}; // sizeof 0x50

	TArray<ISequencer_x::TSeqReference> dReference; /* +0x220 */
	int m_nMode; /* +0x240 */
	bool initiated; /* +0x244 */
	float elapsedSinceInit; /* +0x248 */
	int iScanArray; /* +0x24C */
	IInstancePtr<IObject> pPreservePreviousTrigger; /* +0x250 */
	bool m_bLoop; /* +0x254 */

	ISequencer_x(); // isequencer.cpp:26
	virtual ~ISequencer_x(); // override, isequencer.cpp:43
	virtual void InitInLevel(); // override, isequencer.cpp:46
	virtual void Prop_Serialize(); // override, isequencer.cpp:76
	virtual void Tick(const TGTickParams& params); // override, isequencer.cpp:86
	virtual void Trigger(); // override, isequencer.cpp:162
	virtual void UnTrigger(); // override, isequencer.cpp:179
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override, isequencer.cpp:193
protected:
	virtual void TriggerSet(int iScan); // vtbl slot 149, isequencer.cpp:147
}; // sizeof 0x260

#endif
