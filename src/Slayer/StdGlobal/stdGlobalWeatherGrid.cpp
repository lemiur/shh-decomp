#include "StdGlobalWeatherGrid.h"
#include "../Standard/StdMem_Track.h"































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




















































TWeatherGridExclusionSurfaceList::TWeatherGridExclusionSurfaceList(TVector* list, unsigned int nPoints) // FUNCTION: SHH 0x10f3fa90
{
	m_surface.Construct(list, nPoints);
	m_next = 0;
	m_end = 0;

}
































bool TWeatherGridExclusionSurface::Construct(TVector* pList, unsigned int nPoints) // STUB: SHH 0x10f3ae00 // Open. The retail clipping and polygon bounds construction still need reconstruction.
{
	// Bounds and exclusion polygon allocation still need reconstruction.
	return false;








































}


void TWeatherGridTreeNodes::ProcessFromRawList() // STUB: SHH 0x10f3b200 // Open. The raw polygon subdivision and child queue still need reconstruction.
{

























































































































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

void TWeatherGridArea::Construct(const TVector2& min, const TVector2& max) // FUNCTION: SHH 0x10f3e440
{
	m_radiusw = (max.x - min.x) / 2.0;
	m_radiush = (max.y - min.y) / 2.0;
	m_center.x = min.x + m_radiusw;
	m_center.y = min.y + m_radiush;
}

void TWeatherGridTreeNodes::RemoveEmptyNode() // STUB: SHH 0x10f3e500 // Open. The recursive removal agrees, but the retail stack frame is larger.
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

bool TWeatherGridTreeNodes::IsEmpty() // FUNCTION: SHH 0x10f3e5c0
{
	if (m_nPoints || m_nExclusionSurface || m_nCeilingSurface)
		return false;
	if (m_nNodePoints || m_nNodesExclusions || m_nNodesCeilings)
		return false;
	return true;
}

void TWeatherGridTreeNodes::Destroy() // FUNCTION: SHH 0x10f3e630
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

bool TWeatherGridArea::IsInArea(float x, float y, float radius) // FUNCTION: SHH 0x10f3e870
{
	float dx = x - m_center.x;
	if (dx > m_radiusw + radius || dx < -m_radiusw - radius)
		return false;
	float dy = y - m_center.y;
	if (dy > m_radiush + radius || dy < -m_radiush - radius)
		return false;
	return true;
}

bool TWeatherGridArea::SimpleCollide(const TWeatherGridArea& a) // FUNCTION: SHH 0x10f3ebe0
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

void TWeatherGrid::ConstructQuadTrees(TVector2& min, TVector2& max) // STUB: SHH 0x10f3ee20 // Open. The quadtree replacement still differs in the new-node temporary layout.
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
TWeatherGridTreeNodes::TWeatherGridTreeNodes() // FUNCTION: SHH 0x10f3ef20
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

void TWeatherGridTreeNodes::Construct(TVector2& min, TVector2& max) // STUB: SHH 0x10f3f010 // Open. Retail allocates 0x10 extra stack bytes (4x4b) before this, same inline-frame pattern as RemoveEmptyNode/GetFitNode.
{
	m_bounds.Construct(min, max);
	unsigned int maxSize = static_cast<unsigned int>((m_bounds.m_radiusw > m_bounds.m_radiush) ? m_bounds.m_radiusw : m_bounds.m_radiush);
	if (maxSize > 128)
	{
		TVector2 topLeft, topMid, center, botMid, midRight;
		topLeft.x = min.x;
		topLeft.y = static_cast<float>(min.y + (max.y - min.y) / 2.0);
		topMid.x = static_cast<float>(min.x + (max.x - min.x) / 2.0);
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


bool TWeatherGridTreeNodes::GetFitNode(TVector& p, TWeatherGridTreeNodes** node) // STUB: SHH 0x10f3e790 // Open. The point lookup agrees, but the retail stack frame is larger.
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

bool TWeatherGridTreeNodes::GetFitNode(TWeatherGridArea& p, TWeatherGridTreeNodes** node) // STUB: SHH 0x10f3e980 // Open. The area lookup agrees, but the retail stack frame is larger.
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

unsigned int TWeatherGridArea::Collide(const TWeatherGridArea& a) // STUB: SHH 0x10f3ea50 // Open. The side tests still differ in operand order and temporary layout.
{
	if (!SimpleCollide(a))
		return 0;

	unsigned int sides = 0;
	if (a.m_center.x - a.m_radiusw <= Left())
		sides |= CrossesLeft;
	if (a.m_center.x + a.m_radiusw >= Right())
		sides |= CrossesRight;
	if (a.m_center.y - a.m_radiush <= Bottom())
		sides |= CrossesBottom;
	if (a.m_center.y + a.m_radiush >= Top())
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
