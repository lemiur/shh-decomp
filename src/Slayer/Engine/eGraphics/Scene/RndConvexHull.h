#ifndef RNDCONVEXHULL_H
#define RNDCONVEXHULL_H

#include "../../../Standard/StdMathBound.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdIDString.hpp"

enum
{
	RND_PLANECACHE_NUMLONGS = 16,
	RND_PLANECACHE_PLANES_PER_WORD = 8,
	RND_PLANECACHE_BITS_PER_PLANE = 4,
	RND_PLANECACHE_UNKNOWN_PLANE = 15,
};

struct TRndPlaneCache
{
	unsigned int m_visibilityCache[RND_PLANECACHE_NUMLONGS];
	TRndPlaneCache();
	unsigned char GetPlane(unsigned int camID);
	void SetPlane(unsigned int camID, unsigned char plane);
};







































inline unsigned char TRndPlaneCache::GetPlane(unsigned int camID) // STUB: SHH 0x1110d890 // The KD-tree traversal must emit the plane-cache read.
{
	unsigned int index = camID / RND_PLANECACHE_PLANES_PER_WORD;
	unsigned int shift = (camID - index * RND_PLANECACHE_PLANES_PER_WORD) * RND_PLANECACHE_BITS_PER_PLANE;

	ASSERT(index < RND_PLANECACHE_NUMLONGS);
	return static_cast<unsigned char>((m_visibilityCache[index] >> shift) & RND_PLANECACHE_UNKNOWN_PLANE);
}

inline void TRndPlaneCache::SetPlane(unsigned int camID, unsigned char plane) // STUB: SHH 0x1110d910 // The KD-tree traversal must emit the plane-cache write.
{
	unsigned int index = camID / RND_PLANECACHE_PLANES_PER_WORD;
	unsigned int shift = (camID - index * RND_PLANECACHE_PLANES_PER_WORD) * RND_PLANECACHE_BITS_PER_PLANE;
	unsigned int mask = m_visibilityCache[index];


	ASSERT(index < RND_PLANECACHE_NUMLONGS);
	m_visibilityCache[index] = (mask & ~(RND_PLANECACHE_UNKNOWN_PLANE << shift)) | (plane << shift);
}

enum ePlaneClipTest
{
	VISIBILITY_UNKNOWN = 0,
	VISIBILITY_FULL = 1,
	VISIBILITY_PARTIAL = 2,
	VISIBILITY_INVISIBLE = 4,
	VISIBILITY_NOT_INVISIBLE = 3,
};

struct TPlane;
struct TVector;
struct TArchive;
struct TBoundBox;
struct TMatrix4;
struct TRndPortal;
struct TRndConvexHull
{
protected:
	unsigned short m_memoryOwned;
private:
	unsigned short m_numPlanes;
	TPlane* m_pPlanes;
	ePlaneClipTest TestPointsWithPlane(const TVector* pCorner, const int numPoints, TPlane& plane) const;
	ePlaneClipTest TestSphere(const TVector& centre, const float radius, unsigned char& coherencyTest) const;
public:
	ePlaneClipTest TestSphere(const TBoundSphere& sphere, unsigned char& coherencyTest) const;
	TIDString m_name;
	unsigned short m_numVertices;
	unsigned short m_planeFlags;
	TVector* m_pVertices;
	TBoundSphere m_bound;
	TRndConvexHull& operator=(const TRndConvexHull&);
	void InitPlanesAndVertices(const unsigned int numPlanes, TPlane* pPlaneMemory, unsigned int numVertices, TVector* pVertices);
	void InitPlanes(const unsigned int numPlanes, TPlane* pPlaneMemory);
	void InitVertices(unsigned int numVertices, TVector* pVertices);
	bool ComputePlane(const int index, const TVector& v1, const TVector& v2, const TVector& v3);
	TPlane& Plane(const int index);
	const TPlane& GetPlane(const int index) const;
	unsigned int NumPlanes() const;
	void LoadFromArchive(TArchive& archive);
	TRndConvexHull();
	~TRndConvexHull();
	ePlaneClipTest TestPoint(const TVector& worldPoint) const;
	ePlaneClipTest TestPoints(const TVector* pPoints, const int numPoints, unsigned char& coherencyTest) const;
	ePlaneClipTest TestBox(TVector* pTestBox, unsigned char& coherencyTest) const;
	ePlaneClipTest TestBox(const TBoundBox& box, unsigned char& coherencyTest) const;
	ePlaneClipTest TestLocalBox(const TMatrix4& worldMatrix, const TBoundBox& box, unsigned char& coherencyTest) const;
	ePlaneClipTest TestLocalSphere(const TMatrix4& worldMatrix, const TBoundSphere& sphere, unsigned char& coherencyTest) const;
	int TestCoplanarPolygonAndClip(TVector* pInPoints, const int numInPoints, TVector* pOutPoints, TRndPortal* pPortal, int numTestPlanes) const;
	bool TestCoplanarPolygonWithPlaneAndClip(const int planeNum, TVector* pInPoints, const int numInPoints, TVector* pOutPoints, int& numOutPoints) const;
	TIDString Name();
	const TBoundSphere& Bound() const;
};

inline TIDString TRndConvexHull::Name() // FUNCTION: SHH 0x110fd900
{
	return m_name;
}

#endif
