#ifndef STDGLOBALWEATHERGRID_H
#define STDGLOBALWEATHERGRID_H

#include "../Standard/StdMathVector.h"
#include "../Standard/StdMem_Track.h"

struct TWeatherGridSplashPoint
{
	signed char x;
	signed char y;
	short height;
};

struct TWeatherGridCeilingTri
{
	short m_verts[6];
	bool Inside(short x, short y);
};

struct TVectorP;
struct TWeatherGridArea {
	TVector2 m_center;
	float m_radiusw;
	float m_radiush;
	TWeatherGridArea() { m_radiush = 0.0f; m_radiusw = 0.0f; } // stdglobalweathergrid.h:55
	void Construct(const TVector2& min, const TVector2& max); // stdglobalweathergrid.h:61
	bool IsInArea(const float x, const float y, float radius); // stdglobalweathergrid.h:70
	bool SimpleCollide(const TWeatherGridArea& a); // stdglobalweathergrid.h:83
	unsigned int Collide(const TWeatherGridArea& a); // stdglobalweathergrid.h:99
	float Left() const { return m_center.x - m_radiusw; }
	float Right() const { return m_center.x + m_radiusw; }
	float Bottom() const { return m_center.y - m_radiush; }
	float Top() const { return m_center.y + m_radiush; }
	enum
	{
		CrossesLeft = 1,
		CrossesRight = 2,
		CrossesTop = 4,
		CrossesBottom = 8,
		Contained = 16
	};
	void FromSphere(TVectorP&, float);
	void Split4(TWeatherGridArea*);
}; // sizeof 0x10
struct TWeatherGridCeilingTri;
struct TVector;
struct TWeatherGridCeilingSurface {
	TWeatherGridArea m_bounds;
	float m_height;
	unsigned short m_nPolys;
	TWeatherGridCeilingTri* m_polys;
	bool Under(const float, const float, const float, float);
	bool Construct(TVector* pList, unsigned int nPoints); // stdglobalweathergrid.h:239
}; // sizeof 0x1C
struct TVector;
struct TWeatherGridExclusionSurface {
	TWeatherGridArea m_bounds;
	TVectorP m_center;
	float m_radius;
	unsigned short m_nPoints;
	TVectorP* m_points;
	void* m_renderData;
	TWeatherGridExclusionSurface()
	{
		m_nPoints = 0;
		m_renderData = 0;
		m_points = 0;
	} // stdglobalweathergrid.h:318
	bool Construct(TVector* pList, unsigned int nPoints); // stdglobalweathergrid.cpp:191
}; // sizeof 0x2C
struct TWeatherGridSplashPoint;
struct TWeatherGridCeilingSurface;
struct TWeatherGridExclusionSurface;
struct TVector2;
struct TVector;
struct TWeatherGridTreeNodes {
	TWeatherGridArea m_bounds;
	float m_height;
	unsigned short m_nCeilingSurface;
	unsigned short m_nExclusionSurface;
	unsigned short m_nPoints;
	unsigned short m_nNodesCeilings;
	unsigned short m_nNodesExclusions;
	unsigned short m_nNodePoints;
	TWeatherGridSplashPoint* m_points;
	TWeatherGridCeilingSurface* m_Ceilings;
	TWeatherGridExclusionSurface* m_Exclusions;
	TWeatherGridTreeNodes* m_Nodes[4];
	TWeatherGridTreeNodes(); // stdglobalweathergrid.h:377
	bool IsEmpty(); // stdglobalweathergrid.h:400
	void Destroy(); // stdglobalweathergrid.h:408
	void Construct(TVector2& min, TVector2& max); // stdglobalweathergrid.h:530
	void RemoveEmptyNode(); // stdglobalweathergrid.h:570
	void ProcessFromRawList(); // stdglobalweathergrid.cpp:238
	bool GetFitNode(TVector& p, TWeatherGridTreeNodes** node); // stdglobalweathergrid.h:590
	bool GetFitNode(TWeatherGridArea& p, TWeatherGridTreeNodes** node); // stdglobalweathergrid.h:615
	bool Under(const TVector&, float);
	void RetriveNodeCounts(); // stdglobalweathergrid.h:668
}; // sizeof 0x3C
struct TWeatherGridTreeNodes;
struct TArchive;
struct TVector2;
struct TVector;
struct TWeatherGrid {
	TWeatherGridTreeNodes* m_grid;
	unsigned short m_totalCeilingSurface;
	unsigned short m_totalExclusionSurface;
	unsigned short m_totalPoints;
	TWeatherGrid();
	~TWeatherGrid();
	void Serialize(TArchive&);
	void ConstructQuadTrees(TVector2& min, TVector2& max); // stdglobalweathergrid.h:757
	static void* TessilateTri(void* vList, unsigned int* nVectors); // stdglobalweathergrid.cpp:636
	static void AddSurface(TVector* vertexList, unsigned int numVerts, unsigned int surfaceType); // stdglobalweathergrid.cpp:531
	bool ProcessAll(); // stdglobalweathergrid.cpp:365
}; // sizeof 0xC
struct WVectorList {
	TVector m_p;
	WVectorList* m_next;
	WVectorList* m_end;
	WVectorList(TVector& p); // stdglobalweathergrid.cpp:27
	static bool Equal(TVector& p1, TVector& p2); // stdglobalweathergrid.cpp:35
	void RemoveSamePositionFromList(unsigned int* nVectors); // stdglobalweathergrid.cpp:60
	static void Clear(WVectorList* list); // stdglobalweathergrid.cpp:101
}; // sizeof 0x20
struct TVector;
struct TWeatherGridExclusionSurfaceList {
	TWeatherGridExclusionSurface m_surface;
	TWeatherGridExclusionSurfaceList* m_next;
	TWeatherGridExclusionSurfaceList* m_end;
	TWeatherGridExclusionSurfaceList(TVector* list, unsigned int nPoints); // stdglobalweathergrid.cpp:152
	TWeatherGridExclusionSurfaceList(TWeatherGridExclusionSurface& s); // stdglobalweathergrid.cpp:159
	static void Clear(TWeatherGridExclusionSurfaceList* list); // stdglobalweathergrid.cpp:167
}; // sizeof 0x34


inline void TWeatherGridArea::Construct(const TVector2& min, const TVector2& max) // FUNCTION: SHH 0x10f3e440
{
	m_radiusw = (max.x - min.x) / 2.0;
	m_radiush = (max.y - min.y) / 2.0;
	m_center.x = min.x + m_radiusw;
	m_center.y = min.y + m_radiush;
}

inline void TWeatherGridTreeNodes::RemoveEmptyNode() // FUNCTION: SHH 0x10f3e500
{
	for (unsigned int i = 0; i < 4; i++)
	{
		if (m_Nodes[i])
		{
			m_Nodes[i]->RemoveEmptyNode();
			if (m_Nodes[i]->IsEmpty())
			{
				m_Nodes[i]->Destroy();
				delete m_Nodes[i];
				m_Nodes[i] = 0;
			}
		}
	}
}

inline bool TWeatherGridTreeNodes::IsEmpty() // FUNCTION: SHH 0x10f3e5c0
{
	if (m_nPoints || m_nExclusionSurface || m_nCeilingSurface)
		return false;
	if (m_nNodePoints || m_nNodesExclusions || m_nNodesCeilings)
		return false;
	return true;
}

inline void TWeatherGridTreeNodes::Destroy() // FUNCTION: SHH 0x10f3e630
{
	for (unsigned int i = 0; i < 4; i++)
	{
		if (m_Nodes[i])
		{
			m_Nodes[i]->Destroy();
			delete m_Nodes[i];
			m_Nodes[i] = 0;
		}
	}
	m_nCeilingSurface = 0;
	m_nExclusionSurface = 0;
	m_nPoints = 0;
	m_nNodesCeilings = 0;
	m_nNodesExclusions = 0;
	m_nNodePoints = 0;

	if (m_points)
	{
		delete m_points;
		m_points = 0;
	}
	if (m_Ceilings)
	{
		delete m_Ceilings;
		m_Ceilings = 0;
	}
	if (m_Exclusions)
	{
		delete m_Exclusions;
		m_Exclusions = 0;
	}
}

inline bool TWeatherGridArea::IsInArea(float x, float y, float radius) // FUNCTION: SHH 0x10f3e870
{
	float dx = x - m_center.x;
	if (dx > m_radiusw + radius || dx < -m_radiusw - radius)
		return false;
	float dy = y - m_center.y;
	if (dy > m_radiush + radius || dy < -m_radiush - radius)
		return false;
	return true;
}

inline bool TWeatherGridArea::SimpleCollide(const TWeatherGridArea& a) // FUNCTION: SHH 0x10f3ebe0
{
	float dx = a.m_center.x - m_center.x;
	float combinedWidth = a.m_radiusw + m_radiusw;
	if (dx > combinedWidth || dx < -combinedWidth)
		return false;

	float yDistance = a.m_center.y - m_center.y;
	float combinedHeight = a.m_radiush + m_radiush;
	if (yDistance > combinedHeight || yDistance < -combinedHeight)
		return false;
	return true;
}

inline void TWeatherGrid::ConstructQuadTrees(TVector2& min, TVector2& max) // FUNCTION: SHH 0x10f3ee20
{
	if (m_grid)
	{
		m_grid->Destroy();
		delete m_grid;
		m_grid = 0;
	}
	m_grid = new TWeatherGridTreeNodes;
	m_grid->Construct(min, max);
}
inline TWeatherGridTreeNodes::TWeatherGridTreeNodes() // FUNCTION: SHH 0x10f3ef20
{
	m_points = 0;
	m_Ceilings = 0;
	m_Exclusions = 0;
	m_nCeilingSurface = 0;
	m_nExclusionSurface = 0;
	m_nPoints = 0;
	m_nNodesCeilings = 0;
	m_nNodesExclusions = 0;
	m_nNodePoints = 0;
	m_height = 0.0f;
	for (unsigned int i = 0; i < 4; i++)
		m_Nodes[i] = 0;
}

inline void TWeatherGridTreeNodes::Construct(TVector2& min, TVector2& max) // STUB: SHH 0x10f3f010 // 766/766: same addsd xmm0,xmm1 vs xmm1,xmm0 on (max-min)/2.0+min.
{
	m_bounds.Construct(min, max);
	unsigned int maxSize = static_cast<unsigned int>((m_bounds.m_radiusw > m_bounds.m_radiush) ? m_bounds.m_radiusw : m_bounds.m_radiush);
	if (maxSize > 128)
	{
		TVector2 topLeft, topMid, center, botMid, midRight;
		topLeft.x = min.x;
		topLeft.y = static_cast<float>((max.y - min.y) / 2.0 + min.y);
		topMid.x = static_cast<float>((max.x - min.x) / 2.0 + min.x);
		topMid.y = max.y;
		center.x = topMid.x;
		center.y = topLeft.y;
		botMid.x = topMid.x;
		botMid.y = min.y;
		midRight.x = max.x;
		midRight.y = topLeft.y;

		m_Nodes[0] = new TWeatherGridTreeNodes;
		m_Nodes[0]->Construct(topLeft, topMid);
		m_Nodes[1] = new TWeatherGridTreeNodes;
		m_Nodes[1]->Construct(min, center);
		m_Nodes[2] = new TWeatherGridTreeNodes;
		m_Nodes[2]->Construct(center, max);
		m_Nodes[3] = new TWeatherGridTreeNodes;
		m_Nodes[3]->Construct(botMid, midRight);
	}
}


inline bool TWeatherGridTreeNodes::GetFitNode(TVector& p, TWeatherGridTreeNodes** node) // FUNCTION: SHH 0x10f3e790
{
	if (*node)
		return true;
	if (!m_bounds.IsInArea(p.x, p.z, 0.0f))
		return false;

	int leaf = 1;
	for (unsigned int i = 0; i < 4; i++)
	{
		if (m_Nodes[i])
		{
			leaf = 0;
			m_Nodes[i]->GetFitNode(p, node);
			if (*node)
				return true;
		}
	}
	if (leaf)
		*node = this;
	return true;
}

inline bool TWeatherGridTreeNodes::GetFitNode(TWeatherGridArea& p, TWeatherGridTreeNodes** node) // FUNCTION: SHH 0x10f3e980
{
	if (*node)
		return true;
	if (m_bounds.Collide(p) != TWeatherGridArea::Contained)
		return false;

	int leaf = 1;
	for (unsigned int i = 0; i < 4; i++)
	{
		if (m_Nodes[i])
		{
			if (m_Nodes[i]->GetFitNode(p, node))
				leaf = 0;
			if (*node)
				return true;
		}
	}
	if (leaf)
		*node = this;
	return true;
}

inline unsigned int TWeatherGridArea::Collide(const TWeatherGridArea& a) // FUNCTION: SHH 0x10f3ea50
{
	if (!SimpleCollide(a))
		return 0;

	unsigned int sides = 0;
	if (a.m_center.x - a.m_radiusw <= m_center.x - m_radiusw)
		sides |= CrossesLeft;
	if (a.m_center.x + a.m_radiusw >= m_center.x + m_radiusw)
		sides |= CrossesRight;
	if (a.m_center.y - a.m_radiush <= m_center.y - m_radiush)
		sides |= CrossesBottom;
	if (a.m_center.y + a.m_radiush >= m_center.y + m_radiush)
		sides |= CrossesTop;
	if (!sides)
		sides = Contained;
	return sides;
}

inline void TWeatherGridTreeNodes::RetriveNodeCounts() // FUNCTION: SHH 0x10f3ed00
{
	m_nNodesCeilings += m_nCeilingSurface;
	m_nNodesExclusions += m_nExclusionSurface;
	m_nNodePoints += m_nPoints;
	for (unsigned int i = 0; i < 4; i++)
	{
		if (m_Nodes[i])
		{
			m_Nodes[i]->RetriveNodeCounts();
			m_nNodesCeilings += m_Nodes[i]->m_nNodesCeilings;
			m_nNodesExclusions += m_Nodes[i]->m_nNodesExclusions;
			m_nNodePoints += m_Nodes[i]->m_nNodePoints;
		}
	}
}

#endif
