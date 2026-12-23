#ifndef IINFOBOUND_H
#define IINFOBOUND_H
#include "VariableOperationNames.h"
#include "ITrigger.h"

struct IObject;
struct TVector;
struct TString;

// The descriptions of the info bound types, indexed by IInfoBound::m_type.
extern const char* g_dInfoBoundDesc[];
// The number of info bound types. The name is invented; the value is in the bytes.
#define INFOBOUND_TYPE_COUNT 34


struct IInfoBound : public ITriggerBound /* +0x0 */ {
	INSTANCE_DECLARE(IInfoBound, ITriggerBound, true) // FUNCTION: SHH 0x1035bb80 // FUNCTION: SHH 0x1035bbb0 // FUNCTION: SHH 0x1035bd80 // FUNCTION: SHH 0x1035bdb0 // FUNCTION: SHH 0x1035bdd0
	IInfoBound(); // iinfobound.cpp:71
	virtual void Prop_Serialize(); // override, iinfobound.cpp:78
	static bool IsInInfoBound(IObject* pObject, unsigned int type, TVector* pvGrabBoundFacing, int* pBoundID, TString* pBoundName); // iinfobound.cpp:86
	static IObject* GetTouchingInfoBound(IObject* pObject, int nTypes, unsigned int* types); // iinfobound.cpp:121
	unsigned int GetType() { return m_type; } // iinfobound.h:25
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iinfobound.cpp:153
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, iinfobound.cpp:166
protected:
	unsigned int m_type; /* +0x370 */
	bool m_bShowFacing; /* +0x374 */
}; // sizeof 0x380 (X360: 0x370)

#endif
