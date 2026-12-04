#ifndef AIPATHKNOWLEDGEMGR_H
#define AIPATHKNOWLEDGEMGR_H

#include "AIPathFinder.h"
#include "StdMap.h"

enum EAIPathResult {
	PATHRESULT_INVALID = -1,
	PATHRESULT_PathFound = 0,
	PATHRESULT_PathNotFound,
	PATHRESULT_Count,
};

struct TAI;

struct TAIPathKnowledgeMgr
{
	TAIPathKnowledgeMgr();
	~TAIPathKnowledgeMgr();
	bool Initialize(TAI* pAI);
	void RegisterPathKnowledge(int nStartNodeID, int nEndNodeID, EAIPathType ePathType, EAIPathResult ePathResult);
	EAIPathResult GetPathKnowledge(int nStartNodeID, int nEndNodeID, EAIPathType ePathType);
	void ClearPathKnowledge();
	TAIPath& GetCachedPath() { return m_cachedPath; }
	void SetCachedPath(TAIPath& path, int nStartNodeID, int nEndNodeID)
	{
		m_cachedPath = path;
		m_nCachedPathStart = nStartNodeID;
		m_nCachedPathEnd = nEndNodeID;
	}
	void GetCachedPathInfo(int& nStartNodeID, int& nEndNodeID)
	{
		nStartNodeID = m_nCachedPathStart;
		nEndNodeID = m_nCachedPathEnd;
	}

protected:
	unsigned int GetPairHash(int nStartNodeID, int nEndNodeID, EAIPathType ePathType);
	TAI* m_pAI;
	TMap<unsigned int, EAIPathResult> m_dCacheMap;
	TAIPath m_cachedPath;
	int m_nCachedPathStart;
	int m_nCachedPathEnd;
};

#endif
