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
// Returns the plane's name as a hashed ID.
inline TIDString TRndReflectionPlane::Name() // FUNCTION: SHH 0x110fd950
{
	return TIDString(m_pName);
}
// Frees the plane's name.
inline TRndReflectionPlane::~TRndReflectionPlane() // FUNCTION: SHH 0x110fcd50
{
	if (m_pName)
	{
		char* pName = m_pName; // Name inferred from its role.
		Mem_Free(pName);
		m_pName = 0;
	}
}
// Places the reflecting rectangle in the world and works out its corners, plane and bounding sphere.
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
// Resets to an unnamed plane of zero size at the origin, without a texture.
inline void TRndReflectionPlane::CommonInitialize() // FUNCTION: SHH 0x110fce40
{
	m_pName = 0;
	m_pParentSector = 0;
	m_height = 0.0f;
	m_width = 0.0f;
	m_matrix.Identity();
	m_pTexture = 0;
	m_flags = 0;
	m_smFlags = 0;
	m_clipCoherency = 0xf;
	m_bound.m_center = TVector(0.0f, 0.0f, 0.0f);
	m_bound.m_radius = 0.0f;
}
// Starts as an unnamed plane of zero size at the origin.
inline TRndReflectionPlane::TRndReflectionPlane() // FUNCTION: SHH 0x110fcd90
{
	CommonInitialize();
}
// Reads the plane from a level file and computes its bounding sphere.
inline void TRndReflectionPlane::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110fcfc0
{
	unsigned int nameLen;
	archive << nameLen;
	m_pName = array_pool_new<char>(nameLen);
	archive.Serialize(m_pName, nameLen);
	archive << m_width;
	archive << m_height;
	m_matrix.Serialize(archive);
	archive << m_pVertices[0];
	archive << m_pVertices[1];
	archive << m_pVertices[2];
	archive << m_pVertices[3];
	archive << m_plane;
	RecalculateBounds();
}
// Recomputes the bounding sphere: the average of the corners, with the lowest x, y and z on its surface.
inline void TRndReflectionPlane::RecalculateBounds() // FUNCTION: SHH 0x110fd1f0
{
	TVector center = m_pVertices[0];
	TVector minimum = m_pVertices[0];
	for (int i = 1; i < 4; ++i)
	{
		TVector vertex = m_pVertices[i];
		center += vertex;
		if (vertex.x < minimum.x)
			minimum.x = vertex.x;
		if (vertex.y < minimum.y)
			minimum.y = vertex.y;
		if (vertex.z < minimum.z)
			minimum.z = vertex.z;
	}
	center /= 4.0f;
	minimum -= center;
	m_bound.m_center = center;
	m_bound.m_radius = minimum.Length();
}

#endif
