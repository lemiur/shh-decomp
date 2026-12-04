#ifndef RNDREFLECTIONPLANE_H
#define RNDREFLECTIONPLANE_H

#include "RndCamera.h"
#include "../../../Standard/StdIDString.hpp"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMathPlane.h"
#include "../../../Standard/StdMathBound.h"
#include "../../../Standard/StdMem_Track.h"
struct TRndSector;
struct TRndTexture;
struct TArchive;
struct TIDString;
struct TRndReflectionPlane
{
	char* m_pName;
	TRndSector* m_pParentSector;
	float m_width;
	float m_height;
	TMatrix4 m_matrix; // check alignment
	TVector m_pVertices[4]; // check alignment
	TPlane m_plane; // check alignment
	TRndTexture* m_pTexture;
	unsigned short m_flags;
	TRndSMData m_smFlags;
	unsigned char m_clipCoherency;
	TBoundSphere m_bound;
	void CommonInitialize();
	TRndReflectionPlane(const TMatrix4&, float, float);
	TRndReflectionPlane();
	~TRndReflectionPlane();
	void LoadFromArchive(TArchive& archive);
	void RecalculateBounds();
	void Setup(const TMatrix4& matrix, float width, float height);
	void Setup(const TMatrix4& matrix);
	TIDString Name();
	void SetActive(const bool);
	const TMatrix4& GetMatrix();
};

inline TIDString TRndReflectionPlane::Name() // FUNCTION: SHH 0x110fd950
{
	return TIDString(m_pName);
}

inline TRndReflectionPlane::~TRndReflectionPlane() // FUNCTION: SHH 0x110fcd50
{
	if (m_pName)
	{
		char* pName = m_pName; // Name inferred from its role.
		Mem_Free(pName);
		m_pName = 0;
	}
}

#endif
