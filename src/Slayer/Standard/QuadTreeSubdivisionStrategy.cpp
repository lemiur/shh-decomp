#include "QuadTreeSubdivisionStrategy.h"
#include "StdDynArray.hpp"




















// Sets how many objects a node may hold before it is split.
MaxObjectNumberSubdivision::MaxObjectNumberSubdivision(unsigned int maxNum) // FUNCTION: SHH 0x10c9af20
	: m_maxObjectCount(maxNum)
{
}



// Nothing to release beyond the members.
MaxObjectNumberSubdivision::~MaxObjectNumberSubdivision() // FUNCTION: SHH 0x10c9af50
{
}








// Returns true while the node holds more objects than allowed. There is no limit on the depth of the tree.
bool MaxObjectNumberSubdivision::SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed, const TArray<TQuadTreeDataInterface *>& containedObjects) const // FUNCTION: SHH 0x10c9af70
{
	return static_cast<unsigned int>(containedObjects.Length()) > m_maxObjectCount;
}




// Sets how many levels the tree may have, counting the root. The number must be at least 1.
MaxLevelSubdivision::MaxLevelSubdivision(unsigned int maxLevel) // FUNCTION: SHH 0x10c9afa0
	: m_maxLevel(maxLevel)
{
}



// Nothing to release beyond the members.
MaxLevelSubdivision::~MaxLevelSubdivision() // FUNCTION: SHH 0x10c9afd0
{
}








// Returns true until the last allowed level is reached, however few objects the node holds.
bool MaxLevelSubdivision::SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed, const TArray<TQuadTreeDataInterface *>& containedObjects) const // FUNCTION: SHH 0x10c9aff0
{
	return nodeLevel != m_maxLevel - 1;
}





// Sets both limits: the number of objects per node, and the number of levels counting the root.
MaxObjectOrMaxLevelSubdivision::MaxObjectOrMaxLevelSubdivision(unsigned int maxObject, unsigned int maxLevel) // FUNCTION: SHH 0x10c9b010
	: m_maxObjChecker(maxObject), m_maxLevelChecker(maxLevel)
{
}



// Nothing to release beyond the members.
MaxObjectOrMaxLevelSubdivision::~MaxObjectOrMaxLevelSubdivision() // FUNCTION: SHH 0x10c9b090
{
}







// Returns true if the node holds too many objects and the last allowed level is not reached yet.
bool MaxObjectOrMaxLevelSubdivision::SplitNode(unsigned int nodeLevel, const TContainerQuadTree* pNodeProcessed, const TArray<TQuadTreeDataInterface *>& containedObjects) const // FUNCTION: SHH 0x10c9b100
{
	if ((&m_maxLevelChecker)->SplitNode(nodeLevel, pNodeProcessed, containedObjects))
	{
		return (&m_maxObjChecker)->SplitNode(nodeLevel, pNodeProcessed, containedObjects);
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c9b1e0 ??_GQuadTreeSubdivisionStrategy@@UAEPAXI@Z
// FUNCTION: SHH 0x10c9b220 ??_GMaxObjectNumberSubdivision@@UAEPAXI@Z
// FUNCTION: SHH 0x10c9b260 ??_EMaxLevelSubdivision@@UAEPAXI@Z
// FUNCTION: SHH 0x10c9b2c0 ??_GMaxObjectOrMaxLevelSubdivision@@UAEPAXI@Z
