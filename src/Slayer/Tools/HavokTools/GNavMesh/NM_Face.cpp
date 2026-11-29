#include "nm_area.h"
#include "tnavmesh.h"
#include "../../../Standard/StdDynArray.hpp"



void TNMFace::CalcBoundBox(unsigned char& areaidx) // STUB: SHH 0x10072050 // The PC caller uses out-of-line bounds helpers and a different vertex accessor sequence.
{
	TBoundBox emptyBound;
	if (!(m_bound == emptyBound))
		return;

	TNavMesh* navMesh = TNavMesh::GetSingleton();
	TNMArea* area = navMesh->GetArea(areaidx);
	for (unsigned char i = 0; i < EDGE_COUNT; i++)
	{
		TNMEdge* edge = area->GetEdge(GetEdgeIdx(i));
		m_bound.AddPoint(area->m_VertList.At(edge->m_nV[0]));
		m_bound.AddPoint(area->m_VertList.At(edge->m_nV[1]));
	}



}

// FUNCTION: SHH 0x10072000 (no PDB evidence: ??2@YAPAXI@Z)

// FUNCTION: SHH 0x10072710 (no PDB evidence: ??1TErrorString@@QAE@XZ)


// Compiler-generated in this object:
// STUB: SHH 0x10072020 ??_H@YGXPAXIHP6EPAX0@Z@Z // The original vector-array construction site for the generated iterator remains unresolved.

// STUB: SHH 0x100723c0 ?AddPoint@TBoundBox@@QAEXABUTVector@@@Z // The shared TBoundBox::AddPoint emits different component clamping code.
// FUNCTION: SHH 0x10072620 ?At@?$TArray@UTVector@@@@QAEAAUTVector@@H@Z
// FUNCTION: SHH 0x10072730 ?At@?$TArray@UTNMEdge@@@@QAEAAUTNMEdge@@H@Z
