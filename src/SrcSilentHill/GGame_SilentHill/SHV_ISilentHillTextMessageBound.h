#ifndef SHV_ISILENTHILLTEXTMESSAGEBOUND_H
#define SHV_ISILENTHILLTEXTMESSAGEBOUND_H

#include "StdDynArray.h"
#include "StdIDString.hpp"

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

#endif
