#ifndef SHV_JOURNALSYSTEM_H
#define SHV_JOURNALSYSTEM_H

#include "IEntity.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"

struct TXMLPropertyFormatter;
struct TArchive;

enum EJournalEntryState {
	JournalEntryState_Locked = 0,
	JournalEntryState_Unlocked = 1,
	JournalEntryState_Count = 2,
};

enum EJournalEntryType {
	JournalEntryType_Clue = 0,
	JournalEntryType_Note = 1,
	JournalEntryType_Combat = 2,
	JournalEntryType_Photo = 3,
	JournalEntryType_Drawing = 4,
	JournalEntryType_Count = 5,
};

struct TSilentHillJournalEntry {
	TSilentHillJournalEntry();
	static const char* XML_GetName() { return "Entry"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d70b70
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool SerializePersistentData(TArchive& aArchive);
	void SetJournalEntryState(EJournalEntryState eState) { m_eJournalEntryState = eState; }
	EJournalEntryState GetJournalEntryState() const { return m_eJournalEntryState; }
	EJournalEntryType GetJournalEntryType() const { return m_eJournalEntryType; }
	TIDString GetEntryName() const { return m_entryName; } // FUNCTION: SHH 0x10d70bb0
	TIDString GetTextTag() const { return m_textTag; }
private:
	TIDString m_entryName; /* +0x004 */
	TIDString m_textTag; /* +0x010 */
	EJournalEntryState m_eJournalEntryState; /* +0x01c */
	EJournalEntryType m_eJournalEntryType; /* +0x020 */
};

struct TSilentHillJournalDatabase {
	TSilentHillJournalDatabase();
	static const char* XML_GetName() { return "Journal"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d70b90
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool SerializePersistentData(TArchive& aArchive);
	void SetJournalEntryState(TIDString entryName, EJournalEntryState eState);
	EJournalEntryState GetJournalEntryState(TIDString entryName) const;
	int GetJournalEntryTypeCount(EJournalEntryType eType, int& nUnlocked);
	void SlayEd_GetJournalEntryNameList(TArray<TIDString>& dJournalEntryNameList);
	void GetJournalEntryList(TArray<TSilentHillJournalEntry>& dJournalEntryList);
	void Reset();
private:
	TArray<TSilentHillJournalEntry> m_dEntries; /* +0x004 */
};

void TriggerJournalAchievements(TSilentHillJournalEntry* pEntry, EJournalEntryState eState);

struct ISilentHillJournalTrigger : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillJournalTrigger, IEntity, true) // FUNCTION: SHH 0x10d709d0 // FUNCTION: SHH 0x10d70a00 // FUNCTION: SHH 0x10d70a90 // FUNCTION: SHH 0x10d70ac0 // FUNCTION: SHH 0x10d70ae0
	ISilentHillJournalTrigger();
	virtual void Prop_Serialize();
	virtual void Trigger();
private:
	TIDString m_entryName; /* +0x220 */
	EJournalEntryState m_eJournalEntryState; /* +0x22c */
	bool m_bShowUIElement; /* +0x230 */
};

struct ISilentHillJournalManager : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillJournalManager, IEntity, false) // FUNCTION: SHH 0x10d70c00 // FUNCTION: SHH 0x10d70c30 // FUNCTION: SHH 0x10d70cc0 // FUNCTION: SHH 0x10d70cf0 // FUNCTION: SHH 0x10d70d10
	ISilentHillJournalManager();
	virtual void PreCache();
	virtual bool Init();
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void Object_Remove();
	static void SlayEd_GetJournalEntryNameList(TArray<TIDString>& dJournalEntryNameList);
	TSilentHillJournalDatabase* GetDatabase() const { return m_pDatabase; }
	void ResetDatabase();
protected:
	static void LoadXMLFile();
private:
	static TSilentHillJournalDatabase* m_pDatabase;
	bool m_bInitialized; /* +0x220 */
};

struct ISilentHillTriggerJournalScreen : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillTriggerJournalScreen, IEntity, true) // FUNCTION: SHH 0x10d70d60 // FUNCTION: SHH 0x10d70d90 // FUNCTION: SHH 0x10d70e20 // FUNCTION: SHH 0x10d70e50 // FUNCTION: SHH 0x10d70e70
	ISilentHillTriggerJournalScreen();
	virtual void Trigger();
};

#endif
