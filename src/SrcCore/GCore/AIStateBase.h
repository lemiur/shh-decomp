#ifndef AISTATEBASE_H
#define AISTATEBASE_H

#include "AIDebug.h"
#include "AIEnumValues.h"
#include "StdIDString.hpp"

struct TAI;

enum EAIStateStatus
{
	STATESTATUS_INVALID = -1,
	STATESTATUS_Ready = 0,
	STATESTATUS_NotReady = 1,
	STATESTATUS_Complete = 2,
	STATESTATUS_Failed = 3,
	STATESTATUS_MAX_CORE = 4,
}; // sizeof 0x4

struct TAIStateBase : public TAIObjectBase
{
	TAIStateBase();
	virtual ~TAIStateBase() {}
	virtual bool Initialize(TAI* pAI);
	virtual void Uninitialize();
	virtual void Update() = 0;
	virtual TAIStateBase* Clone() = 0;
	EAIStateStatus GetStatus() const { return m_eStateStatus; }
	virtual void NotifyActionComplete();
	void NotifyHintOfDeparture();
	void ForceFail() { m_eStateStatus = STATESTATUS_Failed; }
	virtual void OnMapUnload();
protected:
	EAIStateStatus m_eStateStatus; /* +0x004 */
	TAI* m_pAI; /* +0x008 */
	float m_fActivationTime; /* +0x00C */
public:
	EAIState m_eStateType; /* +0x010 */
	TIDString m_sStateName; /* +0x014 */
}; // sizeof 0x20

#endif
