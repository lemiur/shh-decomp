#include "RenderAPI.h"
#include "RndClothMesh.h"
#include "../../Geometry/RndVtxFormat.h"
#include <math.h>
#include "../../../../Standard/StdMem_Helper.h"
#include <exception>


















































































































































































































































































































































































































































































































































































































































































































































// Moves all cloth vertices one time step on, using their previous movement, damping, gravity and wind. Wind
// acts most on parts that face it or turn their back to it. Vertices with weight 0, which rest on a collision
// shape, get no gravity.
void TRndClothMesh::Integrate() // FUNCTION: SHH 0x11160ec0
{
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		TRndClothMeshVector vWind;
		if (m_bUseWind)
		{
			TRndClothMeshVector* pNormal = &m_pNormals[i];
			float fDot = (*pNormal) ^ m_vWindDirection;
			float fAbsDot = static_cast<float>(fabs(static_cast<double>(fDot)));
			vWind = TRndClothMeshVector(m_vWindFactor * fAbsDot);
		}
		else
		{
			vWind = TRndClothMeshVector(0.0f, 0.0f, 0.0f, 0.0f);
		}
		float fGravity = m_vConstants.x;
		float fDamping = m_vConstants.y;
		TRndClothMeshVector* pOldPos = &m_pOldPositions[i];
		TRndClothMeshVector* pNewPos = &m_pNewPositions[i];
		float fWeight = pNewPos->GetW();
		TRndClothMeshVector vGrav(0.0f, fGravity, 0.0f, 0.0f);
		TRndClothMeshVector vForce = vGrav * fWeight;
		TRndClothMeshVector vNext = *pNewPos + ((*pNewPos - *pOldPos - vWind) * fDamping + vWind + vForce);
		*pOldPos = vNext;
	}
	TRndClothMeshVector* pTemp = m_pOldPositions;
	m_pOldPositions = m_pNewPositions;
	m_pNewPositions = pTemp;






































































































































































































































}

static void PushPointOutOfSphere(TRndClothMeshVector* pPos, const TRndClothMeshVector& normal, const TVector& center, float radius, const TVector& gravity, bool bCapsuleExitingCorrection);


























// Moves a cloth vertex that is inside a sphere towards the surface. With the exit correction, a vertex whose
// normal points to the centre is put on the surface of the other side, where its normal points. If gravity
// would pull a vertex back into the sphere, its weight is set to 0 so that the next step skips gravity.
static void PushPointOutOfSphere(TRndClothMeshVector* pPos, const TRndClothMeshVector& normal, const TVector& center, float radius, const TVector& gravity, bool bCapsuleExitingCorrection) // FUNCTION: SHH 0x11161890 static PushPointOutOfSphere
{
	TRndClothMeshVector delta = *pPos - center;
	float dist = delta.Length();
	dist = MClamp(dist, 0.0f, 1e38f);
	float dot = delta ^ normal;
	float scale = radius / dist;
	if (bCapsuleExitingCorrection && dot < 0.0)
	{
		delta = normal;
		scale = radius;
	}
	scale = MClamp(scale, 0.0f, radius);
	if (dist < radius)
	{
		float w = pPos->GetW();
		*pPos = center + delta * scale;
		pPos->SetW(w);
	}
	TRndClothMeshVector vNext = *pPos + gravity;
	delta = vNext - center;
	float newDist = delta.Length();
	if (newDist < radius)
		pPos->SetW(0.0f);
}




































































































































































































































































static inline void PushTriangleOutOfSphere(TRndClothMeshVector* pPos0, TRndClothMeshVector* pPos1, TRndClothMeshVector* pPos2, const TVector& center, float radius);
static void PushPointOutOfPlane(TRndClothMeshVector* pPos, const TVector& normal, float planeDist);




























// Moves the second and third vertex of a triangle out from behind a plane. The plane touches the sphere at the
// point nearest to the first vertex, which is not moved itself.
static inline void PushTriangleOutOfSphere(TRndClothMeshVector* pPos0, TRndClothMeshVector* pPos1, TRndClothMeshVector* pPos2, const TVector& center, float radius) // FUNCTION: SHH 0x111621d0 static PushTriangleOutOfSphere
{
	TRndClothMeshVector normal = *pPos0 - center;
	float planeDist = normal ^ normal;
	if (planeDist > 0.0)
	{
		float dist = sqrt(planeDist);
		normal *= 1.0 / dist;
		planeDist = normal ^ (normal * radius + center);
		PushPointOutOfPlane(pPos1, normal, planeDist);
		PushPointOutOfPlane(pPos2, normal, planeDist);
	}
}
// Moves a point that is behind a plane onto the plane.
static void PushPointOutOfPlane(TRndClothMeshVector* pPos, const TVector& normal, float planeDist) // FUNCTION: SHH 0x111622f0 static PushPointOutOfPlane
{
	float dist = (*pPos ^ normal) - planeDist;
	if (dist < 0.0)
		*pPos -= normal * dist;
}










// Does nothing; the cloth does not collide with its sphere constraints.
void TRndClothMesh::ApplySphereConstraints() // FUNCTION: SHH 0x11161360
{

















}
// Does nothing; collision with a plain capsule is not implemented.
void TRndClothMesh::ApplyCapsuleConstraintPrivate(const TRndClothMeshCapsule* pConstraint) // FUNCTION: SHH 0x11161370
{













































































































































































































































































}
// Does nothing, so the cloth ignores its plain capsules. Tapered capsules do work.
void TRndClothMesh::ApplyCapsuleConstraints() // FUNCTION: SHH 0x11161380
{

















}
// Pushes each cloth vertex out of a capsule whose radius changes evenly from one end to the other.
void TRndClothMesh::ApplyTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint, bool bCapsuleExitingCorrection) // FUNCTION: SHH 0x11161390
{
	float radius0 = pConstraint->m_radius0;
	float radius1 = pConstraint->m_radius1;
	TRndClothMeshVector vCenter0(pConstraint->m_center0X, pConstraint->m_center0Y, pConstraint->m_center0Z, 1.0f);
	TRndClothMeshVector vCenter1(pConstraint->m_center1X, pConstraint->m_center1Y, pConstraint->m_center1Z, 1.0f);
	TRndClothMeshVector vCapLength(vCenter1 - vCenter0);
	float length = vCapLength.Length();
	TVector vAxis = vCapLength;
	vAxis.Normalize();
	TRndClothMeshVector vStart(pConstraint->m_center0X, pConstraint->m_center0Y, pConstraint->m_center0Z, 1.0f);
	TRndClothMeshVector vGravity(0.0f, m_vConstants.x, 0.0f, 0.0f);

	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		TRndClothMeshVector* pPos = &m_pNewPositions[i];
		TRndClothMeshVector* pOldPos = &m_pOldPositions[i]; // R36: the original computes it and never reads it
		TRndClothMeshVector vDelta(*pPos - vStart);
		TRndClothMeshVector vNormal(m_pNormals[i]);
		float t = vDelta ^ vAxis;
		t = MClamp(t, 0.0f, length);
		TRndClothMeshVector vClosest = vStart + vAxis * t;
		float ratio = t / length;
		float radius = LerpFloat(radius0, radius1, ratio);
		PushPointOutOfSphere(pPos, vNormal, vClosest, radius, vGravity, bCapsuleExitingCorrection);
	}
}
// Pushes the cloth vertices out of the cloth's own tapered capsules, with the exit correction on.
void TRndClothMesh::ApplyTaperedCapsuleConstraints() // FUNCTION: SHH 0x11161c90
{
	for (unsigned int i = 0; i < m_numOfTaperedCapsuleConstraints; ++i)
		ApplyTaperedCapsuleConstraintPrivate(&m_pTaperedCapsuleConstraints[i], true);













}
// Pushes collision triangles out of a tapered capsule by moving their second and third vertices.
void TRndClothMesh::ApplyTriangleTaperedCapsuleConstraintPrivate(const TRndClothMeshTaperedCapsule* pConstraint) // FUNCTION: SHH 0x11161ce0 // MATCH-PENDING: R17, inline on the PC-only PushTriangleOutOfSphere restores the Set call but lacks independent declaration evidence.
{
	float radius0 = pConstraint->m_radius0;
	float radius1 = pConstraint->m_radius1;
	TRndClothMeshVector vCenter0(pConstraint->m_center0X, pConstraint->m_center0Y, pConstraint->m_center0Z, 1.0f);
	TRndClothMeshVector vCenter1(pConstraint->m_center1X, pConstraint->m_center1Y, pConstraint->m_center1Z, 1.0f);
	TRndClothMeshVector vCapLength(vCenter1 - vCenter0);
	float length = vCapLength.Length();
	TVector vAxis = vCapLength;
	vAxis.Normalize();
	TRndClothMeshVector vStart(pConstraint->m_center0X, pConstraint->m_center0Y, pConstraint->m_center0Z, 1.0f);
	TRndClothMeshVector vGravity(0.0f, m_vConstants.x, 0.0f, 0.0f);

	for (unsigned int i = 0; i < m_numOfCollisionTriangles; ++i)
	{
		TRndClothMeshCollisionTriangle* pTriangle = &m_pCollisionTriangles[i];
		TRndClothMeshVector* pPos0 = &m_pNewPositions[pTriangle->m_indices[0]];
		TRndClothMeshVector* pPos1 = &m_pNewPositions[pTriangle->m_indices[1]];
		TRndClothMeshVector* pPos2 = &m_pNewPositions[pTriangle->m_indices[2]];
		TRndClothMeshVector vDelta(*pPos0 - vStart);
		float t = vDelta ^ vAxis;
		t = MClamp(t, 0.0f, length);
		TRndClothMeshVector vClosest = vStart + vAxis * t;
		float ratio = t / length;
		float radius = LerpFloat(radius0, radius1, ratio);
		PushTriangleOutOfSphere(pPos0, pPos1, pPos2, vClosest, radius);
	}
}
// Pushes the collision triangles out of the cloth's own capsules that are meant for triangle tests.
void TRndClothMesh::ApplyTriangleTaperedCapsuleConstraints() // FUNCTION: SHH 0x11162350
{
	for (unsigned int i = 0; i < m_numOfTriangleTaperedCapsuleConstraints; ++i)
		ApplyTriangleTaperedCapsuleConstraintPrivate(&m_pTriangleTaperedCapsuleConstraints[i]);













}
// Pushes the collision triangles out of capsules that were added from outside, at their current positions.
void TRndClothMesh::ApplyExternalTaperedCapsuleConstraints() // FUNCTION: SHH 0x111623a0
{
	for (unsigned int i = 0; i < m_numOfExternalTaperedCapsules; ++i)
	{
		TRndClothMeshExternalTaperedCapsule* pExt = &m_externalTaperedCapsules[i];
		__declspec(align(16)) TRndClothMeshTaperedCapsule capsule;
		capsule.m_center0X = pExt->m_currentPosition0.x;
		capsule.m_center0Y = pExt->m_currentPosition0.y;
		capsule.m_center0Z = pExt->m_currentPosition0.z;
		capsule.m_center1X = pExt->m_currentPosition1.x;
		capsule.m_center1Y = pExt->m_currentPosition1.y;
		capsule.m_center1Z = pExt->m_currentPosition1.z;
		capsule.m_radius0 = pExt->m_radius0;
		capsule.m_radius1 = pExt->m_radius1;
		ApplyTriangleTaperedCapsuleConstraintPrivate(&capsule);
	}





















}
// Moves each linked pair of vertices closer together or further apart, towards their rest distance.
void TRndClothMesh::ApplyEdgeConstraints() // FUNCTION: SHH 0x11162480
{
	for (unsigned int i = 0; i < m_numOfEdgeConstraints; ++i)
	{
		TRndClothMeshConstraint* pConstraint = &m_pEdgeConstraints[i];
		TRndClothMeshVector* pV0 = &m_pNewPositions[pConstraint->m_index0];
		TRndClothMeshVector* pV1 = &m_pNewPositions[pConstraint->m_index1];
		TRndClothMeshVector delta = *pV1 - *pV0;
		float deltaLen = delta.Length();
		float restLen = pConstraint->m_distance;
		if (deltaLen > 0.0)
		{
			float diff = static_cast<float>((static_cast<double>(deltaLen) - static_cast<double>(restLen)) / static_cast<double>(deltaLen));
			*pV0 += (delta * static_cast<float>(diff * 0.5)) * pConstraint->m_bias0;
			*pV1 -= (delta * static_cast<float>(diff * 0.5)) * pConstraint->m_bias1;
		}
	}






























































































































}
// Pushes linked vertices apart when they are closer than their rest distance; never pulls them together.
void TRndClothMesh::ApplyStiffConstraints() // FUNCTION: SHH 0x11162680
{
	for (unsigned int i = 0; i < m_numOfStiffConstraints; ++i)
	{
		TRndClothMeshConstraint* pConstraint = &m_pStiffConstraints[i];
		TRndClothMeshVector* pV0 = &m_pNewPositions[pConstraint->m_index0];
		TRndClothMeshVector* pV1 = &m_pNewPositions[pConstraint->m_index1];
		TRndClothMeshVector delta = *pV1 - *pV0;
		float deltaLen = delta.Length();
		float restLen = pConstraint->m_distance;
		if (deltaLen > 0.0 && deltaLen < restLen)
		{
			float diff = static_cast<float>((static_cast<double>(deltaLen) - static_cast<double>(restLen)) / static_cast<double>(deltaLen));
			*pV0 += (delta * static_cast<float>(diff * 0.5)) * pConstraint->m_bias0;
			*pV1 -= (delta * static_cast<float>(diff * 0.5)) * pConstraint->m_bias1;
		}
	}






























































































































}

static unsigned int PackNormal(const TRndClothMeshVector* pVec);











































































// Joins pairs of vertices by giving both the average of their positions, normals, tangents and bitangents. The
// averaged tangents and bitangents are stored the wrong way round.
void TRndClothMesh::ApplyBoundConstraints() // FUNCTION: SHH 0x111628a0
{
	for (unsigned int i = 0; i < m_numOfBoundConstraints; ++i)
	{
		TRndClothMeshConstraint* pConstraint = &m_pBoundConstraints[i];
		TRndClothMeshVector* pPos0 = &m_pNewPositions[pConstraint->m_index0];
		TRndClothMeshVector* pPos1 = &m_pNewPositions[pConstraint->m_index1];
		TRndClothMeshVector* pNorm0 = &m_pNormals[pConstraint->m_index0];
		TRndClothMeshVector* pNorm1 = &m_pNormals[pConstraint->m_index1];
		TRndClothMeshVector* pTang0 = &m_pTangents[pConstraint->m_index0];
		TRndClothMeshVector* pTang1 = &m_pTangents[pConstraint->m_index1];
		TRndClothMeshVector* pBita0 = &m_pBitangents[pConstraint->m_index0];
		TRndClothMeshVector* pBita1 = &m_pBitangents[pConstraint->m_index1];

		TRndClothMeshVector vPos;
		MVectorLerp(vPos, *pPos0, *pPos1, 0.5f);
		*pPos0 = vPos;
		*pPos1 = vPos;

		TRndClothMeshVector vNorm;
		TRndClothMeshVector vTang;
		TRndClothMeshVector vBita;
		MVectorLerp(vNorm, *pNorm0, *pNorm1, 0.5f);
		MVectorLerp(vTang, *pTang0, *pTang1, 0.5f);
		MVectorLerp(vBita, *pBita0, *pBita1, 0.5f);

		*pNorm0 = vNorm;
		*pNorm1 = vNorm;
		// Original bug: writes bitangent lerp to tangents and tangent lerp to bitangents.
		*pTang0 = vBita;
		*pTang1 = vBita;
		*pBita0 = vTang;
		*pBita1 = vTang;
	}



























}
// Rebuilds normals, tangents and bitangents from the simulated positions. bNormalizeNormals is ignored.
void TRndClothMesh::UpdateRenderData(bool bNormalizeNormals) // FUNCTION: SHH 0x11162c20
{
	MemSet(m_pNormals, 0, m_numOfVertices * sizeof(TRndClothMeshVector));
	MemSet(m_pTangents, 0, m_numOfVertices * sizeof(TRndClothMeshVector));
	MemSet(m_pBitangents, 0, m_numOfVertices * sizeof(TRndClothMeshVector));

	for (unsigned int i = 0; i < m_numOfRenderTriangles; ++i)
	{
		const TRndClothMeshRenderTriangle* pTriangle = &m_pRenderTriangles[i];
		TRndClothMeshVector vNormal;
		TRndClothMeshVector vTangent;
		TRndClothMeshVector vBitangent;
		unsigned int i0 = pTriangle->m_indices[0];
		unsigned int i1 = pTriangle->m_indices[1];
		unsigned int i2 = pTriangle->m_indices[2];

		const TRndClothMeshVector* pSimVert0 = &m_pNewPositions[i0];
		const TRndClothMeshVector* pSimVert1 = &m_pNewPositions[i1];
		const TRndClothMeshVector* pSimVert2 = &m_pNewPositions[i2];
		const TRndClothMeshRenderVertexUV* pUV0 = &m_pRenderVertexUVs[i0];
		const TRndClothMeshRenderVertexUV* pUV1 = &m_pRenderVertexUVs[i1];
		const TRndClothMeshRenderVertexUV* pUV2 = &m_pRenderVertexUVs[i2];

		TRndClothMeshVector vDelta1 = *pSimVert1 - *pSimVert0;
		TRndClothMeshVector vDelta2 = *pSimVert2 - *pSimVert0;
		vNormal = TRndClothMeshVector(vDelta2 % vDelta1);

		float s1 = double(pUV0->m_s) - pUV1->m_s;
		float t1 = double(pUV0->m_t) - pUV1->m_t;
		float s2 = double(pUV0->m_s) - pUV2->m_s;
		float t2 = double(pUV0->m_t) - pUV2->m_t;
		float scale = 1.0 / (double(s1) * t2 - double(s2) * t1);

		vTangent.x = (double(t2) * vDelta1.x + double(-t1) * vDelta2.x) * scale;
		vTangent.y = (double(t2) * vDelta1.y + double(-t1) * vDelta2.y) * scale;
		vTangent.z = -(double(t2) * vDelta1.z + double(-t1) * vDelta2.z) * scale;
		vBitangent.x = (double(-s2) * vDelta1.x + double(s1) * vDelta2.x) * scale;
		vBitangent.y = (double(-s2) * vDelta1.y + double(s1) * vDelta2.y) * scale;
		vBitangent.z = -(double(-s2) * vDelta1.z + double(s1) * vDelta2.z) * scale;

		m_pNormals[i0] += vNormal;
		m_pNormals[i1] += vNormal;
		m_pNormals[i2] += vNormal;
		m_pTangents[i0] += vTangent;
		m_pTangents[i1] += vTangent;
		m_pTangents[i2] += vTangent;
		m_pBitangents[i0] += vBitangent;
		m_pBitangents[i1] += vBitangent;
		m_pBitangents[i2] += vBitangent;
	}

	// The PC renderer always normalizes the tangent frame, irrespective of bNormalizeNormals.
	TRndClothMeshVector* pSimVertBuffer = m_pNewPositions;
	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		m_pNormals[i].Normalize();
		m_pTangents[i].Normalize();
		m_pBitangents[i].Normalize();
		pSimVertBuffer->pad = static_cast<float>(PackNormal(&m_pNormals[i]));
		++pSimVertBuffer;
	}
}
// Packs a unit vector into three bytes, with x in the lowest one; -1 to 1 becomes 0 to 255.
static unsigned int PackNormal(const TRndClothMeshVector* pVec) // FUNCTION: SHH 0x111634d0 static PackNormal
{
	unsigned char x = static_cast<unsigned char>((pVec->x + 1.0) * 127.5);
	unsigned char y = static_cast<unsigned char>((pVec->y + 1.0) * 127.5);
	unsigned char z = static_cast<unsigned char>((pVec->z + 1.0) * 127.5);
	return ((z & 0xFF) << 16) | ((y & 0xFF) << 8) | (x & 0xFF);
}

// Writes the simulated positions, normals, tangents and bitangents to a vertex buffer and updates the position
// bounds. The top byte of each packed normal is kept, but the normal itself can lose precision.
void TRndClothMesh::RenderToVertexBuffer(unsigned short streamIndex, const TRndVtxFormat* pVtxFormat, void* pVtxBuffer) // FUNCTION: SHH 0x11163560
{
	const unsigned int posOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_POSITION, 0, 0);
	const unsigned int normalOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, 0, 0);
	const unsigned int tangentOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_TANGENT, 0, 0);
	const unsigned int bitangentOffset = pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_BINORMAL, 0, 0);
	unsigned short stride = const_cast<TRndVtxFormat*>(pVtxFormat)->CalculateVtxSizeForStream(0);
	TRndClothMeshVector* pSrcPos = m_pNewPositions;
	unsigned char* pDst = static_cast<unsigned char*>(pVtxBuffer);
	m_vMinPosition = TRndClothMeshVector(5000000.0f, 5000000.0f, 5000000.0f, 5000000.0f);
	m_vMaxPosition = TRndClothMeshVector(-5000000.0f, -5000000.0f, -5000000.0f, -5000000.0f);

	for (unsigned int i = 0; i < m_numOfVertices; ++i)
	{
		float* pOutPos = reinterpret_cast<float*>(pDst + posOffset);
		TRndClothMeshVector* pPos = pSrcPos;
		pOutPos[0] = pPos->x;
		pOutPos[1] = pPos->y;
		pOutPos[2] = pPos->z;

		unsigned int* pOutNormal = reinterpret_cast<unsigned int*>(pDst + normalOffset);
		float aoFloat = ((*pOutNormal >> 24) & 0xFF) * (1.0f / 255.0f);
		unsigned char aoByte = static_cast<unsigned char>(aoFloat * 255.0);
		float packedNormal = static_cast<float>(((aoByte & 0xFF) << 24) | PackNormal(&m_pNormals[i]));
		*pOutNormal = static_cast<unsigned int>(packedNormal);

		unsigned int* pOutTangent = reinterpret_cast<unsigned int*>(pDst + tangentOffset);
		*pOutTangent = PackNormal(&m_pTangents[i]);

		unsigned int* pOutBitangent = reinterpret_cast<unsigned int*>(pDst + bitangentOffset);
		*pOutBitangent = PackNormal(&m_pBitangents[i]);

		m_vMinPosition = TRndClothMeshVector::Min(m_vMinPosition, *pPos);
		m_vMaxPosition = TRndClothMeshVector::Max(m_vMaxPosition, *pPos);

		pDst += stride;
		++pSrcPos;
	}




















































































































































































































































































































































































































































































































































































































































}