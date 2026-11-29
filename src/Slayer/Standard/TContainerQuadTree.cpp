// flags: /Oi
#include "TContainerQuadTree.h"
#include "QuadTreeQueryFilter.h"
#include "QuadTreeSubdivisionStrategy.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
















































TContainerQuadTree::TContainerQuadTree() : m_data(0), m_nodeType(QUADTREE_NOT_INIT), m_numObjectsManaged(0), m_maxDepth(0), m_maxObjectsAtLeaf(0) // FUNCTION: SHH 0x100a23c0
{
	for (unsigned int i = 0; i < 4; ++i)
		m_nodes[i] = 0;
}




TContainerQuadTree::~TContainerQuadTree() // FUNCTION: SHH 0x100a25a0
{
	ClearNode();
	if (m_data)
	{
		m_data->Clear();
		delete m_data;
	}

}






unsigned int TContainerQuadTree::CreateNode(unsigned int level, const TArray<TQuadTreeDataInterface *>& dArray, const QuadTreeSubdivisionStrategy* pDivisionStrategy) // FUNCTION: SHH 0x100a2600
{
	unsigned int numObjects = 0;
	TArray<TQuadTreeDataInterface*> assignedObjects;
	assignedObjects.SetAllocLength(dArray.Length());

	for (int i = 0; i < dArray.Length(); ++i)
	{
		TQuadTreeDataInterface* pObject = dArray[i];
		if (!dArray[i]->m_bManaged)
		{
			if (m_boundingBox.Contains(pObject->GetWorldPosition(), 0.001f))
				assignedObjects.Add(dArray[i]);
		}
	}

	if (assignedObjects.Length() == 0)
	{
		m_nodeType = QUADTREE_LEAF;
		return 0;
	}

	if (!pDivisionStrategy->SplitNode(level, this, assignedObjects))
	{
		m_nodeType = QUADTREE_LEAF;
		if (!m_data)
		{
			m_data = new TArray<TQuadTreeDataInterface*>;
			m_data->SetAllocLength(assignedObjects.Length());
		}
		for (int i = 0; i < assignedObjects.Length(); ++i)
		{
			assignedObjects[i]->m_bManaged = true;
			m_data->Add(assignedObjects[i]);
			++m_numObjectsManaged;
		}
		numObjects = m_numObjectsManaged;
	}
	else
	{
		if (level == 0)
			m_nodeType = QUADTREE_ROOT;
		else
			m_nodeType = QUADTREE_NODE;

		TBoundBox thisNodeBoundingBoxes[4];
		m_boundingBox.SplitQuad(thisNodeBoundingBoxes);
		for (unsigned int i = 0; i < 4; ++i)
		{
			m_nodes[i] = new TContainerQuadTree;












			ASSERTMSG(m_nodes[i] != NULL, "Error in allocating space for quad-tree node");

			m_nodes[i]->m_boundingBox = thisNodeBoundingBoxes[i];
			m_nodes[i]->m_tempBoundingBox = m_nodes[i]->m_boundingBox;
			numObjects += m_nodes[i]->CreateNode(level + 1, assignedObjects, pDivisionStrategy);
		}
	}
	return numObjects;














}





void TContainerQuadTree::ClearNode() // FUNCTION: SHH 0x100a2c50
{
	for (unsigned int i = 0; i < 4; ++i)
	{
		if (m_nodes[i])
		{
			m_nodes[i]->ClearNode();
			delete m_nodes[i];
			m_nodes[i] = 0;
		}
	}
}




void TContainerQuadTree::RemoveEmptyNodes(TContainerQuadTree* node) // FUNCTION: SHH 0x100a2cf0
{
	if (!node)
		return;

	for (unsigned int i = 0; i < 4; ++i)
	{
		if (node->m_nodes[i])
		{
			if (node->m_nodes[i]->m_numObjectsManaged == 0)
			{
				node->m_nodes[i]->ClearNode();
				delete node->m_nodes[i];
				node->m_nodes[i] = 0;
			}
			else
				RemoveEmptyNodes(node->m_nodes[i]);
		}
	}

}




void TContainerQuadTree::CalculateNodeObjects(TContainerQuadTree* node) // FUNCTION: SHH 0x100a2dc0
{
	unsigned int numObjects = 0;
	if (node->m_nodeType == QUADTREE_LEAF)
		return;

	for (unsigned int i = 0; i < 4; ++i)
	{
		if (node->m_nodes[i])
		{
			if (node->m_nodes[i]->m_nodeType != QUADTREE_LEAF)
				CalculateNodeObjects(node->m_nodes[i]);
			numObjects += node->m_nodes[i]->m_numObjectsManaged;
		}
	}
	node->m_numObjectsManaged = numObjects;




}

void TContainerQuadTree::ComputeLeafBound(TContainerQuadTree* node) // STUB: SHH 0x100a2e40 // TVector::Length expands from the shared header where retail calls it out of line.
{
	if (node->m_data->Length() == 1)
	{
		node->m_boundingSphere.m_center = (*node->m_data)[0]->GetWorldPosition();
		node->m_boundingSphere.m_radius = (*node->m_data)[0]->GetObjectRadiusBound();
		node->m_boundingCircle.m_center = node->m_boundingSphere.m_center;
		node->m_boundingCircle.m_radius = (*node->m_data)[0]->GetObjectRadiusBound();
		return;
	}
	TVector center;
	center.Zero();
	float fMaxCircleRadius = 1.0f;
	float fMaxSphereRadius = 1.0f;
	for (int i = 0; i < node->m_data->Length(); ++i)
		center += (*node->m_data)[i]->GetWorldPosition();
	center *= 1.0f / node->m_data->Length();

	float fCircleRadius = 0.0f;
	float fSphereRadius = 0.0f;
	for (int i = 0; i < node->m_data->Length(); ++i)
	{
		float fX = center.x - (*node->m_data)[i]->GetWorldPosition().x;
		float fZ = center.z - (*node->m_data)[i]->GetWorldPosition().z;
		fCircleRadius = sqrtf(fX * fX + fZ * fZ) / 2.0f;
		fCircleRadius += (*node->m_data)[i]->GetObjectRadiusBound();
		fSphereRadius = (center - (*node->m_data)[i]->GetWorldPosition()).Length() / 2.0f;
		fSphereRadius += (*node->m_data)[i]->GetObjectRadiusBound();
		if (fSphereRadius > fMaxSphereRadius)
			fMaxSphereRadius = fSphereRadius;
		if (fCircleRadius > fMaxCircleRadius)
			fMaxCircleRadius = fCircleRadius;
	}
	node->m_boundingSphere.m_center = center;
	node->m_boundingSphere.m_radius = fMaxSphereRadius;
	node->m_boundingCircle.m_center = center;
	node->m_boundingCircle.m_radius = fMaxCircleRadius;






































}




void TContainerQuadTree::RecalculateNodesBBox(TContainerQuadTree* node) // FUNCTION: SHH 0x100a34b0
{
	TBoundBox boxes[4];
	unsigned int numBoxes = 0;
	if (node->m_nodeType == QUADTREE_LEAF)
	{
		node->m_boundingBox = node->m_tempBoundingBox;
		ComputeLeafBound(node);
		return;
	}

	for (unsigned int i = 0; i < 4; ++i)
	{
		if (node->m_nodes[i])
		{
			RecalculateNodesBBox(node->m_nodes[i]);
			boxes[numBoxes] = node->m_nodes[i]->m_boundingBox;
			++numBoxes;
		}
	}

	node->m_boundingBox.FromBoxes(boxes, numBoxes);
	float fWidth = node->m_boundingBox.m_vMax.x - node->m_boundingBox.m_vMin.x;
	float fDepth = node->m_boundingBox.m_vMax.z - node->m_boundingBox.m_vMin.z;
	node->m_boundingCircle.m_center = node->m_boundingBox.GetCenter();
	node->m_boundingCircle.m_radius = sqrtf(fWidth * fWidth + fDepth * fDepth) / 2.0f;
	node->m_boundingBox.ToSphere(node->m_boundingSphere);








}







TContainerQuadTree* TContainerQuadTree::CreateFromObjectList(const TArray<TQuadTreeDataInterface *>& dArray, const QuadTreeSubdivisionStrategy* pDivisionStrategy) // FUNCTION: SHH 0x100a3740
{
	if (!dArray.Length())
		return 0;

	TBoundSphere sphere;
	sphere.m_center = dArray[0]->GetWorldPosition();
	sphere.m_radius = dArray[0]->GetObjectRadiusBound();

	TBoundBox box;
	TBoundBox thisBoundingBox;
	sphere.ToBoundBox(box);
	for (int i = 1; i < dArray.Length(); ++i)
	{
		sphere.m_center = dArray[i]->GetWorldPosition();
		sphere.m_radius = dArray[i]->GetObjectRadiusBound();
		sphere.ToBoundBox(thisBoundingBox);
		box = box + thisBoundingBox;
	}
	TContainerQuadTree* pTree = new TContainerQuadTree;
	if (!pTree)
		return 0;
	pTree->m_boundingBox = box;
	pTree->CreateNode(0, dArray, pDivisionStrategy);
	CalculateNodeObjects(pTree);
	RemoveEmptyNodes(pTree);
	RecalculateNodesBBox(pTree);
	ASSERTMSG(dArray.Length() == pTree->m_numObjectsManaged, "There are objects unassigned that were passed into the TContainerQuadTree::CreateFromObjectList\nerror in subdivision strategy?");
	ComputeMaxLeafObject(pTree, pTree->m_maxObjectsAtLeaf);
	ComputeMaxDepth(pTree, 0, pTree->m_maxDepth);
	return pTree;






















}






bool TContainerQuadTree::GetAllNodes_Filtered(const TContainerQuadTree* node, const QuadTreeQueryFilter* pFilter, TArray<TContainerQuadTree const *>& outputArray) // FUNCTION: SHH 0x100a3d00
{
	if (!node)
		return outputArray.Length() > 0;

	QuadTreeQueryFilter::FilterResult result = pFilter->FilterNode(node);
	switch (result)
	{
	case QuadTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN:
		if (node->m_nodeType == QUADTREE_LEAF)
		{
			outputArray.Add(node);
			return true;
		}
		else
		{
			for (unsigned int i = 0; i < 4; ++i)
				GetAllNodes_Filtered(node->m_nodes[i], pFilter, outputArray);
		}
		break;
	case QuadTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN:
		GetAllLeafNodes(node, outputArray);
		break;
	}
	return outputArray.Length() > 0;











}






const TContainerQuadTree* TContainerQuadTree::GetFirstNode_Filtered(const TContainerQuadTree* node, const QuadTreeQueryFilter* pFilter) // FUNCTION: SHH 0x100a3dd0
{
	if (!node)
		return 0;
	if (pFilter->FilterNode(node) != QuadTreeQueryFilter::REJECT_NODE)
	{
		if (node->m_nodeType == QUADTREE_LEAF)
			return node;
		else
		{
			for (unsigned int i = 0; i < 4; ++i)
			{
				const TContainerQuadTree* pFound = GetFirstNode_Filtered(node->m_nodes[i], pFilter);
				if (pFound)
					return pFound;
			}
		}
	}
	return 0;

}






void TContainerQuadTree::GetAllLeafNodes(const TContainerQuadTree* node, TArray<TContainerQuadTree const *>& outputArray) // FUNCTION: SHH 0x100a3e50
{
	if (!node)
		return;
	if (node->m_nodeType == QUADTREE_LEAF)
	{
		outputArray.Add(node);
		return;
	}
	else
	{
		for (unsigned int i = 0; i < 4; ++i)
			GetAllLeafNodes(node->m_nodes[i], outputArray);
	}

}






bool TContainerQuadTree::GetAllObjects_Filtered(const TContainerQuadTree* node, const QuadTreeQueryFilter* pFilter, TArray<TQuadTreeDataInterface *>& outputArray) // FUNCTION: SHH 0x100a3eb0
{
	if (!node)
		return outputArray.Length() > 0;

	QuadTreeQueryFilter::FilterResult result = pFilter->FilterNode(node);
	switch (result)
	{
	case QuadTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN:
		if (node->m_nodeType == QUADTREE_LEAF)
		{
			if (node->m_data)
			{
				for (int i = 0; i < node->m_data->Length(); ++i)
					outputArray.Add((*node->m_data)[i]);
			}
			return true;
		}
		else
		{
			for (unsigned int i = 0; i < 4; ++i)
				GetAllObjects_Filtered(node->m_nodes[i], pFilter, outputArray);
		}
		break;
	case QuadTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN:
		GetAllLeafObjects(node, outputArray);
		break;
	}
	return outputArray.Length() > 0;












}







void TContainerQuadTree::GetAllLeafObjects(const TContainerQuadTree* node, TArray<TQuadTreeDataInterface *>& outputArray) // FUNCTION: SHH 0x100a3fc0
{
	if (!node)
		return;
	if (node->m_nodeType == QUADTREE_LEAF)
	{
		if (node->m_data)
		{
			for (int i = 0; i < node->m_data->Length(); ++i)
				outputArray.Add((*node->m_data)[i]);
		}
		return;
	}
	else
	{
		for (unsigned int i = 0; i < 4; ++i)
			GetAllLeafObjects(node->m_nodes[i], outputArray);
	}

}




void TContainerQuadTree::ComputeMaxDepth(const TContainerQuadTree* node, unsigned int level, unsigned int& currMax) // FUNCTION: SHH 0x100a4070
{
	if (!node)
		return;
	if (node->m_nodeType == QUADTREE_LEAF)
	{
		if (level > currMax)
			currMax = level;
		return;
	}
	else
	{
		for (unsigned int i = 0; i < 4; ++i)
			ComputeMaxDepth(node->m_nodes[i], level + 1, currMax);
	}

}




void TContainerQuadTree::ComputeMaxLeafObject(const TContainerQuadTree* node, unsigned int& currLeafMax) // FUNCTION: SHH 0x100a40e0
{
	if (!node)
		return;
	if (node->m_nodeType == QUADTREE_LEAF)
	{
		if (node->m_numObjectsManaged > currLeafMax)
			currLeafMax = node->m_numObjectsManaged;
		return;
	}
	else
	{
		for (unsigned int i = 0; i < 4; ++i)
			ComputeMaxLeafObject(node->m_nodes[i], currLeafMax);
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x100a5150 ??_E?$TArray@PAUTQuadTreeDataInterface@@@@UAEPAXI@Z


// FUNCTION: SHH 0x100a49f0 ??0?$TArray@PAUTQuadTreeDataInterface@@@@QAE@XZ
// STUB: SHH 0x100a4a70 ??1?$TArray@PAUTQuadTreeDataInterface@@@@UAE@XZ // The shared TArray destructor emits a different sequence for the buffer cleanup.
// FUNCTION: SHH 0x100a4b60 ?Clear@?$TArray@PAUTQuadTreeDataInterface@@@@QAEXXZ
// FUNCTION: SHH 0x100a4be0 ?OnHeapSwitch@?$TArray@PAUTQuadTreeDataInterface@@@@UAEXXZ
// STUB: SHH 0x100a4c20 ?OnHeapReset@?$TArray@PAUTQuadTreeDataInterface@@@@UAEXXZ // The shared OnHeapReset body emits a different sequence for the buffer cleanup.
// STUB: SHH 0x100a4ce0 ?Add@?$TArray@PAUTQuadTreeDataInterface@@@@QAEHABQAUTQuadTreeDataInterface@@@Z // The shared TArray::Add body stages the appended pointer differently.
// STUB: SHH 0x100a4e40 ?SetAllocLength@?$TArray@PAUTQuadTreeDataInterface@@@@QAEXH@Z // The shared SetAllocLength body differs on the buffer allocation and copy path.
// STUB: SHH 0x100a4ff0 ?Add@?$TArray@PBUTContainerQuadTree@@@@QAEHABQBUTContainerQuadTree@@@Z // The shared TArray::Add body stages the appended pointer differently.
// FUNCTION: SHH 0x100a5190 ?At@?$TArray@PAUTQuadTreeDataInterface@@@@QAEAAPAUTQuadTreeDataInterface@@H@Z
// FUNCTION: SHH 0x100a5280 ?At@?$TArray@PAUTQuadTreeDataInterface@@@@QBEABQAUTQuadTreeDataInterface@@H@Z
// FUNCTION: SHH 0x100a5370 ?Erase@?$TArray@PAUTQuadTreeDataInterface@@@@QAEXPAPAUTQuadTreeDataInterface@@0@Z
// FUNCTION: SHH 0x100a5450 ?Expand@?$TArray@PAUTQuadTreeDataInterface@@@@AAEXH@Z
// STUB: SHH 0x100a54f0 ?Allocate@?$TArray@PAUTQuadTreeDataInterface@@@@CAPAPAUTQuadTreeDataInterface@@H@Z // The shared TArray allocator emits a different allocation expression.
// FUNCTION: SHH 0x100a5540 ?MoveToNewBuffer@?$TArray@PAUTQuadTreeDataInterface@@@@AAEXXZ
// FUNCTION: SHH 0x100a55f0 ?Expand@?$TArray@PBUTContainerQuadTree@@@@AAEXH@Z
// FUNCTION: SHH 0x100a5690 ?MoveToNewBuffer@?$TArray@PBUTContainerQuadTree@@@@AAEXXZ
// STUB: SHH 0x100a5740 ?SetAllocLength@?$TArray@PBUTContainerQuadTree@@@@QAEXH@Z // The shared SetAllocLength body differs on the buffer allocation and copy path.
// STUB: SHH 0x100a58f0 ?Allocate@?$TArray@PBUTContainerQuadTree@@@@CAPAPBUTContainerQuadTree@@H@Z // The shared TArray allocator emits a different allocation expression.
// FUNCTION: SHH 0x100a5940 ?Erase@?$TArray@PBUTContainerQuadTree@@@@QAEXPAPBUTContainerQuadTree@@0@Z
