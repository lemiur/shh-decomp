#ifndef SCRIPTBIND_H
#define SCRIPTBIND_H

#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "StdString.h"

struct TString;
struct TXMLPropertyFormatter;
struct TInteractiveMeshScriptBind {
	TIDString m_idsSequenceName; /* +0x000 */
	TArray<TString> m_dBindName; /* +0x00C */
	TInteractiveMeshScriptBind(); // scriptbind.cpp:621
	void XML_Serialize(TXMLPropertyFormatter& f); // scriptbind.cpp:626
}; // sizeof 0x2C

struct TScriptBind {
	TString m_strBindName; /* +0x000 */
	TString m_strBindType; /* +0x004 */
	TString m_strBindString; /* +0x008 */
	bool m_bExclude; /* +0x00C */
	bool m_bLoadSequence; /* +0x00D */
	int m_lType; /* +0x010 */
	TScriptBind(); // scriptbind.cpp:21
	void XML_Serialize(TXMLPropertyFormatter& formatter); // scriptbind.cpp:29
}; // sizeof 0x14

struct TAnimBind {
	TIDString m_idsAnimName; /* +0x000 */
	int m_refCount; /* +0x00C */
	TAnimBind(); // scriptbind.cpp:236
}; // sizeof 0x10

#endif
