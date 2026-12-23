#include "nm_area.h"
#include "tnavmesh.h"
#include "StdDynArray.hpp"

TNMFaceLocater TNMFaceLocater::INVALID_LOCATOR;
// Works out the face's bounds from its edges in the global nav mesh, unless they are already known.
void TNMFace::CalcBoundBox(unsigned char& areaidx) // FUNCTION: SHH 0x10072050
{
	if (m_bound != TBoundBox())
		return;

	TNavMesh* pNavMesh = TNavMesh::GetSingleton();
	TNMArea* pArea = pNavMesh->GetArea(areaidx);

	for (unsigned char faceedge = 0; faceedge < EDGE_COUNT; ++faceedge)
	{
		unsigned short edgeidx = GetEdgeIdx(faceedge);
		const TNMEdge* edge = pArea->GetEdge(edgeidx);

		m_bound.AddPoint(pArea->m_VertList[edge->m_nV[0]]);
		m_bound.AddPoint(pArea->m_VertList[edge->m_nV[1]]);
	}
}

// FUNCTION: SHH 0x10072000 (no PDB evidence: ??2@YAPAXI@Z)

// FUNCTION: SHH 0x10072710 (no PDB evidence: ??1TErrorString@@QAE@XZ)


// Compiler-generated in this object:
// FUNCTION: SHH 0x10072020 ??_H@YGXPAXIHP6EPAX0@Z@Z

// FUNCTION: SHH 0x100723c0 ?AddPoint@TBoundBox@@QAEXABUTVector@@@Z
// FUNCTION: SHH 0x10072620 ?At@?$TArray@UTVector@@@@QAEAAUTVector@@H@Z
// FUNCTION: SHH 0x10072730 ?At@?$TArray@UTNMEdge@@@@QAEAAUTNMEdge@@H@Z
