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
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUIObjectiveScript, TUISilentHillScript)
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

#endif
