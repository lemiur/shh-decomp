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
// Remembers for each of 128 cameras which hull plane last rejected an object, in 4 bits per camera.
struct TRndPlaneCache
{
	unsigned int m_visibilityCache[RND_PLANECACHE_NUMLONGS];
	TRndPlaneCache() { for (unsigned int i = 0; i < RND_PLANECACHE_NUMLONGS; i++) m_visibilityCache[i] = 0xffffffff; }
	unsigned char GetPlane(unsigned int camID);
	void SetPlane(unsigned int camID, unsigned char plane);
};





































// Returns the plane that last rejected the object for this camera, or 15 if none is known. Trying that plane
// first makes repeated culling cheaper.
inline unsigned char TRndPlaneCache::GetPlane(unsigned int camID) // FUNCTION: SHH 0x1110d890
{
	unsigned int index = camID / RND_PLANECACHE_PLANES_PER_WORD;
	unsigned int shift = (camID - index * RND_PLANECACHE_PLANES_PER_WORD) * RND_PLANECACHE_BITS_PER_PLANE;

	ASSERT(index < RND_PLANECACHE_NUMLONGS);
	return static_cast<unsigned char>((m_visibilityCache[index] >> shift) & RND_PLANECACHE_UNKNOWN_PLANE);
}
// Stores the plane that rejected the object for this camera; 15 means that none did.
inline void TRndPlaneCache::SetPlane(unsigned int camID, unsigned char plane) // FUNCTION: SHH 0x1110d910
{
	unsigned int index = camID / RND_PLANECACHE_PLANES_PER_WORD;
	unsigned int shift = (camID - index * RND_PLANECACHE_PLANES_PER_WORD) * RND_PLANECACHE_BITS_PER_PLANE;
	unsigned int planeMask = m_visibilityCache[index];

	ASSERT(index < RND_PLANECACHE_NUMLONGS);
	m_visibilityCache[index] = (planeMask & ~(RND_PLANECACHE_UNKNOWN_PLANE << shift)) | (plane << shift);
}

// The result of a visibility test. The values are bits, so that they can be combined.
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
// Returns the name that was stored with the hull; it is empty for hulls from older files.
inline TIDString TRndConvexHull::Name() // FUNCTION: SHH 0x110fd900
{
	return m_name;
}

#include "../../../Standard/StdMathPlane.h"
#include "../../../Standard/StdMem_Track.h"
enum { RND_CONVEXHULLMEMORY_USER = 0, RND_CONVEXHULLMEMORY_PLANES = 0x1, RND_CONVEXHULLMEMORY_VERTICES = 0x2 };
inline void TRndConvexHull::InitPlanesAndVertices(const unsigned int numPlanes, TPlane* pPlaneMemory, unsigned int numVertices, TVector* pVertices) // FUNCTION: SHH 0x110e2890
{
	ASSERT(m_memoryOwned == RND_CONVEXHULLMEMORY_USER);


	m_numPlanes = static_cast<unsigned short>(numPlanes);
	m_numVertices = static_cast<unsigned short>(numVertices);

	if (!pPlaneMemory && numPlanes)
	{
		m_pPlanes = new TPlane[numPlanes];
		m_memoryOwned |= RND_CONVEXHULLMEMORY_PLANES;
	}
	else
		m_pPlanes = pPlaneMemory;

	if (!pVertices && numVertices)
	{
		m_pVertices = new TVector[numVertices];
		m_memoryOwned |= RND_CONVEXHULLMEMORY_VERTICES;
	}
	else
		m_pVertices = pVertices;
}
// Returns a plane of the hull for editing. The index is not checked.
inline TPlane& TRndConvexHull::Plane(const int index)
{
	return m_pPlanes[index];
}
// Returns a plane of the hull. The index is not checked.
inline const TPlane& TRndConvexHull::GetPlane(const int index) const
{
	return m_pPlanes[index];
}
// Returns the number of planes that bound the hull.
inline unsigned int TRndConvexHull::NumPlanes() const
{
	return m_numPlanes;
}
// Starts with no planes and no vertices, and owns no memory.
inline TRndConvexHull::TRndConvexHull() // FUNCTION: SHH 0x1104f4f0
{
	m_numPlanes = 0;
	m_numVertices = 0;
	m_memoryOwned = RND_CONVEXHULLMEMORY_USER;
	m_pPlanes = 0;
	m_pVertices = 0;
	m_planeFlags = 1;
}
// Frees the planes and vertices only if the hull allocated them itself.
inline TRndConvexHull::~TRndConvexHull()
{
	if (m_pPlanes && (m_memoryOwned & RND_CONVEXHULLMEMORY_PLANES))
	{
		delete[] m_pPlanes;
		m_pPlanes = 0;
		m_numPlanes = 0;
	}
	if (m_pVertices && (m_memoryOwned & RND_CONVEXHULLMEMORY_VERTICES))
	{
		delete[] m_pVertices;
		m_pVertices = 0;
		m_numVertices = 0;
	}
}

#include "../../../Standard/StdTrivialMemoryPool.h"
inline void TRndConvexHull::InitPlanes(const unsigned int numPlanes, TPlane* pPlaneMemory)
{
	m_numPlanes = static_cast<unsigned short>(numPlanes);
	if (!pPlaneMemory && numPlanes)
	{
		m_pPlanes = array_pool_new<TPlane>(numPlanes);
		m_memoryOwned |= RND_CONVEXHULLMEMORY_PLANES;
	}
	else
		m_pPlanes = pPlaneMemory;
}
// Sets the number of vertices and uses the memory passed in, or allocates its own if that is null.
inline void TRndConvexHull::InitVertices(unsigned int numVertices, TVector* pVertices)
{
	m_numVertices = static_cast<unsigned short>(numVertices);
	if (!pVertices && numVertices)
	{
		m_pVertices = array_pool_new<TVector>(numVertices);
		m_memoryOwned |= RND_CONVEXHULLMEMORY_VERTICES;
	}
	else
		m_pVertices = pVertices;
}

#endif
