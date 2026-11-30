#ifndef SHV_IXBOXPRESENCE_H
#define SHV_IXBOXPRESENCE_H

#include "StdString.h"

struct TXMLPropertyFormatter;
struct TSilentHillRP_Mode {
	// vfptr /* +0x000 */, 1-slot vtable
	TSilentHillRP_Mode(); // shv_ixboxpresence.cpp:274
	virtual const char* XML_GetInstName() const; // vtbl slot 0, shv_ixboxpresence.h:34
	static const char* XML_GetName();
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_ixboxpresence.cpp:281
	const char* GetName(); // shv_ixboxpresence.h:38
	unsigned int GetId() const; // shv_ixboxpresence.h:39
	void Set(); // shv_ixboxpresence.cpp:289
	TString m_Name; /* +0x004 */
	unsigned int m_Id; /* +0x008 */
}; // sizeof 0xC

struct TSilentHillRP_LocationEntry {
	// vfptr /* +0x000 */, 1-slot vtable
	TSilentHillRP_LocationEntry(); // shv_ixboxpresence.cpp:304
	virtual const char* XML_GetInstName() const; // vtbl slot 0, shv_ixboxpresence.h:16
	static const char* XML_GetName();
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_ixboxpresence.cpp:311
	const char* GetName(); // shv_ixboxpresence.h:20
	unsigned int GetId() const; // shv_ixboxpresence.h:21
	void Set(bool bNightmare); // shv_ixboxpresence.cpp:319
	TString m_Name; /* +0x004 */
	unsigned int m_Id; /* +0x008 */
}; // sizeof 0xC

#endif
