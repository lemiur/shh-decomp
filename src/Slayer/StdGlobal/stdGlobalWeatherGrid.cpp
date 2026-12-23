#include "StdGlobalWeatherGrid.h"
#include "../Standard/StdMem_Track.h"
#include "../Standard/StdAssert.h"
#include <exception>





















// Holds one point that is not linked into a list yet.
inline WVectorList::WVectorList(TVector& p) { m_p = p; m_next = 0; m_end = 0; }





// Returns true when the points are within 0.3 units of each other on every axis.
inline bool WVectorList::Equal(TVector& p1, TVector& p2) // FUNCTION: SHH 0x10f3f530
{
	float tolerance = 0.3f;
	float delta = p1.x - p2.x;
	if (delta < 0.0)
		delta = -delta;
	if (delta > tolerance)
		return false;

	delta = p1.y - p2.y;
	if (delta < 0.0)
		delta = -delta;
	if (delta > tolerance)
		return false;

	delta = p1.z - p2.z;
	if (delta < 0.0)
		delta = -delta;
	if (delta > tolerance)
		return false;

	return true;

}
// Removes points that lie within 0.3 units of an earlier point, looking at most 300 points ahead.
inline void WVectorList::RemoveSamePositionFromList(unsigned int* nVectors) // FUNCTION: SHH 0x10f3f3d0
{
	WVectorList* tail = m_next;
	WVectorList* previous = this;

	WVectorList* head = this;

	while (tail)
	{


		WVectorList* next = tail;



		TVector p; p = previous->m_p;

		unsigned int count = 0;
		while (next && count < 300)
		{
			if (Equal(p, next->m_p))
			{
				previous->m_next = next->m_next;


				delete next;
				next = previous;
				--*nVectors;
			}
			previous = next;
			next = next->m_next;
			count++;
		}
		previous = head->m_next;
		tail = previous->m_next;
		head = previous;
	}


}

// Deletes every node of the list, including the first.
inline void WVectorList::Clear(WVectorList* list) { WVectorList* pPrev; WVectorList* pCurr = list; while (pCurr) { pPrev = pCurr; pCurr = pCurr->m_next; delete pPrev; } }


// A linked list of ceiling surfaces, which holds them until ProcessAll() moves them into the grid.
struct TWeatherGridCeilingSurfaceList
{
	TWeatherGridCeilingSurface m_surface;
	TWeatherGridCeilingSurfaceList* m_next;
	TWeatherGridCeilingSurfaceList* m_end;
	TWeatherGridCeilingSurfaceList(TWeatherGridCeilingSurface& s) { m_surface = s; m_next = 0; m_end = 0; }
	static void Clear(TWeatherGridCeilingSurfaceList* list) { TWeatherGridCeilingSurfaceList* pPrev; TWeatherGridCeilingSurfaceList* pCurr = list; while (pCurr) { pPrev = pCurr; pCurr = pCurr->m_next; delete pPrev; } }
	TWeatherGridCeilingSurfaceList(TVector* list, unsigned int nPoints) { m_surface.Construct(list, nPoints); m_next = 0; m_end = 0; }
};




































// Makes a list node from the outline points of an exclusion surface.
inline TWeatherGridExclusionSurfaceList::TWeatherGridExclusionSurfaceList(TVector* list, unsigned int nPoints) // FUNCTION: SHH 0x10f3fa90
{
	m_surface.Construct(list, nPoints);
	m_next = 0;
	m_end = 0;

}
// Makes a list node that shares its outline points with an existing exclusion surface.
inline TWeatherGridExclusionSurfaceList::TWeatherGridExclusionSurfaceList(TWeatherGridExclusionSurface& s) { m_surface = s; m_next = 0; m_end = 0; }
inline void TWeatherGridExclusionSurfaceList::Clear(TWeatherGridExclusionSurfaceList* list) { TWeatherGridExclusionSurfaceList* pPrev; TWeatherGridExclusionSurfaceList* pCurr = list; while (pCurr) { pPrev = pCurr; pCurr = pCurr->m_next; delete pPrev; } }












WVectorList* gRootList = 0;
TWeatherGridCeilingSurfaceList* gRootCeilingSurface = 0;
TWeatherGridExclusionSurfaceList* gRootExclusionSurface = 0;
static unsigned int gTotalPoints = 0;
static unsigned int gTotalCeilingSurface = 0;
static unsigned int gTotalExclusionSurface = 0;
static TVector2 gMax;
static TVector2 gMin;
static bool gFirst = true;






// Copies the outline points and works out the bounds, the center and the bounding radius. Returns false when
// there are no points.
bool TWeatherGridExclusionSurface::Construct(TVector* pList, unsigned int nPoints) // FUNCTION: SHH 0x10f3ae00
{
	if (!nPoints)
		return false;

	m_nPoints = static_cast<unsigned short>(nPoints);
	m_points = new TVectorP[nPoints];

	TVectorP min;
	min = pList[0];
	TVectorP max;
	max = pList[0];

	for (unsigned int i = 0; i < nPoints; ++i)
	{
		m_points[i].x = pList[i].x;
		m_points[i].y = pList[i].y;
		m_points[i].z = pList[i].z;

		if (min.x > m_points[i].x)
			min.x = m_points[i].x;
		if (min.y > m_points[i].y)
			min.y = m_points[i].y;
		if (min.z > m_points[i].z)
			min.z = m_points[i].z;

		if (max.x < m_points[i].x)
			max.x = m_points[i].x;
		if (max.y < m_points[i].y)
			max.y = m_points[i].y;
		if (max.z < m_points[i].z)
			max.z = m_points[i].z;
	}

	TVector2 min2, max2;
	min2.x = min.x;
	min2.y = min.z;
	max2.x = max.x;
	max2.y = max.z;
	m_bounds.Construct(min2, max2);

	m_center.x = min.x + (max.x - min.x) / 2;
	m_center.y = min.y + (max.y - min.y) / 2;
	m_center.z = min.z + (max.z - min.z) / 2;

	m_radius = (max - m_center).Length();
	return true;
}

// Turns the temporary linked lists of this node and all nodes below it into arrays, and frees the lists.
void TWeatherGridTreeNodes::ProcessFromRawList() // FUNCTION: SHH 0x10f3b200
{
	WVectorList* pointList = reinterpret_cast<WVectorList*>(m_points);
	TWeatherGridCeilingSurfaceList* ceilList = reinterpret_cast<TWeatherGridCeilingSurfaceList*>(m_Ceilings);
	TWeatherGridExclusionSurfaceList* pExclusionList = reinterpret_cast<TWeatherGridExclusionSurfaceList*>(m_Exclusions);
	unsigned int CellCount = 0;
	if (m_nCeilingSurface)
	{
		m_Ceilings = new TWeatherGridCeilingSurface[m_nCeilingSurface + 1];
		TWeatherGridCeilingSurfaceList* pPrev;
		TWeatherGridCeilingSurfaceList* pCurr = ceilList;
		while (pCurr)
		{
			m_Ceilings[CellCount] = pCurr->m_surface;
			CellCount++;
			pCurr = pCurr->m_next;
		}



		ASSERTMSG(m_nCeilingSurface==CellCount, "Ceiling surface number mismached!\n");
		pCurr = ceilList;
		while (pCurr)
		{
			pPrev = pCurr;
			pCurr = pCurr->m_next;
			delete pPrev;
		}
	}
	if (m_nExclusionSurface)
	{
		m_Exclusions = new TWeatherGridExclusionSurface[m_nExclusionSurface + 1];
		CellCount = 0;
		TWeatherGridExclusionSurfaceList* pPrev;
		TWeatherGridExclusionSurfaceList* pCurr = pExclusionList;
		while (pCurr)
		{
			m_Exclusions[CellCount] = pCurr->m_surface;
			CellCount++;
			pCurr = pCurr->m_next;
		}



		ASSERTMSG(m_nExclusionSurface==CellCount, "exclusion surface number mismached!\n");
		pCurr = pExclusionList;
		while (pCurr)
		{
			pPrev = pCurr;
			pCurr = pCurr->m_next;
			delete pPrev;
		}
	}
	if (m_nPoints)
	{
		m_points = new TWeatherGridSplashPoint[m_nPoints + 1];
		CellCount = 0;
		WVectorList* cur = pointList;
		float avgHeight = 0.0f;
		while (cur)
		{
			avgHeight += cur->m_p.y;
			CellCount++;
			cur = cur->m_next;
		}










		ASSERTMSG(m_nPoints==CellCount, "Splash point number mismached!\n");
		avgHeight /= CellCount;
		m_height = avgHeight;
		cur = pointList;
		CellCount = 0;
		WVectorList* del;
		while (cur)
		{
			int t = static_cast<int>(cur->m_p.x - m_bounds.m_center.x);



			ASSERTMSG((t<=127)&&(t>=-127), "x is over 127!\n");
			m_points[CellCount].x = static_cast<signed char>(t);
			t = static_cast<int>(cur->m_p.z - m_bounds.m_center.y);



			ASSERTMSG((t<=127)&&(t>=-127), "y is over 127!\n");
			m_points[CellCount].y = static_cast<signed char>(t);
			t = static_cast<int>(cur->m_p.y - m_height);



			ASSERTMSG((t<=32767)&&(t>=-32767), "height is over 32767!\n");
			m_points[CellCount].height = static_cast<short>(t);
			CellCount++;
			cur = cur->m_next;
		}
		cur = pointList;
		while (cur)
		{
			del = cur;
			cur = cur->m_next;
			delete del;
		}
	}
	for (unsigned int i = 0; i < 4; i++)
	{
		if (m_Nodes[i])
			m_Nodes[i]->ProcessFromRawList();
	}
}






// Builds the quad tree from everything AddSurface() collected: merges splash points that coincide, sorts the
// points, ceilings and exclusion surfaces into cells, removes empty cells and clears the collected data.
// Returns false when there are no splash points.
bool TWeatherGrid::ProcessAll() // FUNCTION: SHH 0x10f3b9f0
{
	if (!gTotalPoints)
		return false;
	if (gRootList)
		gRootList->RemoveSamePositionFromList(&gTotalPoints);
	gMin.x -= 1.0f;
	gMin.y -= 1.0f;
	gMax.x += 1.0f;
	gMax.y += 1.0f;
	ConstructQuadTrees(gMin, gMax);
	WVectorList* pointList = gRootList;
	while (pointList)
	{
		TWeatherGridTreeNodes* node = 0;
		if (m_grid)
			m_grid->GetFitNode(pointList->m_p, &node);
		if (node)
		{
			if (!node->m_points)
			{
				node->m_points = reinterpret_cast<TWeatherGridSplashPoint*>(new WVectorList(pointList->m_p));
				WVectorList* list = reinterpret_cast<WVectorList*>(node->m_points);
				list->m_end = list;
			}
			else
			{
				WVectorList* head = reinterpret_cast<WVectorList*>(node->m_points);
				WVectorList* tail = head->m_end;
				tail->m_next = new WVectorList(pointList->m_p);
				head->m_end = tail->m_next;
			}
			node->m_nPoints++;
		}
		else












			ASSERT(node!=NULL);
		pointList = pointList->m_next;
	}
	TWeatherGridCeilingSurfaceList* ceilList = gRootCeilingSurface;
	while (ceilList)
	{
		TWeatherGridTreeNodes* node = 0;
		if (m_grid)
			m_grid->GetFitNode(ceilList->m_surface.m_bounds, &node);
		if (node)
		{
			if (!node->m_Ceilings)
			{
				node->m_Ceilings = reinterpret_cast<TWeatherGridCeilingSurface*>(new TWeatherGridCeilingSurfaceList(ceilList->m_surface));
				TWeatherGridCeilingSurfaceList* list = reinterpret_cast<TWeatherGridCeilingSurfaceList*>(node->m_Ceilings);
				list->m_end = list;
			}
			else
			{
				TWeatherGridCeilingSurfaceList* head = reinterpret_cast<TWeatherGridCeilingSurfaceList*>(node->m_Ceilings);
				TWeatherGridCeilingSurfaceList* tail = head->m_end;
				tail->m_next = new TWeatherGridCeilingSurfaceList(ceilList->m_surface);
				head->m_end = tail->m_next;
			}
			node->m_nCeilingSurface++;
		}
		else













			ASSERT(node!=NULL);
		ceilList = ceilList->m_next;
	}
	TWeatherGridExclusionSurfaceList* pExclusionList = gRootExclusionSurface;
	while (pExclusionList)
	{
		TWeatherGridTreeNodes* node = 0;
		if (m_grid)
			m_grid->GetFitNode(pExclusionList->m_surface.m_bounds, &node);
		if (node)
		{
			if (!node->m_Exclusions)
			{
				node->m_Exclusions = reinterpret_cast<TWeatherGridExclusionSurface*>(new TWeatherGridExclusionSurfaceList(pExclusionList->m_surface));
				TWeatherGridExclusionSurfaceList* list = reinterpret_cast<TWeatherGridExclusionSurfaceList*>(node->m_Exclusions);
				list->m_end = list;
			}
			else
			{
				TWeatherGridExclusionSurfaceList* head = reinterpret_cast<TWeatherGridExclusionSurfaceList*>(node->m_Exclusions);
				TWeatherGridExclusionSurfaceList* tail = head->m_end;
				tail->m_next = new TWeatherGridExclusionSurfaceList(pExclusionList->m_surface);
				head->m_end = tail->m_next;
			}
			node->m_nExclusionSurface++;
		}
		else













			ASSERT(node!=NULL);
		pExclusionList = pExclusionList->m_next;
	}
	m_totalCeilingSurface = static_cast<unsigned short>(gTotalCeilingSurface);
	m_totalExclusionSurface = static_cast<unsigned short>(gTotalExclusionSurface);
	m_totalPoints = static_cast<unsigned short>(gTotalPoints);
	WVectorList::Clear(gRootList);
	gRootList = 0;
	gTotalPoints = 0;
	TWeatherGridCeilingSurfaceList::Clear(gRootCeilingSurface);
	gRootCeilingSurface = 0;
	gTotalCeilingSurface = 0;
	TWeatherGridExclusionSurfaceList::Clear(gRootExclusionSurface);
	gRootExclusionSurface = 0;
	gTotalExclusionSurface = 0;
	if (m_grid)
	{
		m_grid->RetriveNodeCounts();
		m_grid->RemoveEmptyNode();
		m_grid->ProcessFromRawList();
	}
	gFirst = true;
	return true;
}













// Collects a surface for the next ProcessAll(). Type 1 is a triangle list on which splash points are placed,
// type 2 a ceiling and type 3 an exclusion surface. Any other type but 0 only widens the bounds of the grid.
void TWeatherGrid::AddSurface(TVector* vertexList, unsigned int numVerts, unsigned int surfaceType) // FUNCTION: SHH 0x10f3c220
{
	if (!vertexList)
		return;
	if (!surfaceType)
		return;
	for (unsigned int i = 0; i < numVerts; i++)
	{
		if (gFirst)
		{
			gMin.x = vertexList[i].x;
			gMin.y = vertexList[i].z;
			gMax.x = vertexList[i].x;
			gMax.y = vertexList[i].z;
			gFirst = false;
		}
		else
		{
			if (gMin.x > vertexList[i].x) gMin.x = vertexList[i].x;
			if (gMin.y > vertexList[i].z) gMin.y = vertexList[i].z;
			if (gMax.x < vertexList[i].x) gMax.x = vertexList[i].x;
			if (gMax.y < vertexList[i].z) gMax.y = vertexList[i].z;
		}
	}
	switch (surfaceType)
	{
	case 2:
		if (!gRootCeilingSurface)
		{
			gRootCeilingSurface = new TWeatherGridCeilingSurfaceList(vertexList, numVerts);
			gRootCeilingSurface->m_end = gRootCeilingSurface;
		}
		else
		{
			gRootCeilingSurface->m_end->m_next = new TWeatherGridCeilingSurfaceList(vertexList, numVerts);
			gRootCeilingSurface->m_end = gRootCeilingSurface->m_end->m_next;
		}
		gTotalCeilingSurface++;
		break;
	case 3:
		if (!gRootExclusionSurface)
		{
			gRootExclusionSurface = new TWeatherGridExclusionSurfaceList(vertexList, numVerts);
			gRootExclusionSurface->m_end = gRootExclusionSurface;
		}
		else
		{
			gRootExclusionSurface->m_end->m_next = new TWeatherGridExclusionSurfaceList(vertexList, numVerts);
			gRootExclusionSurface->m_end = gRootExclusionSurface->m_end->m_next;
		}
		gTotalExclusionSurface++;
		break;
	case 1:
		{
			unsigned int numTris = numVerts / 3;
			for (unsigned int i = 0; i < numTris; i++)
			{
				if (!gRootList)
				{
					gRootList = new WVectorList(vertexList[0]);
					gRootList->m_end = gRootList;
					WVectorList* pCurr = gRootList->m_end;
					pCurr->m_next = new WVectorList(vertexList[1]);
					pCurr = pCurr->m_next;
					pCurr->m_next = new WVectorList(vertexList[2]);
				}
				else
				{
					WVectorList* pCurr = gRootList->m_end;
					pCurr->m_next = new WVectorList(vertexList[i * 3]);
					gRootList->m_end = pCurr->m_next;
					pCurr = pCurr->m_next;
					pCurr->m_next = new WVectorList(vertexList[i * 3 + 1]);
					pCurr = pCurr->m_next;
					pCurr->m_next = new WVectorList(vertexList[i * 3 + 2]);
				}
				gTotalPoints += 3;
				gRootList->m_end = reinterpret_cast<WVectorList*>(TessilateTri(gRootList->m_end, &gTotalPoints));
			}
		}
		break;
	}
}



















// Adds splash points to a triangle, whose corners are the first three nodes of vList. They lie on lines from
// its shortest edge to the opposite corner, in steps of 15 units with every second step left out. A triangle
// with no side over 15 units gets none. Returns the last node of the list.
void* TWeatherGrid::TessilateTri(void* vList, unsigned int* nVectors) // FUNCTION: SHH 0x10f3c9e0
{
	WVectorList* list = reinterpret_cast<WVectorList*>(vList);
	TVector t1; t1 = list->m_p;
	list = list->m_next;
	TVector t2; t2 = list->m_p;
	list = list->m_next;
	TVector t3; t3 = list->m_p;
	float d1 = (t1 - t2).Length();
	float d2 = (t1 - t3).Length();
	float d3 = (t2 - t3).Length();
	if (d1 <= 15.0 && d2 <= 15.0 && d3 <= 15.0)
		return list;
	TVector edge[2];
	TVector min = t1;
	TVector max = t1;
	if (min.x > t2.x) min.x = t2.x;
	if (min.y > t2.y) min.y = t2.y;
	if (min.z > t2.z) min.z = t2.z;
	if (min.x > t3.x) min.x = t3.x;
	if (min.y > t3.y) min.y = t3.y;
	if (min.z > t3.z) min.z = t3.z;
	if (max.x < t2.x) max.x = t2.x;
	if (max.y < t2.y) max.y = t2.y;
	if (max.z < t2.z) max.z = t2.z;
	if (max.x < t3.x) max.x = t3.x;
	if (max.y < t3.y) max.y = t3.y;
	if (max.z < t3.z) max.z = t3.z;
	TVector top;
	float maxLen;
	if (d1 <= d2 && d1 <= d3) { edge[0] = t1; edge[1] = t2; top = t3; maxLen = d1; }
	else if (d2 <= d1 && d2 <= d3) { edge[0] = t1; edge[1] = t3; top = t2; maxLen = d2; }
	else { edge[0] = t2; edge[1] = t3; top = t1; maxLen = d3; }
	int nEdge = static_cast<int>(maxLen / 15.0 - 1.0);
	TVector* edgePoints = new TVector[nEdge + 2];
	edgePoints[0] = edge[0];
	edgePoints[1] = edge[1];
	if (nEdge >= 1)
	{
		unsigned int dist = 15;
		TVector dir = edge[1] - edge[0];
		dir.Normalize();
		for (unsigned int i = 0; i < static_cast<unsigned int>(nEdge); i++)
		{
			edgePoints[i + 2] = edge[0] + dir * static_cast<float>(dist);
			dist += 15;
			if (dist >= maxLen)
				break;
		}
	}
	unsigned int numEdgePoints = nEdge + 2;
	int skip = 0;
	for (unsigned int i = 0; i < numEdgePoints; i++)
	{
		TVector dir = top - edgePoints[i];
		unsigned int l = static_cast<unsigned int>(dir.Length());
		int nSteps = l / 15 - 1;
		if (nSteps >= 1)
		{
			dir.Normalize();
			unsigned int dist;
			if (i < 2)
				dist = 15;
			else
				dist = 0;
			int done = 0;
			for (unsigned int j = 0; j < static_cast<unsigned int>(nSteps) && !done; j++)
			{
				if (!skip)
				{
					TVector v = edgePoints[i] + dir * static_cast<float>(dist);
					if (v.x < min.x || v.z < min.z)








































						ASSERT(0);
					if (v.x > max.x || v.z > max.z)



						ASSERT(0);
					list->m_next = new WVectorList(v);
					list = list->m_next;
					(*nVectors)++;
				}
				dist += 15;
				if (dist >= l)
					done = 1;
				skip = !skip;
			}
		}
	}
	return list;
}






// Stores a ceiling from a triangle list: its bounds, its lowest height, and the triangles relative to the
// center. Returns false for fewer than 3 points.
inline bool TWeatherGridCeilingSurface::Construct(TVector* pList, unsigned int nPoints) // FUNCTION: SHH 0x10f3f6a0
{
	if (!pList || nPoints < 3)
		return false;

	TVector2 min, max;
	min.x = pList[0].x;
	min.y = pList[0].z;
	max.x = pList[0].x;
	max.y = pList[0].z;
	m_height = pList[0].y;
	for (unsigned int i = 1; i < nPoints; ++i)
	{
		if (min.x > pList[i].x)
			min.x = pList[i].x;
		if (min.y > pList[i].z)
			min.y = pList[i].z;
		if (max.x < pList[i].x)
			max.x = pList[i].x;
		if (max.y < pList[i].z)
			max.y = pList[i].z;
		if (m_height > pList[i].y)
			m_height = pList[i].y;
	}
	m_bounds.Construct(min, max);
	m_nPolys = static_cast<unsigned short>(nPoints / 3);
	m_polys = new TWeatherGridCeilingTri[m_nPolys];
	for (unsigned int i = 0; i < m_nPolys; ++i)
	{
		m_polys[i].m_verts[0] = static_cast<short>(pList[i * 3].x - m_bounds.m_center.x);
		m_polys[i].m_verts[1] = static_cast<short>(pList[i * 3].z - m_bounds.m_center.y);
		m_polys[i].m_verts[2] = static_cast<short>(pList[i * 3 + 1].x - m_bounds.m_center.x);
		m_polys[i].m_verts[3] = static_cast<short>(pList[i * 3 + 1].z - m_bounds.m_center.y);
		m_polys[i].m_verts[4] = static_cast<short>(pList[i * 3 + 2].x - m_bounds.m_center.x);
		m_polys[i].m_verts[5] = static_cast<short>(pList[i * 3 + 2].z - m_bounds.m_center.y);
	}
	return true;
}
















































































































































































































































































