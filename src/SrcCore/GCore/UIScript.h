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
	RTTI_DECLARE(TUIScript, TRTTI) // FUNCTION: SHH 0x10897730 // FUNCTION: SHH 0x10897760 // FUNCTION: SHH 0x10897800 // FUNCTION: SHH 0x10897830

	virtual ~TUIScript() {}
	virtual void PreCache() {} // FUNCTION: SHH 0x10897850
	virtual void SerializePersistentData(TArchive&) {} // FUNCTION: SHH 0x10897860
	virtual void Init() {} // FUNCTION: SHH 0x10897870
	virtual void InitInLevel() {} // FUNCTION: SHH 0x10897880
	virtual void Tick(float) {} // FUNCTION: SHH 0x10897890
	virtual void Render() {} // FUNCTION: SHH 0x108978a0
	virtual void CleanupLevelData() {} // FUNCTION: SHH 0x108978b0
	virtual void OnMapUnload() {} // FUNCTION: SHH 0x108978c0
	virtual bool Call(TIDString) { return false; } // FUNCTION: SHH 0x108978d0
	virtual TIDString GetScriptName() = 0;

	TUIScriptInterface* GetScriptInterface() const { return m_pScriptInterface; }

protected:
	TUIScriptInterface* m_pScriptInterface;
};

struct TUIScriptInterface : public TRTTI
{
	TUIScriptInterface(IUIManager* pManager);
	virtual ~TUIScriptInterface();
	RTTI_DECLARE(TUIScriptInterface, TRTTI) // FUNCTION: SHH 0x10897950 // FUNCTION: SHH 0x10897980 // FUNCTION: SHH 0x10897a20 // FUNCTION: SHH 0x10897a50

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
	virtual void CreateScripts() {} // FUNCTION: SHH 0x10897a70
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
