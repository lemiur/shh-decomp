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

inline void TRndReflectionPlane::Setup(const TMatrix4& matrix, float width, float height) // FUNCTION: SHH 0x111020f0
{
	m_matrix = matrix;
	m_width = width;
	m_height = height;

	m_pVertices[0].x = (float)(-m_width * 0.5);
	m_pVertices[0].y = 0.0f;
	m_pVertices[0].z = (float)(m_height * 0.5);

	m_pVertices[1].x = (float)(m_width * 0.5);
	m_pVertices[1].y = 0.0f;
	m_pVertices[1].z = (float)(m_height * 0.5);

	m_pVertices[2].x = (float)(m_width * 0.5);
	m_pVertices[2].y = 0.0f;
	m_pVertices[2].z = (float)(-m_height * 0.5);

	m_pVertices[3].x = (float)(-m_width * 0.5);
	m_pVertices[3].y = 0.0f;
	m_pVertices[3].z = (float)(-m_height * 0.5);

	m_pVertices[0] = m_matrix * m_pVertices[0];
	m_pVertices[1] = m_matrix * m_pVertices[1];
	m_pVertices[2] = m_matrix * m_pVertices[2];
	m_pVertices[3] = m_matrix * m_pVertices[3];

	m_plane.Compute(m_pVertices[0], m_pVertices[1], m_pVertices[2], 0.0f);
	RecalculateBounds();
}

#endif
