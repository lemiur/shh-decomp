#ifndef NM_PATHNODE_H
#define NM_PATHNODE_H

#include "nm_types.h"
#include "../../../Standard/StdDynArray.h"
#include "../../../Standard/StdMathVector.h"

struct TNM_PathNode
{
	unsigned int m_flags;
	float m_fCost;
	float m_fHeat;
	TNMEdgeLocater m_data;
	unsigned int m_dConnections[4];
	int m_nNumConnections;
	TVector m_vLocation;
	int id;
};

struct TNMPathNodeManager
{
	static bool AlreadyGeneratedList() { return s_bGenerated; }
	static void GeneratePathNodeList();
	static void CleanupList();
	static TArray<TNM_PathNode>& GetPathNodeList() { return s_dNodeList; }
	static void GetPathNodeIdx(TNMEdgeLocater areaedge, unsigned int& pathnodeidx);
	static void GetPathNodeIdx(TNMFaceLocater areaface, TArray<unsigned int>& pathnodeidx);

protected:
	static bool s_bGenerated;
	static TArray<TNM_PathNode> s_dNodeList;
	static unsigned int m_dPathNodeAreaBaseIdx[255];
};

#endif
