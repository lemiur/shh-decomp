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

inline unsigned short TNMEdge::GetAtrIdx() const
{
	return m_nEdgeAtrIdx;
}

inline TNMEdge::TNMEdge(unsigned int v1, unsigned int v2, unsigned short f1, unsigned short f2,
	unsigned char a1, unsigned char a2, unsigned short atrIdx)
{
	m_nV[0] = v1;
	m_nV[1] = v2;
	m_areaface[0].m_area = a1;
	m_areaface[0].m_face = f1;
	m_areaface[1].m_area = a2;
	m_areaface[1].m_face = f2;
	m_nEdgeAtrIdx = atrIdx;
}

inline void TNMEdge::SetAtrIdx(unsigned short atrIdx)
{
	m_nEdgeAtrIdx = atrIdx;
}

inline TNMFaceLocater TNMEdge::GetAreaFace1() const
{
	return m_areaface[0];
}

inline TNMFaceLocater TNMEdge::GetAreaFace2() const
{
	return m_areaface[1];
}

inline bool TNMEdge::AddAreaFace(TNMFaceLocater face)
{
	for (int i = 0; i < 2; ++i)
	{
		if (m_areaface[i].GetFaceIndex() == INVALID_INDEX
			&& m_areaface[i].GetAreaIndex() == static_cast<unsigned char>(-1))
		{
			m_areaface[i] = face;
			return true;
		}
	}
	return false;
}

inline bool operator==(const TNMEdge& e1, const TNMEdge& e2)
{
	bool bEqual = false;
	if (((e1.m_nV[0] == e2.m_nV[0] && e1.m_nV[1] == e2.m_nV[1])
			|| (e1.m_nV[0] == e2.m_nV[1] && e1.m_nV[1] == e2.m_nV[0]))
		&& ((e1.m_areaface[0].GetAreaIndex() == e2.m_areaface[0].GetAreaIndex()
				&& e1.m_areaface[1].GetAreaIndex() == e2.m_areaface[1].GetAreaIndex())
			|| (e1.m_areaface[0].GetAreaIndex() == e2.m_areaface[1].GetAreaIndex()
				&& e1.m_areaface[1].GetAreaIndex() == e2.m_areaface[0].GetAreaIndex()))
		&& e1.m_nEdgeAtrIdx == e2.m_nEdgeAtrIdx)
		bEqual = true;
	return bEqual;
}

inline TNMEdge::TNMEdge()
{
	m_nV[0] = static_cast<unsigned int>(-1);
	m_nV[1] = static_cast<unsigned int>(-1);
	m_nEdgeAtrIdx = INVALID_INDEX;
}

inline void TNMEdge::Binary_Serialize(TArchive& archive)
{
	archive << m_nV[0];
	archive << m_nV[1];
	m_areaface[0].Binary_Serialize(archive);
	m_areaface[1].Binary_Serialize(archive);
	archive << m_nEdgeAtrIdx;
}

inline TArchive& operator<<(TArchive& archive, TNMEdge& value)
{
	value.Binary_Serialize(archive);
	return archive;
}

#endif
