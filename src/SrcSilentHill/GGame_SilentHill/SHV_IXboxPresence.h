#ifndef SHV_IXBOXPRESENCE_H
#define SHV_IXBOXPRESENCE_H

#include "StdString.h"
#include "StdDynArray.h"
#include "../../SrcCore/GCore/GObjects/IEntity.h"

struct TXMLPropertyFormatter;
struct TArchive;
struct TInstRenderData;

struct TSilentHillRP_Mode {
	// vfptr /* +0x000 */, 1-slot vtable
	TSilentHillRP_Mode(); // shv_ixboxpresence.cpp:274
	virtual const char* XML_GetInstName() const { return "Entry"; } // FUNCTION: SHH 0x10e458a0 // vtbl slot 0, shv_ixboxpresence.h:34
	static const char* XML_GetName();
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_ixboxpresence.cpp:281
	const char* GetName() { return *m_Name; } // shv_ixboxpresence.h:38
	unsigned int GetId() const { return m_Id; } // shv_ixboxpresence.h:39
	void Set(); // shv_ixboxpresence.cpp:289
	TString m_Name; /* +0x004 */
	unsigned int m_Id; /* +0x008 */
}; // sizeof 0xC

struct TSilentHillRP_LocationEntry {
	// vfptr /* +0x000 */, 1-slot vtable
	TSilentHillRP_LocationEntry(); // shv_ixboxpresence.cpp:304
	virtual const char* XML_GetInstName() const { return "Entry"; } // FUNCTION: SHH 0x10e458c0 // vtbl slot 0, shv_ixboxpresence.h:16
	static const char* XML_GetName();
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_ixboxpresence.cpp:311
	const char* GetName() { return *m_Name; } // shv_ixboxpresence.h:20
	unsigned int GetId() const { return m_Id; } // shv_ixboxpresence.h:21
	void Set(bool bNightmare); // shv_ixboxpresence.cpp:319
	TString m_Name; /* +0x004 */
	unsigned int m_Id; /* +0x008 */
}; // sizeof 0xC

struct TSilentHillRichPresenceDatabase {
	TSilentHillRichPresenceDatabase(); // shv_ixboxpresence.cpp:335
	virtual const char* XML_GetInstName() const { return "RichPresence"; } // FUNCTION: SHH 0x10e458e0 // vtbl slot 0, shv_ixboxpresence.h:52
	static const char* XML_GetName();
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_ixboxpresence.cpp:344
	void Set(unsigned int modeId, unsigned int locationId, bool bNightmare); // shv_ixboxpresence.cpp:381
	bool VerifyPresence(unsigned int modeId); // shv_ixboxpresence.cpp:353
	bool VerifyLocation(unsigned int locationId); // shv_ixboxpresence.cpp:367
	void SlayEd_GetNameList(TArray<char const *>& dEntryNameList); // shv_ixboxpresence.cpp:417
	void SlayEd_GetLocationList(TArray<char const *>& dEntryNameList); // shv_ixboxpresence.cpp:429
	bool HasLocations() { return m_dLocation.Length() > 0; } // shv_ixboxpresence.h:63
private:
	void SetMode(unsigned int);
	void SetLocation(unsigned int);
	TArray<TSilentHillRP_LocationEntry> m_dLocation; /* +0x004 */
	TArray<TSilentHillRP_Mode> m_dMode; /* +0x024 */
}; // sizeof 0x44

struct ISilentHillRichPresence : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillRichPresence, IEntity, true)
	ISilentHillRichPresence(); // shv_ixboxpresence.cpp:32
	virtual ~ISilentHillRichPresence(); // override, shv_ixboxpresence.cpp:39
	virtual void PreCache(); // override, shv_ixboxpresence.cpp:46
	virtual bool Init(); // override, shv_ixboxpresence.cpp:65
	virtual void Prop_Serialize(); // override, shv_ixboxpresence.cpp:78
	virtual void Serialize(TArchive& aArchive); // override, shv_ixboxpresence.cpp:103
	virtual void Trigger(); // override, shv_ixboxpresence.cpp:254
	virtual void CleanupSingleton(); // override, shv_ixboxpresence.cpp:160
	static void LoadIfNeeded(); // shv_ixboxpresence.cpp:126
	static bool VerifyPresence(unsigned int nPresenceId); // shv_ixboxpresence.cpp:135
	static bool VerifyLocation(unsigned int nLocationId); // shv_ixboxpresence.cpp:149
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // shv_ixboxpresence.cpp:243
private:
	unsigned int m_RichPresenceId; /* +0x220 */
	unsigned int m_LocationId; /* +0x224 */
	unsigned int m_EnemyId; /* +0x228 */
	bool m_bNightmare; /* +0x22C */
protected:
	static void LoadXMLFile(); // shv_ixboxpresence.cpp:173
	static void SlayEd_GetNameList(TArray<char const *>& dEntryNameList); // shv_ixboxpresence.cpp:197
	static void SlayEd_GetLocationList(TArray<char const *>& dEntryNameList); // shv_ixboxpresence.cpp:220
private:
	static TSilentHillRichPresenceDatabase m_Database;
	static TArray<char const *> m_dRichPresenceList;
	static TArray<char const *> m_dLocationList;
}; // sizeof 0x230

#endif
