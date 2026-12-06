#include "StdGlobalWeatherGrid.h"
#include "../Standard/StdMem_Track.h"
#include "../Standard/StdAssert.h"






























bool WVectorList::Equal(TVector& p1, TVector& p2) // FUNCTION: SHH 0x10f3f530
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

void WVectorList::RemoveSamePositionFromList(unsigned int* nVectors) // STUB: SHH 0x10f3f3d0 // Open. The walk agrees in shape, but copying the vector emits different instructions.
{
	WVectorList* tail = m_next;
	WVectorList* previous = this;

	WVectorList* head = this;

	while (tail)
	{


		WVectorList* next = tail;



		TVector p = previous->m_p;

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






struct TWeatherGridCeilingSurfaceList
{
	TWeatherGridCeilingSurface m_surface;
	TWeatherGridCeilingSurfaceList* m_next;
	TWeatherGridCeilingSurfaceList* m_end;
};








































TWeatherGridExclusionSurfaceList::TWeatherGridExclusionSurfaceList(TVector* list, unsigned int nPoints) // FUNCTION: SHH 0x10f3fa90
{
	m_surface.Construct(list, nPoints);
	m_next = 0;
	m_end = 0;

}
































bool TWeatherGridExclusionSurface::Construct(TVector* pList, unsigned int nPoints) // STUB: SHH 0x10f3ae00 // 1023/1023 (99.4%): only addsd xmm0,xmm1 vs xmm1,xmm0 on (max-min)/2.0+min.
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

	m_center.x = static_cast<float>((max.x - min.x) / 2.0 + min.x);
	m_center.y = static_cast<float>((max.y - min.y) / 2.0 + min.y);
	m_center.z = static_cast<float>((max.z - min.z) / 2.0 + min.z);

	m_radius = (max - m_center).Length();
	return true;
}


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









bool TWeatherGrid::ProcessAll() // STUB: SHH 0x10f3b9f0 // Open. The build, cleanup, and allocation sequence still needs reconstruction.
{
	// Surface placement and the temporary list ownership still need reconstruction.
	return false;
}

































































































































































void TWeatherGrid::AddSurface(TVector* vertexList, unsigned int numVerts, unsigned int surfaceType) // STUB: SHH 0x10f3c220 // Open. The polygon partitioning and registration path still needs reconstruction.
{





































































































}

void* TWeatherGrid::TessilateTri(void* vList, unsigned int* nVectors) // STUB: SHH 0x10f3c9e0 // Open. The triangle subdivision rules and list mutation still need reconstruction.
{






































































































































	return vList;
}

inline void TWeatherGridArea::Construct(const TVector2& min, const TVector2& max) // FUNCTION: SHH 0x10f3e440
{
	m_radiusw = (max.x - min.x) / 2.0;
	m_radiush = (max.y - min.y) / 2.0;
	m_center.x = min.x + m_radiusw;
	m_center.y = min.y + m_radiush;
}

void TWeatherGridTreeNodes::RemoveEmptyNode() // FUNCTION: SHH 0x10f3e500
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

void TWeatherGrid::ConstructQuadTrees(TVector2& min, TVector2& max) // FUNCTION: SHH 0x10f3ee20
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

bool TWeatherGridCeilingSurface::Construct(TVector* pList, unsigned int nPoints) // FUNCTION: SHH 0x10f3f6a0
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


bool TWeatherGridTreeNodes::GetFitNode(TVector& p, TWeatherGridTreeNodes** node) // FUNCTION: SHH 0x10f3e790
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

bool TWeatherGridTreeNodes::GetFitNode(TWeatherGridArea& p, TWeatherGridTreeNodes** node) // FUNCTION: SHH 0x10f3e980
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

void TWeatherGridTreeNodes::RetriveNodeCounts() // FUNCTION: SHH 0x10f3ed00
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
