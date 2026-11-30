#ifndef SHV_ACHIEVEMENTSYSTEM_H
#define SHV_ACHIEVEMENTSYSTEM_H

#include "StdString.h"

struct TXMLPropertyFormatter;
struct TSilentHillAchievementEntry {
	// vfptr /* +0x000 */, 1-slot vtable
	TSilentHillAchievementEntry(); // shv_achievementsystem.cpp:288
	virtual const char* XML_GetInstName() const; // vtbl slot 0, shv_achievementsystem.h:14
	static const char* XML_GetName();
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_achievementsystem.cpp:295
	const char* GetName(); // shv_achievementsystem.h:18
	const char* GetDesc();
	unsigned int GetId() const; // shv_achievementsystem.h:20
	unsigned int GetValue() const;
	TString Name; /* +0x004 */
	TString Desc; /* +0x008 */
	unsigned int Id; /* +0x00C */
	unsigned int Value; /* +0x010 */
}; // sizeof 0x14

#endif
