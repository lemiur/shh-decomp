#ifndef STDOCTTREE_H
#define STDOCTTREE_H

#include "StdMathBound.h"
#include "StdDynArray.h"

struct TOctTreeObjectAllocator;
struct TOctTreeDataInterface;
struct TOctTreeQueryFilter;

struct TOctTreeNode
{
	friend struct TOctTreeObjectAllocator;

private:
	TOctTreeNode();
public:
	TOctTreeNode(unsigned int depth, const TVector& centerOffset, float worldSize, TOctTreeObjectAllocator* pAllocator);
private:
	static void PostProcessNode(TOctTreeNode* pNode);
	static unsigned int ComputeNumObjectsRootedAtNode(TOctTreeNode* pNode);
	static void CreateAllChildNodes(TOctTreeNode* pNode, TOctTreeObjectAllocator* pAllocator);
	static TOctTreeNode* CreateChild(TOctTreeNode* pNode, unsigned int indxX, unsigned int indxY, unsigned int indxZ, TOctTreeObjectAllocator* pAllocator);
	void ComputeExplicitBoundingVolumes(const TVector& cubeOffset, TOctTreeObjectAllocator* pAllocator);
	static bool GatherNodesRootedAtNode(const TOctTreeNode* pNode, TArray<const TOctTreeNode*>& dNodeArray);
	static bool GatherObjectsRootedAtNode(const TOctTreeNode* pNode, TArray<TOctTreeDataInterface*>& dObjectArray);
	static bool ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count);
public:
	static bool ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter);
private:
	static bool ProcessAllNodesRootedAtNode(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count);
	unsigned int m_depth;
	float m_worldSize;
public:
	TOctTreeNode* m_children[8];
	int m_id;
	unsigned short m_numObjects;
	unsigned char m_clipCoherency;
	unsigned char m_pad;
	unsigned int m_rootedObjects;
	TBoundBox m_cubeBound;
	TBoundSphere m_sphereBound;
	TArray<TOctTreeDataInterface*>* m_dObjects;
	~TOctTreeNode();
	static bool InsertObjectIntoTree(TOctTreeNode* pNode, TOctTreeDataInterface* pObject, TOctTreeObjectAllocator* pAllocator);
	static bool PostProcessTree(TOctTreeNode* pRoot);
	static TOctTreeNode* CreateFromObjectList(const TArray<TOctTreeDataInterface*>& dArray, TOctTreeObjectAllocator* pAllocator);
	static void TightenBounds(TOctTreeNode* pNode);
	static bool GetAllNodes_Filtered(const TOctTreeNode* pNode, const TOctTreeQueryFilter* pFilter, TArray<const TOctTreeNode*>& dNodeArray);
	static bool GetAllObjects_Filtered(const TOctTreeNode* pNode, const TOctTreeQueryFilter* pFilter, TArray<TOctTreeDataInterface*>& dObjectArray);
	static unsigned int GetMaxNumObjectsContainedInSubtree(const TOctTreeNode* pNode);
	static unsigned int GetNodeCount(const TOctTreeNode* pNode);
	static unsigned int GetMaxDepth(const TOctTreeNode* pNode);
	unsigned int Depth() const { return m_depth; }
};

struct TOctTreeObjectAllocator
{
private:
	float m_treeFatness;
public:
	TOctTreeObjectAllocator(float);
	virtual ~TOctTreeObjectAllocator();
	virtual bool ObjectBelongsInChildNode(TOctTreeNode*, TOctTreeDataInterface*) = 0;
	float TreeFatness() const { return m_treeFatness; }
	float LoosenedHalfWidth(TOctTreeNode* pNode) const;
};

struct TOctTreeMaxDepthAllocator : public TOctTreeObjectAllocator
{
private:
	unsigned int m_maxDepth;
public:
	TOctTreeMaxDepthAllocator(float, unsigned int);
	virtual ~TOctTreeMaxDepthAllocator();
	virtual bool ObjectBelongsInChildNode(TOctTreeNode* pNode, TOctTreeDataInterface* pObject);
};

struct TOctTreeDataInterface
{
protected:
	TBoundBox m_octTreeBoundingBox;
public:
	TOctTreeDataInterface();
	TOctTreeDataInterface(const TBoundBox&);
	~TOctTreeDataInterface();
	TBoundBox GetOctTreeBoundingBox() const { return m_octTreeBoundingBox; }
	void SetOctTreeBoundingBox(const TBoundBox&);
};

struct TOctTreeQueryFilter
{
	enum EOctFilterResult
	{
	    ACCEPT_NODE_AND_ALL_CHILDREN = 0,
	    ACCEPT_NODE_TEST_CHILDREN = 1,
	    REJECT_NODE = 2,
	};
	TOctTreeQueryFilter() {}
	virtual ~TOctTreeQueryFilter() {}
	virtual TOctTreeQueryFilter::EOctFilterResult FilterNode(const TOctTreeNode*) const = 0;
	virtual bool ProcessNode(const TOctTreeNode* pNode, TOctTreeQueryFilter::EOctFilterResult filterResult) { return true; }
};

struct TOctTreeSphereIntersectionFilter : public TOctTreeQueryFilter /* +0x0 */
{
private:
	TBoundSphere m_testSphere;
public:
	TOctTreeSphereIntersectionFilter(const TBoundSphere& inpSphere);
	virtual ~TOctTreeSphereIntersectionFilter();
	virtual TOctTreeQueryFilter::EOctFilterResult FilterNode(const TOctTreeNode* inpNode) const;
	void Set(const TBoundSphere& inpSphere);
};

struct TOctTreePointFilter : public TOctTreeQueryFilter /* +0x0 */
{
private:
	TVector m_point;
public:
	TOctTreePointFilter(const TVector& inpPoint);
	virtual ~TOctTreePointFilter();
	virtual TOctTreeQueryFilter::EOctFilterResult FilterNode(const TOctTreeNode* inpNode) const;
	void Set(const TVector& inpPoint);
};

#endif
