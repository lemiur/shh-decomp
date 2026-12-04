#ifndef SHV_SHELL_JOURNAL_H
#define SHV_SHELL_JOURNAL_H

#include "SHV_UIScript.h"
#include "SHV_ObjectiveSystem.h"

namespace _UI { struct TUIScreenItem; }
namespace _UI { struct TUISilentHillScriptInterface; }
namespace _UI { struct TUITextScreenItem; }
struct TIDString;
struct TSilentHillObjective;
struct TTypeInfoPrim;

namespace _UI
{
struct TUIObjectiveScript : public TUISilentHillScript
{
	TUIObjectiveScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIObjectiveScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("ObjectiveScript"); } // FUNCTION: SHH 0x10d93f70
	RTTI_DECLARE(TUIObjectiveScript, TUISilentHillScript) // FUNCTION: SHH 0x10d93fb0 // FUNCTION: SHH 0x10d93fe0 // FUNCTION: SHH 0x10d94060 // FUNCTION: SHH 0x10d94090
	void Activate();
	void Deactivate();
	bool IsActive() const { return m_bActive; }
protected:
	int GetEntriesPerPage() const;
	void UpdateCurrentPage();
	void SetupLocalObjectiveList();
	TUIScreenItem* GetObjectiveListScreenItem() const;
	void GetObjectiveScreenItemList(TArray<TUITextScreenItem *>& dObjectiveScreenItemList) const;
private:
	TArray<TSilentHillObjective> m_dLocalObjectiveList;
	bool m_bActive;
};

}

#include "SHV_JournalSystem.h"

namespace _UI
{
struct TUIWordWrappedTextScreenItem;
struct TUIMeshScreenItem;
struct TUIController;

struct TJournalPage
{
	TJournalPage() {}
	TJournalPage(int fE, int lE) : firstEntry(fE), lastEntry(lE) {}
	int firstEntry;
	int lastEntry;
};

struct TUIJournalScript : public TUISilentHillScript
{
	TUIJournalScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIJournalScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("JournalScript"); } // FUNCTION: SHH 0x10d94140
	RTTI_DECLARE(TUIJournalScript, TUISilentHillScript) // FUNCTION: SHH 0x10d94180 // FUNCTION: SHH 0x10d941b0 // FUNCTION: SHH 0x10d94230 // FUNCTION: SHH 0x10d94260
	virtual void Tick(float elapsed);
	virtual bool Call(TIDString);
	virtual void OnMapUnload();
protected:
	void Activate(EJournalEntryType eJournalEntryType);
	void Deactivate();
	bool IsActive() const { return m_bActive; }
	void CreatePage();
	bool IncrementPage();
	bool DecrementPage();
	bool UpdatePhoto(const TIDString& photoName);
	void ClearPhoto();
	void PopulateLocalJournalEntryList(EJournalEntryType eJournalEntryType);
	void UpdateJournalEntryScreenItems();
	void UpdateArrows();
	void UpdateEmptyText(EJournalEntryType eJournalEntryType);
	void GetJournalTextList(TArray<TUIWordWrappedTextScreenItem*>& dJournalTextList) const;
	TUIScreenItem* GetJournalTextContainer() const;
	TUIController* GetJournalIncrementController() const;
	TUIController* GetJournalDecrementController() const;
private:
	TArray<TSilentHillJournalEntry> m_dLocalJournalEntryList;
	TArray<TJournalPage> m_dPageList;
	TUIMeshScreenItem* m_pCurrentPhoto;
	float m_countdownUntilNextInput;
	int m_currentPage;
	bool m_bActive;
};

}

#endif
