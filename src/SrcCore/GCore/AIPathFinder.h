#ifndef AIPATHFINDER_H
#define AIPATHFINDER_H

#include "StdMathVector.h"
#include "StdDynArray.h"
#include "AITools.h"

struct TString;

struct TNM_PathNode;

struct TAIPathNode
{
	TNM_PathNode* pPathNode; /* +0x000 */
	TVector vUsePos; /* +0x010 */
}; // sizeof 0x20

struct TAIPath
{
	int currentStepIndex; /* +0x000 */
	TArray<TAIPathNode> dPathNodes; /* +0x004 */

	TAIPath() : currentStepIndex(-1) {}
	bool IsComplete() const;
	TAIPathNode* CurrentNode();
	unsigned int GetLength() const;
	TAIPath& operator=(const TAIPath& otherPath);
	void Output();
	TString ToString() const;

	TBezierCurve m_currentSpline; /* +0x030 */
}; // sizeof 0x70

#endif
