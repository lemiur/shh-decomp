#ifndef RNDPORTAL_H
#define RNDPORTAL_H

#include "../../../Standard/StdMathBound.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/StdMathPlane.h"
#include "StdGlobalResource.h"
#include "scene/RndConvexHull.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
struct TRndSector;
struct TRndConvexHull;
#include "../../../Standard/StdArchive.h"
struct TRndPortal
{
	TResource<TRndSector> m_pAdjacentSector;
	char m_pAdjacentSectorName[64];
	char* m_pName;
	TPlane m_plane;
	TVector m_pVertices[16];
	unsigned short m_numVertices;
	unsigned short m_flags;
	bool m_bIsEnabled[2];
	TRndConvexHull* m_pVolumeHull;
	TBoundSphere m_bound;
	unsigned char m_clipCoherency;

	TRndPortal();
	~TRndPortal();
	void LoadFromArchive(TArchive& archive);
	TRndConvexHull* GetVolumeHull();
	TIDString Name();
	void SetActive(bool isActive);
	const char* GetAdjacentSectorName();
	void SetAdjacentSector(TResource<TRndSector> sector);
	TResource<TRndSector> GetAdjacentSector();
};
// Returns the portal's name as a hashed ID.
inline TIDString TRndPortal::Name() // FUNCTION: SHH 0x110fd990
{
	return TIDString(m_pName);
}
// Frees the portal's name and its volume hull.
inline TRndPortal::~TRndPortal()
{
	if (m_pName)
	{
		delete[] m_pName;
		m_pName = 0;
	}
	delete m_pVolumeHull;
	m_pVolumeHull = 0;
}
// Starts as an enabled portal with no name, no vertices and no neighbouring sector.
inline TRndPortal::TRndPortal() // FUNCTION: SHH 0x110fdf70
{
	m_pName = 0;
	m_pAdjacentSectorName[0] = 0;
	m_pAdjacentSector = 0;
	m_numVertices = 0;
	m_flags = 0;
	m_pAdjacentSector = 0;
	m_clipCoherency = 0xf;
	m_pVolumeHull = 0;
	m_bound.m_center = TVector(0.0f, 0.0f, 0.0f);
	m_bound.m_radius = 0.0f;
	for (int i = 0; i < 1; ++i)
		m_bIsEnabled[i] = true;
}
// Reads the portal from a level file and estimates its bounding sphere from the centre and lowest corner.
inline void TRndPortal::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110fd430
{
	if (archive.version > 0xb0001)
	{
		unsigned int nameLen;
		archive << nameLen;
		m_pName = array_pool_new<char>(nameLen);
		archive.Serialize(m_pName, nameLen);
	}
	if (archive.version > 0xb0001)
	{
		bool isAntiportal;
		archive << isAntiportal;
		if (isAntiportal)
			m_flags |= 1;
	}
	archive.Serialize(m_pAdjacentSectorName, 64);
	archive << m_plane;
	archive << m_numVertices;
	for (unsigned int i = 0; i < m_numVertices; ++i)
	{
		archive << m_pVertices[i].x;
		archive << m_pVertices[i].y;
		archive << m_pVertices[i].z;
	}
	TVector center = m_pVertices[0];
	TVector minCorner = m_pVertices[0];
	for (int i = 1; i < m_numVertices; ++i)
	{
		TVector vertex = m_pVertices[i];
		center += vertex;
		if (vertex.x < minCorner.x) minCorner.x = vertex.x;
		if (vertex.y < minCorner.y) minCorner.y = vertex.y;
		if (vertex.z < minCorner.z) minCorner.z = vertex.z;
	}
	center /= (float)m_numVertices;
	minCorner -= center;
	m_bound.m_center = center;
	m_bound.m_radius = minCorner.Length();
}

#endif
