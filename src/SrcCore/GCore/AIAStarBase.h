#ifndef AIASTARBASE_H
#define AIASTARBASE_H

#include <float.h>
#include "AIDebug.h"

struct TString;
struct TAI;

struct TAIAStarNodeBase : public TAIObjectBase
{
	TAIAStarNodeBase()
		: m_Fitness(FLT_MAX), m_Goal(0.0f), m_Heuristic(0.0f),
		  m_pNext(0), m_pPrev(0), m_pAStarParent(0)
	{
		m_AStarNodeID = (unsigned int)-1;
	}
	virtual ~TAIAStarNodeBase() {} // FUNCTION: SHH 0x105d82d0
	void Reset() // FUNCTION: SHH 0x105da880
	{
		m_Fitness = FLT_MAX;
		m_Goal = 0.0f;
		m_Heuristic = 0.0f;
		m_pNext = 0;
		m_pPrev = 0;
		m_pAStarParent = 0;
		m_AStarNodeID = (unsigned int)-1;
	}
	float GetCost() { return m_Goal; }
	unsigned int m_AStarNodeID; /* +0x004 */
	float m_Fitness; /* +0x008 */
	float m_Goal; /* +0x00C */
	float m_Heuristic; /* +0x010 */
	TAIAStarNodeBase* m_pNext; /* +0x014 */
	TAIAStarNodeBase* m_pPrev; /* +0x018 */
	TAIAStarNodeBase* m_pAStarParent; /* +0x01C */
	virtual void RenderDebug() {} // FUNCTION: SHH 0x105d8300
	virtual void DebugText(TString& text) {} // FUNCTION: SHH 0x105d8310
}; // sizeof 0x20

template <class TNode, class TMap>
struct TAIAStarStorageBase : public TAIObjectBase
{
	TNode* CreateAStarNode(unsigned int);
	void DestroyAStarNode(TNode*);
	void ResetAStarStorage();
	void AddToOpenList(TNode*, TMap*);
	void AddToClosedList(TNode*, TMap*);
	void RemoveFromOpenList(TNode*);
	void RemoveFromClosedList(TNode*);
	TNode* FindInOpenList(unsigned int);
	TNode* FindInClosedList(unsigned int);
	TNode* RemoveCheapestOpenNode();
}; // sizeof 0x4

template <class TMap, class TGoal, class TStorage, class TNode>
struct TAStarBase : public TAIObjectBase
{
	TAStarBase();
	virtual ~TAStarBase();
	void InitAStar(TMap* pMap, TGoal* pGoal, TStorage* pStorage);
	void SetAStarSource(unsigned int nodeID);
	void SetAStarDest(unsigned int nodeID);
	void RunAStar(TAI* pAI);
	TNode* GetAStarNodeCur() { return m_pAStarNodeCur; }
	TStorage* GetAStarStorage() { return m_pAStarStorage; }
	TMap* GetAStarMap() { return m_pAStarMap; }
	TGoal* GetAStarGoal() { return m_pAStarGoal; }
	unsigned int GetSourceID() { return m_AStarNodeSourceID; }
	unsigned int GetDestID() { return m_AStarNodeDestID; }
	virtual void RenderDebug() {}
	virtual void DebugText(TString& text) {}
protected:
	TStorage* m_pAStarStorage; /* +0x004 */
	TGoal* m_pAStarGoal; /* +0x008 */
	TMap* m_pAStarMap; /* +0x00C */
	TNode* m_pAStarNodeCur; /* +0x010 */
	unsigned int m_AStarNodeSourceID; /* +0x014 */
	unsigned int m_AStarNodeDestID; /* +0x018 */
}; // sizeof 0x1C

#endif
