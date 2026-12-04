#ifndef IFLEETOREGION_H
#define IFLEETOREGION_H

#include "IAIHintRegion.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TAI;
struct THintUsageRequest;
struct THintUsageResponse;
template <class T> struct TArray;
struct TInstRenderData;
struct TVector;
struct IFleeToRegion : public IAIHintRegion
{
	INSTANCE_DECLARE(IFleeToRegion, IAIHintRegion, true) // FUNCTION: SHH 0x106c48c0 // FUNCTION: SHH 0x106c48f0 // FUNCTION: SHH 0x106c4990 // FUNCTION: SHH 0x106c49c0 // FUNCTION: SHH 0x106c49e0
	IFleeToRegion(); // ifleetoregion.cpp:34
	virtual ~IFleeToRegion(); // override, ifleetoregion.cpp:46
	virtual bool Init(); // override, ifleetoregion.cpp:56
	virtual void HandleArrival(TAI* pAI); // override, ifleetoregion.cpp:72
	virtual void HandleDeparture(TAI* pAI); // override, ifleetoregion.cpp:83
	virtual void HandleUseComplete(TAI* pAI); // override, ifleetoregion.cpp:93
	virtual bool IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness); // override, ifleetoregion.cpp:115
	virtual bool GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response); // override, ifleetoregion.cpp:136
	virtual void Prop_Serialize(); // override, ifleetoregion.cpp:104
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // override, ifleetoregion.cpp:167
	virtual const char* SlayEd_QueryDrawSpriteID(); // ifleetoregion.cpp:172
protected:
	bool GetRandomPosition(TVector& vPosition); // ifleetoregion.cpp:153
}; // sizeof 0x3B0

#endif
