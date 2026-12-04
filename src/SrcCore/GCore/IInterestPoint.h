#ifndef IINTERESTPOINT_H
#define IINTERESTPOINT_H

#include "IAIHint.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TAI;
template <class T> struct TArray;
struct TInstRenderData;
struct IInterestPoint : public IAIHint
{
	INSTANCE_DECLARE(IInterestPoint, IAIHint, true) // FUNCTION: SHH 0x106c5070 // FUNCTION: SHH 0x106c50a0 // FUNCTION: SHH 0x106c5140 // FUNCTION: SHH 0x106c5170 // FUNCTION: SHH 0x106c5190
	IInterestPoint(); // iinterestpoint.cpp:39
	virtual ~IInterestPoint(); // override, iinterestpoint.cpp:45
	virtual void HandleUseComplete(TAI* pAI); // override, iinterestpoint.cpp:50
	virtual void Prop_Serialize(); // override, iinterestpoint.cpp:55
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 146, iinterestpoint.cpp:71
	virtual const char* SlayEd_QueryDrawSpriteID(); // iinterestpoint.cpp:76
	void SetInterestPointType(const TIDString& type) { m_interestPointType = type; }
	const TIDString& GetInterestPointType() const { return m_interestPointType; }
protected:
	TIDString m_interestPointType; /* +0x380 */
}; // sizeof 0x390

#endif
