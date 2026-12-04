#ifndef IPATROLPATH_H
#define IPATROLPATH_H

#include "GObjects/IEntity.h"
#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct IPatrolNode;
struct ICharacter;
struct TInstRenderData;

struct IPatrolPath : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IPatrolPath, IEntity, true) // FUNCTION: SHH 0x106d1ec0 // FUNCTION: SHH 0x106d1ef0 // FUNCTION: SHH 0x106d1f80 // FUNCTION: SHH 0x106d1fb0 // FUNCTION: SHH 0x106d1fd0

	enum ECompleteAction {
		EndPatrol = 0,
		Loop = 1,
		Reverse = 2,
	}; // sizeof 0x4

	IPatrolPath();
	virtual ~IPatrolPath();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void OrderPatrol(ICharacter* pCharacter);
	virtual void CancelPatrol(ICharacter* pCharacter);
	virtual void NotifyStartPatrol(ICharacter* pCharacter, unsigned int iDestNode);
	virtual void NotifyEndPatrol(ICharacter* pCharacter);
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();

	int GetRecentNode() { return m_iRecentNode; }
	ICharacter* GetCurrentPatroller() { return m_pCurrentPatroller; }
	unsigned int GetNumNodes() { return m_dPatrolNodes.Length(); }
	IPatrolNode* GetNodeAtIndex(unsigned int iNode) { return m_dPatrolNodes.At(iNode); }
	IPatrolPath::ECompleteAction GetOnCompleteAction() { return (ECompleteAction)m_eOnCompleteAction; }
	void NotifyPatrolComplete();

protected:
	int m_iRecentNode; /* +0x220 */
	unsigned int m_eOnCompleteAction; /* +0x224 */
	IInstancePtr<ICharacter> m_pTriggerPatroller; /* +0x228 */
	IInstancePtr<ICharacter> m_pCurrentPatroller; /* +0x22C */
	TArray<IInstancePtr<IPatrolNode> > m_dPatrolNodes; /* +0x230 */
	TArray<IInstancePtr<IObject> > m_dTriggerWhenDone; /* +0x250 */
}; // sizeof 0x270

#endif
