#ifndef IATTACKOPPORTUNITY_H
#define IATTACKOPPORTUNITY_H
#include "VariableOperationNames.h"
#include "IAIHint.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TAI;
struct THintUsageRequest;
struct THintUsageResponse;
template <class T> struct TArray;
struct TInstRenderData;
struct IObject;
struct IAIHintRegion;
struct IAttackOpportunity : public IAIHint
{
	INSTANCE_DECLARE(IAttackOpportunity, IAIHint, true) // FUNCTION: SHH 0x106bea50 // FUNCTION: SHH 0x106bea80 // FUNCTION: SHH 0x106beb20 // FUNCTION: SHH 0x106beb50 // FUNCTION: SHH 0x106beb70
	enum EAIAttackOpMode
	{
		MODE_None = 0,
		MODE_AttackObject = 1,
		MODE_UseHint = 2,
	}; // sizeof 0x4
	enum EAIAttackOpUsageFlags
	{
		USAGE_NoFlags = 0,
		USAGE_RequiresLOSToAttacker = 1,
		USAGE_RequiresLOSToEnemy = 2,
		USAGE_UseFOVToEnemy = 4,
		USAGE_UseFOVToAttacker = 8,
	}; // sizeof 0x4
	IAttackOpportunity(); // iattackopportunity.cpp:73
	virtual ~IAttackOpportunity(); // override, iattackopportunity.cpp:80
	virtual bool Init(); // override, iattackopportunity.cpp:93
	virtual void InitInLevel(); // override, iattackopportunity.cpp:120
	virtual bool IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness); // override, iattackopportunity.cpp:150
	virtual void Prop_Serialize(); // override, iattackopportunity.cpp:281
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 146, iattackopportunity.cpp:316
	virtual const char* SlayEd_QueryDrawSpriteID(); // iattackopportunity.cpp:340
	unsigned int GetUsageFlags() { return m_usageFlags; }
	IInstancePtr<IObject> GetAttackObject() { return m_pAttackObj; }
	EAIAttackOpMode GetMode() { return (EAIAttackOpMode)m_eMode; }
protected:
	int m_eMode; /* +0x380 */
	unsigned int m_usageFlags; /* +0x384 */
	float m_fAttackerRangeToEnemy; /* +0x388 */
	float m_fFOVToEnemy; /* +0x38C */
	float m_fFOVToAttacker; /* +0x390 */
	IInstancePtr<IObject> m_pAttackObj; /* +0x394 */
	float m_fAttackObjRangeToEnemy; /* +0x398 */
	IInstancePtr<IAIHintRegion> m_pAttackerInRegion; /* +0x39C */
	IInstancePtr<IAIHintRegion> m_pEnemyInRegion; /* +0x3A0 */
	TVector m_vVisibilityPos; /* +0x3B0 */ // check alignment
}; // sizeof 0x3C0

#endif
