#ifndef QUADTREESUBDIVISIONSTRATEGY_H
#define QUADTREESUBDIVISIONSTRATEGY_H
#include <exception>
#include "StdDynArray.h"

struct TContainerQuadTree;
struct TQuadTreeDataInterface;

struct QuadTreeSubdivisionStrategy
{
	QuadTreeSubdivisionStrategy() {}
	virtual ~QuadTreeSubdivisionStrategy(); 
	virtual bool SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed,
		const TArray<TQuadTreeDataInterface*>& containedObjects) const = 0;
};

inline QuadTreeSubdivisionStrategy::~QuadTreeSubdivisionStrategy() // FUNCTION: SHH 0x10c9b2a0
{
}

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
