#ifndef STDGLOBALWEATHERGRID_H
#define STDGLOBALWEATHERGRID_H

#include "../Standard/StdMathVector.h"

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

#endif
