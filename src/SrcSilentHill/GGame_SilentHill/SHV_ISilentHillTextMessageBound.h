#ifndef SHV_ISILENTHILLTEXTMESSAGEBOUND_H
#define SHV_ISILENTHILLTEXTMESSAGEBOUND_H

#include "StdDynArray.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"

struct TScriptDef;
struct TTextMessageBoundHull {
	TArray<int> m_dBoundIndices; /* +0x000 */
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:968
}; // sizeof 0x20

struct TTextMessageBoundData {
	TTextMessageBoundData(); // shv_isilenthilltextmessagebound.cpp:47
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:55
	TIDString Tag; /* +0x000 */
	TIDString ColorName; /* +0x00C */
	float TimeToDisplay; /* +0x018 */
	unsigned int Location; /* +0x01C */
	unsigned int Justification; /* +0x020 */
}; // sizeof 0x24

struct TTextMessageBoundHull;
struct TTextMessageBoundSector {
	TArray<TTextMessageBoundHull> m_dHulls; /* +0x000 */
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:963
}; // sizeof 0x20

struct TVector;
struct TBoundInfo {
	float m_BoundRadius; /* +0x000 */
	float m_BoundRadiusSq; /* +0x004 */
	float m_BoundWidth; /* +0x008 */
	float m_BoundHalfWidth; /* +0x00C */
	float m_BoundDepth; /* +0x010 */
	float m_BoundHalfDepth; /* +0x014 */
	float m_BoundHeight; /* +0x018 */
	float m_BoundHalfHeight; /* +0x01C */
	int m_BoundType; /* +0x020 */
	TMatrix4 m_matrix; /* +0x030 */ // check alignment
	bool PointInBound(const TVector& point); // shv_isilenthilltextmessagebound.cpp:1623
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_isilenthilltextmessagebound.cpp:1671
	void Init(); // shv_isilenthilltextmessagebound.cpp:1681
}; // sizeof 0x70

#endif
