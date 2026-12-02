#ifndef UISCRIPT_H
#define UISCRIPT_H

#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdRTTI.h"

struct TArchive;

namespace _UI
{
struct IUIManager;
struct TUIScriptInterface;

struct TUIScript : public TRTTI
{
	TUIScript(TUIScriptInterface* pScriptInterface);
	RTTI_DECLARE(TUIScript, TRTTI)

	virtual ~TUIScript() {}
	virtual void PreCache() {}
	virtual void SerializePersistentData(TArchive&) {}
	virtual void Init() {}
	virtual void InitInLevel() {}
	virtual void Tick(float) {}
	virtual void Render() {}
	virtual void CleanupLevelData() {}
	virtual void OnMapUnload() {}
	virtual bool Call(TIDString) { return false; }
	virtual TIDString GetScriptName() = 0;

	TUIScriptInterface* GetScriptInterface() const { return m_pScriptInterface; }

protected:
	TUIScriptInterface* m_pScriptInterface;
};

struct TUIScriptInterface : public TRTTI
{
	TUIScriptInterface(IUIManager* pManager);
	virtual ~TUIScriptInterface();
	RTTI_DECLARE(TUIScriptInterface, TRTTI)

	virtual void ReceiveEvent(int eEventType);
	virtual void SerializePersistentData(TArchive& archive);
	virtual bool CallScript(TIDString scriptName, TIDString message);
	virtual void CleanupLevelData();
	virtual void OnMapUnload();

	bool IsScreenActive(const char* screenName) const;
	bool IsScreenActive(TIDString screenName) const;
	bool IsScriptListEmpty() const { return m_dScriptList.IsEmpty(); }
	int GetPlayerInputStream() const;
	TUIScript* GetScript(TIDString scriptName) const;
	IUIManager* GetManager() const { return m_pManager; }

protected:
	void DestroyScripts();
	void AddScript(TUIScript* pScript);

	virtual float GetElapsedTime() const;
	virtual void CreateScripts() {}
	virtual void PreCacheEvent();
	virtual void InitEvent();
	virtual void InitInLevelEvent();
	virtual void TickEvent();
	virtual void RenderEvent();

private:
	TArray<TUIScript*> m_dScriptList;
	IUIManager* m_pManager;
};
}

#endif
