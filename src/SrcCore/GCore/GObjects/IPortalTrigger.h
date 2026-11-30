#ifndef IPORTALTRIGGER_H
#define IPORTALTRIGGER_H

#include "StdString.h"
#include "StdIDString.hpp"

template <class T> struct TArray;
struct TScriptDef;
struct TSectorPortalEntry {
	// vfptr /* +0x000 */, 1-slot vtable
	bool m_IsEnabled; /* +0x004 */
	int m_SectorIndex; /* +0x008 */
	TString m_PortalName; /* +0x00C */
	TIDString m_PortalNameId; /* +0x010 */
	static TArray<TString> s_dLevelSectorPortalList;
	TSectorPortalEntry(); // iportaltrigger.cpp:19
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, iportaltrigger.cpp:24
	static void ClearLevelSectorPortalList(); // iportaltrigger.cpp:39
	static void AddLevelSectorPortal(const TString& sectorPortalIDString); // iportaltrigger.cpp:46
}; // sizeof 0x1C

#endif
