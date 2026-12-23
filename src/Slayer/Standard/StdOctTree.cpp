#include "StdOctTree.h"
#include "StdDynArray.hpp"
#include <exception>
static int s_nextNodeId;

unsigned int L_IndexMapper(unsigned int xc, unsigned int yc, unsigned int zc);






















// Creates an empty root node with a new id. Its size and bounds are not set.
TOctTreeNode::TOctTreeNode() // FUNCTION: SHH 0x1009ec70
	: m_depth(0), m_id(s_nextNodeId++), m_numObjects(0), m_clipCoherency(0xff), m_rootedObjects(0), m_dObjects(0)
{
	MemSet(m_children, 0, sizeof(m_children));
}








// Creates an empty node around centerOffset. worldSize is the edge length of the root node's cube before the
// tree's fatness is applied; the allocator turns it and the depth into the size of this node.
TOctTreeNode::TOctTreeNode(unsigned int depth, const TVector& centerOffset, float worldSize, TOctTreeObjectAllocator* pAllocator) // FUNCTION: SHH 0x1009eda0
	: m_depth(depth), m_worldSize(worldSize), m_id(s_nextNodeId++), m_numObjects(0), m_clipCoherency(0xff), m_rootedObjects(0), m_dObjects(0)
{
	MemSet(m_children, 0, sizeof(m_children));
	ComputeExplicitBoundingVolumes(centerOffset, pAllocator);
}

// Deletes all child nodes. The object pointer array of the node is not freed, and the objects belong to someone
// else.
TOctTreeNode::~TOctTreeNode() // FUNCTION: SHH 0x1009eef0
{
	for (unsigned int i = 0; i < 8; ++i)
	{
		delete m_children[i];
		m_children[i] = 0; } }






// Returns the index (0 to 7) of the child in the lower (0) or upper (1) half along X, Y and Z. Any other
// argument gives 0.
unsigned int L_IndexMapper(unsigned int xc, unsigned int yc, unsigned int zc) // FUNCTION: SHH 0x1009ef70
{
	struct IndexMap { unsigned int x, y, z; };
	IndexMap mapTbl[8] = { {0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {1, 1, 0}, {0, 0, 1}, {1, 0, 1}, {0, 1, 1}, {1, 1, 1} };
	for (unsigned int i = 0; i < 8; ++i)
		if (mapTbl[i].x == xc && mapTbl[i].y == yc && mapTbl[i].z == zc)
			return i;
	return 0;
}







// Returns the child node in the lower (0) or upper (1) half along each axis, and creates it if it does not
// exist yet.
TOctTreeNode* TOctTreeNode::CreateChild(TOctTreeNode* pNode, unsigned int indxX, unsigned int indxY, unsigned int indxZ, TOctTreeObjectAllocator* pAllocator) // FUNCTION: SHH 0x1009f070
{
	float offset = pNode->m_worldSize / (float)(2 << pNode->m_depth) / 2.0;
	TVector center = pNode->m_cubeBound.GetCenter();
	center.x += indxX == 0 ? -offset : offset;
	center.y += indxY == 0 ? -offset : offset;
	center.z += indxZ == 0 ? -offset : offset;

	float halfWidth = pAllocator->LoosenedHalfWidth(pNode) / 2.0;
	TVector halfExtent(halfWidth, halfWidth, halfWidth);
	TBoundBox box(center - halfExtent, center + halfExtent);
	unsigned int index = L_IndexMapper(indxX, indxY, indxZ);
	if (!pNode->m_children[index])
		pNode->m_children[index] = new TOctTreeNode(pNode->m_depth + 1, box.GetCenter(), pNode->m_worldSize, pAllocator);
	return pNode->m_children[index];
}








// Creates all eight child nodes; those that exist are kept.
void TOctTreeNode::CreateAllChildNodes(TOctTreeNode* pNode, TOctTreeObjectAllocator* pAllocator) // FUNCTION: SHH 0x1009f420
{
	for (unsigned int indxX = 0; indxX < 2; ++indxX)
	{
		for (unsigned int indxY = 0; indxY < 2; ++indxY)
		{
			for (unsigned int indxZ = 0; indxZ < 2; ++indxZ)
				CreateChild(pNode, indxX, indxY, indxZ, pAllocator);
		}
	}
}


// Sets the box and the sphere of the node to its nominal size, enlarged by the tree's fatness, around the given
// center.
void TOctTreeNode::ComputeExplicitBoundingVolumes(const TVector& cubeOffset, TOctTreeObjectAllocator* pAllocator) // FUNCTION: SHH 0x1009f4a0
{
	float halfWidth = pAllocator->LoosenedHalfWidth(this);
	TVector extent(halfWidth, halfWidth, halfWidth);
	m_cubeBound.m_vMin = cubeOffset - extent;
	m_cubeBound.m_vMax = cubeOffset + extent;
	m_cubeBound.ToSphere(m_sphereBound);
}


// Stores an object in the smallest node that the allocator allows and whose enlarged box contains the whole
// object. An object that fits in no child stays at this node. Creates child nodes on the way. Always returns
// true.
bool TOctTreeNode::InsertObjectIntoTree(TOctTreeNode* pNode, TOctTreeDataInterface* pObject, TOctTreeObjectAllocator* pAllocator) // FUNCTION: SHH 0x1009f5c0
{
	if (pAllocator->ObjectBelongsInChildNode(pNode, pObject))
	{
		TBoundBox objectBB = pObject->GetOctTreeBoundingBox();
		TVector center = objectBB.GetCenter();
		CreateAllChildNodes(pNode, pAllocator);
		unsigned int indxX = center.x <= pNode->m_cubeBound.GetCenter().x ? 0 : 1;
		unsigned int indxY = center.y <= pNode->m_cubeBound.GetCenter().y ? 0 : 1;
		unsigned int indxZ = center.z <= pNode->m_cubeBound.GetCenter().z ? 0 : 1;
		TOctTreeNode* pChild = CreateChild(pNode, indxX, indxY, indxZ, pAllocator);
		if (pChild->m_cubeBound.Contains(objectBB, 0.0f))
		{
			unsigned int index = L_IndexMapper(indxX, indxY, indxZ);
			return InsertObjectIntoTree(pNode->m_children[index], pObject, pAllocator);
		}
	}
	if (!pNode->m_dObjects)
	{
		pNode->m_dObjects = new TArray<TOctTreeDataInterface*>;
		pNode->m_dObjects->SetAllocLength(30);
	}
	pNode->m_dObjects->Add(pObject);
	pNode->m_numObjects = (unsigned short)pNode->m_dObjects->Length();
	pNode->m_rootedObjects = pNode->m_numObjects;
	return true;
}















// Builds a tree that holds all given objects, removes the empty branches and shrinks the bounds to fit. The
// caller must delete the returned root; the objects themselves are only referenced.
TOctTreeNode* TOctTreeNode::CreateFromObjectList(const TArray<TOctTreeDataInterface*>& dArray, TOctTreeObjectAllocator* pAllocator) // FUNCTION: SHH 0x1009f860
{
	TBoundBox box;
	for (unsigned int i = 0; i < (unsigned int)dArray.Length(); ++i)
		box = box + dArray[i]->GetOctTreeBoundingBox();
	TOctTreeNode* pRoot = new TOctTreeNode(0, box.GetCenter(), box.GetMaxRadius(), pAllocator);
	for (unsigned int i = 0; i < (unsigned int)dArray.Length(); ++i)
	{
		if (!InsertObjectIntoTree(pRoot, dArray[i], pAllocator))
		{
			delete pRoot;
			return 0;
		}
	}
	PostProcessTree(pRoot);
	TightenBounds(pRoot);
	return pRoot;
}





// Counts the objects in each branch and deletes the branches without any. Returns false, and deletes nothing,
// if the whole tree is empty.
bool TOctTreeNode::PostProcessTree(TOctTreeNode* pRoot) // FUNCTION: SHH 0x1009fbd0
{
	ComputeNumObjectsRootedAtNode(pRoot);
	if (!pRoot->m_rootedObjects)
		return false;
	PostProcessNode(pRoot);
	return true;
}









// Shrinks the box and the sphere of every node to what its own objects and its children need.
void TOctTreeNode::TightenBounds(TOctTreeNode* pNode) // FUNCTION: SHH 0x1009fc00
{
	TBoundBox thisNodeBound;
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
		{
			TightenBounds(pNode->m_children[i]);
			thisNodeBound = thisNodeBound + pNode->m_children[i]->m_cubeBound;
		}
	}
	if (pNode->m_dObjects)
	{
		for (unsigned int i = 0; i < (unsigned int)pNode->m_dObjects->Length(); ++i)
			thisNodeBound = thisNodeBound + (*pNode->m_dObjects)[i]->GetOctTreeBoundingBox();
	}
	pNode->m_cubeBound = thisNodeBound;
	pNode->m_cubeBound.ToSphere(pNode->m_sphereBound);
}






// Deletes every branch below this node that contains no objects. The counts must be up to date.
void TOctTreeNode::PostProcessNode(TOctTreeNode* pNode) // FUNCTION: SHH 0x1009fe80
{
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
		{
			if (pNode->m_children[i]->m_rootedObjects == 0)
			{
				delete pNode->m_children[i];
				pNode->m_children[i] = 0;
			}
			else
				PostProcessNode(pNode->m_children[i]);
		}
	}
}



// Counts the objects at this node and below, and stores the number in every node on the way.
unsigned int TOctTreeNode::ComputeNumObjectsRootedAtNode(TOctTreeNode* pNode) // FUNCTION: SHH 0x1009ff40
{
	unsigned int count = pNode->m_numObjects;
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
			count += ComputeNumObjectsRootedAtNode(pNode->m_children[i]);
	}
	pNode->m_rootedObjects = count;
	return count;
}





// Adds this node and all nodes below it to the array, except those without objects of their own. Returns true
// if the array is not empty.
bool TOctTreeNode::GatherNodesRootedAtNode(const TOctTreeNode* pNode, TArray<const TOctTreeNode*>& dNodeArray) // FUNCTION: SHH 0x1009ffa0
{
	if (pNode->m_dObjects && pNode->m_dObjects->Length() > 0)
		dNodeArray.Add(pNode);
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
			GatherNodesRootedAtNode(pNode->m_children[i], dNodeArray);
	}
	return dNodeArray.Length() > 0;
}





// Adds all objects at this node and below to the array. Returns true if the array is not empty.
bool TOctTreeNode::GatherObjectsRootedAtNode(const TOctTreeNode* pNode, TArray<TOctTreeDataInterface*>& dObjectArray) // FUNCTION: SHH 0x100a0030
{
	if (pNode->m_dObjects && pNode->m_dObjects->Length() > 0)
		dObjectArray.Add(*pNode->m_dObjects);
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
			GatherObjectsRootedAtNode(pNode->m_children[i], dObjectArray);
	}
	return dObjectArray.Length() > 0;
}







// Passes this node and all nodes below it to the filter's ProcessNode(), without testing them first. count goes
// up for each node that returns true. Returns true if count is above 0.
bool TOctTreeNode::ProcessAllNodesRootedAtNode(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count) // FUNCTION: SHH 0x100a00c0
{
	if (!pNode)
		return count > 0;
	if (pFilter->ProcessNode(pNode, TOctTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN))
		++count;
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
			ProcessAllNodesRootedAtNode(pNode->m_children[i], pFilter, count);
	}
	return count > 0;
}





// Collects the nodes that the filter accepts and that hold objects. A rejected node is skipped with everything
// below it; the filter can also accept a whole branch at once. Returns true if the array is not empty.
bool TOctTreeNode::GetAllNodes_Filtered(const TOctTreeNode* pNode, const TOctTreeQueryFilter* pFilter, TArray<const TOctTreeNode*>& dNodeArray) // FUNCTION: SHH 0x100a0150
{
	if (!pNode)
		return dNodeArray.Length() > 0;
	TOctTreeQueryFilter::EOctFilterResult filterResult = pFilter->FilterNode(pNode);
	switch (filterResult)
	{
	case TOctTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN:
		if (pNode->m_dObjects && pNode->m_dObjects->Length() > 0)
			dNodeArray.Add(pNode);
		for (unsigned int i = 0; i < 8; ++i)
		{
			if (pNode->m_children[i])
				GetAllNodes_Filtered(pNode->m_children[i], pFilter, dNodeArray);
		}
		break;
	case TOctTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN:
		GatherNodesRootedAtNode(pNode, dNodeArray);
		break;
	}
	return dNodeArray.Length() > 0;
}














// Collects the objects of all nodes that the filter accepts. Only the bounds of the nodes are tested, not those
// of the objects, so the result can contain objects outside the searched area. Returns true if the array is not
// empty.
bool TOctTreeNode::GetAllObjects_Filtered(const TOctTreeNode* pNode, const TOctTreeQueryFilter* pFilter, TArray<TOctTreeDataInterface*>& dObjectArray) // FUNCTION: SHH 0x100a0230
{
	if (!pNode)
		return dObjectArray.Length() > 0;
	TOctTreeQueryFilter::EOctFilterResult filterResult = pFilter->FilterNode(pNode);
	switch (filterResult)
	{
	case TOctTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN:
		if (pNode->m_dObjects && pNode->m_dObjects->Length() > 0)
			dObjectArray.Add(*pNode->m_dObjects);
		for (unsigned int i = 0; i < 8; ++i)
		{
			if (pNode->m_children[i])
				GetAllObjects_Filtered(pNode->m_children[i], pFilter, dObjectArray);
		}
		break;
	case TOctTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN:
		GatherObjectsRootedAtNode(pNode, dObjectArray);
		break;
	}
	return dObjectArray.Length() > 0;
}

















// Passes every node that the filter accepts to the filter's ProcessNode(). Returns true if at least one of
// these calls returned true.
bool TOctTreeNode::ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter) // FUNCTION: SHH 0x100a0310
{
	unsigned int count = 0;
	return ProcessNodes(pNode, pFilter, count); }
// Recursive part of the function above; count is the number of calls that returned true so far.
bool TOctTreeNode::ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count) // FUNCTION: SHH 0x100a0340
{
	if (!pNode)
		return count > 0;
	TOctTreeQueryFilter::EOctFilterResult filterResult = pFilter->FilterNode(pNode);
	switch (filterResult)
	{
	case TOctTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN:
		if (pFilter->ProcessNode(pNode, TOctTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN))
			++count;
		for (unsigned int i = 0; i < 8; ++i)
		{
			if (pNode->m_children[i])
				ProcessNodes(pNode->m_children[i], pFilter, count);
		}
		break;
	case TOctTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN:
		return ProcessAllNodesRootedAtNode(pNode, pFilter, count);
	}
	return count > 0;
}













// Returns the largest number of objects held by any single node at or below this one.
unsigned int TOctTreeNode::GetMaxNumObjectsContainedInSubtree(const TOctTreeNode* pNode) // FUNCTION: SHH 0x100a0420
{
	unsigned int count = 0;
	if (pNode->m_numObjects > count)
		count = pNode->m_numObjects;
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
		{
			unsigned int numObjects = GetMaxNumObjectsContainedInSubtree(pNode->m_children[i]);
			if (numObjects > count)
				count = numObjects;
		}
	}
	return count;
}





// Returns the number of nodes in this branch, including this node.
unsigned int TOctTreeNode::GetNodeCount(const TOctTreeNode* pNode) // FUNCTION: SHH 0x100a04a0
{
	unsigned int count = 1;
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
			count += GetNodeCount(pNode->m_children[i]);
	}
	return count;
}




// Returns the depth of the deepest node in this branch. The root of the tree has depth 0.
unsigned int TOctTreeNode::GetMaxDepth(const TOctTreeNode* pNode) // FUNCTION: SHH 0x100a0500
{
	unsigned int subtreeDepth;
	unsigned int maxDepth = pNode->Depth();
	subtreeDepth = 0;
	for (unsigned int i = 0; i < 8; ++i)
	{
		if (pNode->m_children[i])
		{
			subtreeDepth = GetMaxDepth(pNode->m_children[i]);
			if (subtreeDepth > maxDepth)
				maxDepth = subtreeDepth;
		}
	}
	return maxDepth;
}





// Returns half the edge length of the node's box: the nominal size at its depth, multiplied by the tree's
// fatness, so that neighbouring boxes can overlap.
float TOctTreeObjectAllocator::LoosenedHalfWidth(TOctTreeNode* pNode) const // FUNCTION: SHH 0x100a0570
{
	return m_treeFatness * pNode->m_worldSize / (2 << pNode->m_depth);
}





// Allows children until the tree has m_maxDepth levels. The size of the object plays no part here.
bool TOctTreeMaxDepthAllocator::ObjectBelongsInChildNode(TOctTreeNode* pNode, TOctTreeDataInterface* pObject) // FUNCTION: SHH 0x100a05b0
{
	return pNode->Depth() + 1 < m_maxDepth; }



// Creates a filter that accepts the nodes whose bounding sphere overlaps the given sphere.
TOctTreeSphereIntersectionFilter::TOctTreeSphereIntersectionFilter(const TBoundSphere& inpSphere) { Set(inpSphere); } // FUNCTION: SHH 0x100a05e0
TOctTreeSphereIntersectionFilter::~TOctTreeSphereIntersectionFilter() {} // FUNCTION: SHH 0x100a0690
// Changes the sphere to search with.
void TOctTreeSphereIntersectionFilter::Set(const TBoundSphere& inpSphere) // FUNCTION: SHH 0x100a06b0
{
	m_testSphere = inpSphere;
}




// Accepts a node, but not yet its children, if its bounding sphere overlaps the search sphere. Rejects null.
TOctTreeQueryFilter::EOctFilterResult TOctTreeSphereIntersectionFilter::FilterNode(const TOctTreeNode* inpNode) const // FUNCTION: SHH 0x100a0700
{
	if (!inpNode)
		return REJECT_NODE;
	float distanceSquared = (inpNode->m_sphereBound.m_center - m_testSphere.m_center).LengthSquared();
	float combinedRadius = inpNode->m_sphereBound.m_radius + m_testSphere.m_radius;
	combinedRadius *= combinedRadius;
	return distanceSquared < combinedRadius ? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;
}





// Creates a filter that accepts the nodes whose bounding sphere contains the given point.
TOctTreePointFilter::TOctTreePointFilter(const TVector& inpPoint) { Set(inpPoint); } // FUNCTION: SHH 0x100a07a0
TOctTreePointFilter::~TOctTreePointFilter() {} // FUNCTION: SHH 0x100a0800
void TOctTreePointFilter::Set(const TVector& inpPoint) { m_point = inpPoint; } // FUNCTION: SHH 0x100a0820





// Accepts a node, but not yet its children, if its bounding sphere contains the point. Rejects null.
TOctTreeQueryFilter::EOctFilterResult TOctTreePointFilter::FilterNode(const TOctTreeNode* inpNode) const // FUNCTION: SHH 0x100a0850
{
	if (!inpNode)
		return REJECT_NODE;
	float distSquared = (inpNode->m_sphereBound.m_center - m_point).LengthSquared();
	return distSquared < inpNode->m_sphereBound.m_radius * inpNode->m_sphereBound.m_radius
		? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;
}




















// FUNCTION: SHH 0x100a1140 ?GetMaxRadius@TBoundBox@@QBEMXZ // The two maximum comparisons use different temporary slots and branch joins.
// FUNCTION: SHH 0x100a1240 ??1TOctTreeQueryFilter@@UAE@XZ
// FUNCTION: SHH 0x100a1260 ?ProcessNode@TOctTreeQueryFilter@@UAE_NPBUTOctTreeNode@@W4EOctFilterResult@1@@Z
// FUNCTION: SHH 0x100a1280 ??_GTOctTreeQueryFilter@@UAEPAXI@Z
// FUNCTION: SHH 0x100a12c0 ??_GTOctTreeSphereIntersectionFilter@@UAEPAXI@Z
// FUNCTION: SHH 0x100a1300 ??_ETOctTreePointFilter@@UAEPAXI@Z
// FUNCTION: SHH 0x100a1340 ??0?$TArray@PAUTOctTreeDataInterface@@@@QAE@XZ
// FUNCTION: SHH 0x100a13c0 ?OnHeapSwitch@?$TArray@PAUTOctTreeDataInterface@@@@UAEXXZ
// FUNCTION: SHH 0x100a1400 ?OnHeapReset@?$TArray@PAUTOctTreeDataInterface@@@@UAEXXZ
// FUNCTION: SHH 0x100a14c0 ?Add@?$TArray@PAUTOctTreeDataInterface@@@@QAEXABU1@@Z // The shared array append has a different range-copy schedule.
// FUNCTION: SHH 0x100a1550 ?Add@?$TArray@PAUTOctTreeDataInterface@@@@QAEHABQAUTOctTreeDataInterface@@@Z
// FUNCTION: SHH 0x100a16b0 ?SetAllocLength@?$TArray@PAUTOctTreeDataInterface@@@@QAEXH@Z
// FUNCTION: SHH 0x100a1860 ?Add@?$TArray@PBUTOctTreeNode@@@@QAEHABQBUTOctTreeNode@@@Z
// FUNCTION: SHH 0x100a19c0 ??_G?$TArray@PAUTOctTreeDataInterface@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100a1a00 ??1?$TArray@PAUTOctTreeDataInterface@@@@UAE@XZ
// FUNCTION: SHH 0x100a1af0 ?At@?$TArray@PAUTOctTreeDataInterface@@@@QAEAAPAUTOctTreeDataInterface@@H@Z
// FUNCTION: SHH 0x100a1be0 ?At@?$TArray@PAUTOctTreeDataInterface@@@@QBEABQAUTOctTreeDataInterface@@H@Z
// FUNCTION: SHH 0x100a1cd0 ?Erase@?$TArray@PAUTOctTreeDataInterface@@@@QAEXPAPAUTOctTreeDataInterface@@0@Z
// FUNCTION: SHH 0x100a1db0 ?Expand@?$TArray@PAUTOctTreeDataInterface@@@@AAEXH@Z
// FUNCTION: SHH 0x100a1e50 ?Allocate@?$TArray@PAUTOctTreeDataInterface@@@@CAPAPAUTOctTreeDataInterface@@H@Z
// FUNCTION: SHH 0x100a1ea0 ?MoveToNewBuffer@?$TArray@PAUTOctTreeDataInterface@@@@AAEXXZ
// FUNCTION: SHH 0x100a1f50 ??$Add@PBQAUTOctTreeDataInterface@@@?$TArray@PAUTOctTreeDataInterface@@@@QAEXPBQAUTOctTreeDataInterface@@0@Z
// FUNCTION: SHH 0x100a1f90 ?Expand@?$TArray@PBUTOctTreeNode@@@@AAEXH@Z
// FUNCTION: SHH 0x100a2030 ?MoveToNewBuffer@?$TArray@PBUTOctTreeNode@@@@AAEXXZ
// FUNCTION: SHH 0x100a20e0 ?SetAllocLength@?$TArray@PBUTOctTreeNode@@@@QAEXH@Z
// FUNCTION: SHH 0x100a2290 ?Allocate@?$TArray@PBUTOctTreeNode@@@@CAPAPBUTOctTreeNode@@H@Z
// FUNCTION: SHH 0x100a22e0 ?Erase@?$TArray@PBUTOctTreeNode@@@@QAEXPAPBUTOctTreeNode@@0@Z
