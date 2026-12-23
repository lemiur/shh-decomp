#ifndef IPATROLNODE_H
#define IPATROLNODE_H
#include "VariableOperationNames.h"
#include "IAIHint.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TAI;
template <class T> struct TArray;
struct TInstRenderData;
struct IPatrolNode : public IAIHint
{
	INSTANCE_DECLARE(IPatrolNode, IAIHint, true) // FUNCTION: SHH 0x106d08a0 // FUNCTION: SHH 0x106d08d0 // FUNCTION: SHH 0x106d0970 // FUNCTION: SHH 0x106d09a0 // FUNCTION: SHH 0x106d09c0
	IPatrolNode(); // ipatrolnode.cpp:24
	virtual ~IPatrolNode(); // override, ipatrolnode.cpp:36
	virtual bool Init(); // override, ipatrolnode.cpp:41
	virtual void HandleArrival(TAI* pAI); // override, ipatrolnode.cpp:46
	virtual void HandleDeparture(TAI* pAI); // override, ipatrolnode.cpp:51
	virtual void HandleUseComplete(TAI* pAI); // override, ipatrolnode.cpp:56
	virtual void Prop_Serialize(); // override, ipatrolnode.cpp:65
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 146, ipatrolnode.cpp:70
	virtual const char* SlayEd_QueryDrawSpriteID(); // ipatrolnode.cpp:75
}; // sizeof 0x380

#endif
