#ifndef IBREAKABLE_H
#define IBREAKABLE_H

#include "../IInstancePtr.hpp"
#include "StdString.h"

struct TScriptDef;
struct IObject;
struct TBreakableInclusionItem {
	void Prop_Serialize(TScriptDef* pScriptDef); // ibreakable.cpp:32
	bool Compare(IInstancePtr<IObject>); // ibreakable.cpp:40
	IInstancePtr<IObject> m_pObject; /* +0x000 */
	TString m_weaponFileName; /* +0x004 */
}; // sizeof 0x8

#endif
