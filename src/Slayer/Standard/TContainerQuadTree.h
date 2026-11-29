#ifndef TCONTAINERQUADTREE_H
#define TCONTAINERQUADTREE_H

#include "StdMathBound.h"

template <class T> struct TArray;
struct TQuadTreeDataInterface;
struct QuadTreeSubdivisionStrategy;
struct QuadTreeQueryFilter;

struct TQuadTreeDataInterface
{
private:
	friend struct TContainerQuadTree;
	bool m_bManaged;

public:
	virtual TVector GetWorldPosition() const = 0;
	virtual float GetObjectRadiusBound() const = 0;
	TQuadTreeDataInterface();
	virtual ~TQuadTreeDataInterface();
};

struct TContainerQuadTree
{
	enum NodeType
	{
		QUADTREE_NOT_INIT,
		QUADTREE_ROOT,
		QUADTREE_NODE,
		QUADTREE_LEAF
	};

private:
	TContainerQuadTree* m_nodes[4];
	TArray<TQuadTreeDataInterface*>* m_data;
	NodeType m_nodeType;
	TBoundSphere m_boundingSphere;
	TBoundSphere m_boundingCircle;
	TBoundBox m_boundingBox;
	TBoundBox m_tempBoundingBox;
	unsigned int m_numObjectsManaged;
	unsigned int m_maxDepth;
	unsigned int m_maxObjectsAtLeaf;

	TContainerQuadTree();
	unsigned int CreateNode(unsigned int level, const TArray<TQuadTreeDataInterface*>& dArray, const QuadTreeSubdivisionStrategy* pDivisionStrategy);
	void ClearNode();
	static void RemoveEmptyNodes(TContainerQuadTree* node);
	static void CalculateNodeObjects(TContainerQuadTree* node);
	static void RecalculateNodesBBox(TContainerQuadTree* node);
	static void ComputeLeafBound(TContainerQuadTree* node);
	static void GetAllLeafNodes(const TContainerQuadTree* node, TArray<const TContainerQuadTree*>& outputArray);
	static void GetAllLeafObjects(const TContainerQuadTree* node, TArray<TQuadTreeDataInterface*>& outputArray);
	static void ComputeMaxDepth(const TContainerQuadTree* node, unsigned int level, unsigned int& currMax);
	static void ComputeMaxLeafObject(const TContainerQuadTree* node, unsigned int& currLeafMax);

public:
	~TContainerQuadTree();
	TArray<TQuadTreeDataInterface*>* GetDataObjects() const;
	const TBoundBox* GetBoundingBox() const;
	const TBoundSphere* GetBoundingSphere() const { return &m_boundingSphere; }
	const TBoundSphere* GetBoundingCircle() const { return &m_boundingCircle; }
	unsigned int GetNumObjectsManaged() const;
	TContainerQuadTree* GetChildNode(unsigned short) const;
	NodeType GetNodeType() const;
	static TContainerQuadTree* CreateFromObjectList(const TArray<TQuadTreeDataInterface*>& dArray, const QuadTreeSubdivisionStrategy* pDivisionStrategy);
	static bool GetAllNodes_Filtered(const TContainerQuadTree* node, const QuadTreeQueryFilter* pFilter, TArray<const TContainerQuadTree*>& outputArray);
	static const TContainerQuadTree* GetFirstNode_Filtered(const TContainerQuadTree* node, const QuadTreeQueryFilter* pFilter);
	static bool GetAllObjects_Filtered(const TContainerQuadTree* node, const QuadTreeQueryFilter* pFilter, TArray<TQuadTreeDataInterface*>& outputArray);
};

#endif
