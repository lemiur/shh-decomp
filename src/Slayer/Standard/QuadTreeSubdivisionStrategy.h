#ifndef QUADTREESUBDIVISIONSTRATEGY_H
#define QUADTREESUBDIVISIONSTRATEGY_H
#include <exception>
#include "StdDynArray.h"

struct TContainerQuadTree;
struct TQuadTreeDataInterface;
// Decides, while a quadtree is built, whether a node is split into four children or stays a leaf.
struct QuadTreeSubdivisionStrategy
{
	QuadTreeSubdivisionStrategy() {}
	virtual ~QuadTreeSubdivisionStrategy(); 
	virtual bool SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed,
		const TArray<TQuadTreeDataInterface*>& containedObjects) const = 0;
};
// Nothing to release.
inline QuadTreeSubdivisionStrategy::~QuadTreeSubdivisionStrategy() // FUNCTION: SHH 0x10c9b2a0
{
}
// Splits nodes until none holds more than a given number of objects.
struct MaxObjectNumberSubdivision : public QuadTreeSubdivisionStrategy
{
private:
	unsigned int m_maxObjectCount;

public:
	MaxObjectNumberSubdivision(unsigned int maxNum);
	virtual ~MaxObjectNumberSubdivision();
	virtual bool SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed,
		const TArray<TQuadTreeDataInterface*>& containedObjects) const;
	void Set(unsigned int maxNum) { m_maxObjectCount = maxNum; }
};
// Splits nodes until the tree has a given number of levels.
struct MaxLevelSubdivision : public QuadTreeSubdivisionStrategy
{
private:
	unsigned int m_maxLevel;

public:
	MaxLevelSubdivision(unsigned int maxLevel);
	virtual ~MaxLevelSubdivision();
	virtual bool SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed,
		const TArray<TQuadTreeDataInterface*>& containedObjects) const;
	void Set(unsigned int maxLevel) { m_maxLevel = maxLevel; }
};
// Splits nodes that hold too many objects, but not beyond a given number of levels.
struct MaxObjectOrMaxLevelSubdivision : public QuadTreeSubdivisionStrategy
{
private:
	MaxObjectNumberSubdivision m_maxObjChecker;
	MaxLevelSubdivision m_maxLevelChecker;

public:
	MaxObjectOrMaxLevelSubdivision(unsigned int maxObject, unsigned int maxLevel);
	virtual ~MaxObjectOrMaxLevelSubdivision();
	virtual bool SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed,
		const TArray<TQuadTreeDataInterface*>& containedObjects) const;
	void Set(unsigned int maxObject, unsigned int maxLevel) { m_maxObjChecker.Set(maxObject); m_maxLevelChecker.Set(maxLevel); }
};

#endif
