#ifndef QUADTREEQUERYFILTER_H
#define QUADTREEQUERYFILTER_H

#include "StdMathBound.h"

struct TContainerQuadTree;

struct QuadTreeQueryFilter
{
	enum FilterResult
	{
		ACCEPT_NODE_AND_ALL_CHILDREN,
		ACCEPT_NODE_TEST_CHILDREN,
		REJECT_NODE
	};

	QuadTreeQueryFilter() {}
	virtual ~QuadTreeQueryFilter() {}
	virtual FilterResult FilterNode(const TContainerQuadTree* inpNode) const = 0;
};

struct SphereIntersectingBoundingSphere_Handler : public QuadTreeQueryFilter
{
private:
	TBoundSphere m_testSphere;

public:
	SphereIntersectingBoundingSphere_Handler(const TBoundSphere& inpSphere);
	virtual ~SphereIntersectingBoundingSphere_Handler();
	virtual FilterResult FilterNode(const TContainerQuadTree* inpNode) const;
	void Set(const TBoundSphere& inpSphere) { m_testSphere = inpSphere; }
};

struct CircleIntersectingBoundingSphere_Handler : public QuadTreeQueryFilter
{
private:
	TBoundSphere m_testCircle;

public:
	CircleIntersectingBoundingSphere_Handler(const TBoundSphere& inpCircle);
	virtual ~CircleIntersectingBoundingSphere_Handler();
	virtual FilterResult FilterNode(const TContainerQuadTree* inpNode) const;
	void Set(const TBoundSphere& inpCircle) { m_testCircle = inpCircle; }
};

struct PointInsideBoundingSphere_Handler : public QuadTreeQueryFilter
{
	TVector m_point;

	PointInsideBoundingSphere_Handler(const TVector& point);
	virtual ~PointInsideBoundingSphere_Handler();
	virtual FilterResult FilterNode(const TContainerQuadTree* inpNode) const;
	void Set(const TVector& point) { m_point = point; }
};

#endif
