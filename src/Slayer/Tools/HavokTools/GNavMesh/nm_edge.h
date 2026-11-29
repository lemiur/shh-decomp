#ifndef NM_EDGE_H
#define NM_EDGE_H

#include "nm_types.h"

struct TNMEdge
{
	enum { VERTEX_COUNT = 2, INVALID_INDEX = 0xffff };

	unsigned int m_nV[VERTEX_COUNT];
	TNMFaceLocater m_areaface[2];
	unsigned short m_nEdgeAtrIdx;

	TNMEdge();
	TNMEdge(unsigned int v1, unsigned int v2, unsigned short f1, unsigned short f2, unsigned char a1, unsigned char a2, unsigned short atrIdx);
	TNMEdge(unsigned int v1, unsigned int v2, TNMFaceLocater face1, TNMFaceLocater face2, unsigned short atrIdx);
	unsigned short GetAtrIdx() const;
	void SetAtrIdx(unsigned short atrIdx);
	TNMFaceLocater GetAreaFace1() const;
	TNMFaceLocater GetAreaFace2() const;
	void SetAreaFace1(TNMFaceLocater face);
	void SetAreaFace2(TNMFaceLocater face);
	bool AddAreaFace(TNMFaceLocater face);
	void Binary_Serialize(TArchive& archive);
};

#endif
