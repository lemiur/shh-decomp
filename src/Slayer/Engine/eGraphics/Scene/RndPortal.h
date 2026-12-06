#ifndef RNDPORTAL_H
#define RNDPORTAL_H

#include "../../../Standard/StdMathBound.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/StdMathPlane.h"
#include "../../../StdGlobal/StdGlobalResource.h"
#include "RndConvexHull.h"

struct TRndSector;
struct TRndConvexHull;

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

inline TIDString TRndPortal::Name() // FUNCTION: SHH 0x110fd990
{
	return TIDString(m_pName);
}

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

#endif
