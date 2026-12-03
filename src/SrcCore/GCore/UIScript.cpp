#include "UIScript.h"
#include "IInstancePtr.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GObjects/GO.h"
#include "StdSimple.h"
#include "IUIManager.h"
#include "StdMemory.h"


_UI::TUIScript::TUIScript(_UI::TUIScriptInterface* pScriptInterface) // FUNCTION: SHH 0x10896ac0
{
	m_pScriptInterface = pScriptInterface;
}




_UI::TUIScriptInterface::TUIScriptInterface(_UI::IUIManager* pManager) // FUNCTION: SHH 0x10896af0
{
	m_pManager = pManager;
}

_UI::TUIScriptInterface::~TUIScriptInterface() // FUNCTION: SHH 0x10896b60
{
	DestroyScripts();
	m_pManager = 0;
}

void _UI::TUIScriptInterface::ReceiveEvent(int eEventType) // FUNCTION: SHH 0x10896bd0
{
	switch (eEventType)
	{
	case UIEvent_Precache: PreCacheEvent(); break;
	case UIEvent_Init: InitEvent(); break;
	case UIEvent_InitInLevel: InitInLevelEvent(); break;
	case UIEvent_Tick: TickEvent(); break;
	case UIEvent_Render: RenderEvent(); break;
	}
}

void _UI::TUIScriptInterface::CleanupLevelData() // FUNCTION: SHH 0x10896c60
{
	for (int i = m_dScriptList.Length() - 1; i >= 0; --i)
	{
		TUIScript* pScript = m_dScriptList.At(i);
		if (pScript && !Mem_DataIsInGlobalHeap(pScript))
		{
			delete pScript;
			m_dScriptList.Remove(i);
		}
		else
		{
			// Retail invokes the cleanup callback on this path even for a null entry.
			pScript->CleanupLevelData();
		}
	}
}
void _UI::TUIScriptInterface::OnMapUnload() // FUNCTION: SHH 0x10896d10
{
	for (int i = m_dScriptList.Length() - 1; i >= 0; --i)
	{
		TUIScript* pScript = m_dScriptList.At(i);
		if (pScript)
			pScript->OnMapUnload();
	}
}



bool _UI::TUIScriptInterface::CallScript(TIDString scriptName, TIDString scriptMessage) // FUNCTION: SHH 0x10896d70
{

	TUIScript* pScript = GetScript(scriptName);

	if (pScript)
	{
		return pScript->Call(scriptMessage);
	}

	Log(TString("UIError: Called script not found"));


	return false;
}

_UI::TUIScript* _UI::TUIScriptInterface::GetScript(TIDString scriptName) const // FUNCTION: SHH 0x10896eb0
{
	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		if (m_dScriptList[i]->GetScriptName() == scriptName)
			return m_dScriptList[i];
	}

	return 0;
}

void _UI::TUIScriptInterface::DestroyScripts() // FUNCTION: SHH 0x10897010
{
	ClearAndDelete(m_dScriptList);
}

void _UI::TUIScriptInterface::AddScript(_UI::TUIScript* pScript) // FUNCTION: SHH 0x10897030
{
	m_dScriptList.Add(pScript);
}

int _UI::TUIScriptInterface::GetPlayerInputStream() const // FUNCTION: SHH 0x10897050
{
	return static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
}

bool _UI::TUIScriptInterface::IsScreenActive(const char* screenName) const // FUNCTION: SHH 0x10897070 // The temporary identifier and its unwind data need byte verification.
{
	return IsScreenActive(TIDStringLiteral(screenName));
}


bool _UI::TUIScriptInterface::IsScreenActive(TIDString screenName) const // STUB: SHH 0x10897100 // The screen-list current-screen accessor needs its inline definition in IUIManager.h.
{
	TUIScreen* pScreen = m_pManager->GetScreenList()->GetCurrentScreen();

	if (!pScreen)
		return false;

	return pScreen->GetName() == screenName;
}

void _UI::TUIScriptInterface::PreCacheEvent() // FUNCTION: SHH 0x10897220
{
	CreateScripts();

	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->PreCache();
	}
}

void _UI::TUIScriptInterface::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10897290
{
	CreateScripts();

	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->SerializePersistentData(archive);
	}
}

float _UI::TUIScriptInterface::GetElapsedTime() const // FUNCTION: SHH 0x10897300
{
	return TGO::Time_GetTrueElapsed();
}

void _UI::TUIScriptInterface::InitEvent() // FUNCTION: SHH 0x10897310
{
	CreateScripts();

	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->Init();
	}
}

void _UI::TUIScriptInterface::InitInLevelEvent() // FUNCTION: SHH 0x10897380
{
	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->InitInLevel();
	}
}

void _UI::TUIScriptInterface::TickEvent() // FUNCTION: SHH 0x108973e0
{
	float elapsed = GetElapsedTime();

	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->Tick(elapsed);
	}
}

void _UI::TUIScriptInterface::RenderEvent() // FUNCTION: SHH 0x10897450
{
	for (int i = 0; i < m_dScriptList.Length(); ++i)
	{
		m_dScriptList[i]->Render();
	}
}



// FUNCTION: SHH 0x10897900 ??_ETUIScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10897a80 ??_ETUIScriptInterface@_UI@@UAEPAXI@Z




namespace _UI { struct TUIScript; }

// FUNCTION: SHH 0x10897ac0 ??0?$TArray@PAUTUIScript@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10897b40 ??1?$TArray@PAUTUIScript@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10897c30 ?OnHeapSwitch@?$TArray@PAUTUIScript@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10897c70 ?OnHeapReset@?$TArray@PAUTUIScript@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10897d30 ?Add@?$TArray@PAUTUIScript@_UI@@@@QAEHABQAUTUIScript@_UI@@@Z
// FUNCTION: SHH 0x10897e90 ?Remove@?$TArray@PAUTUIScript@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x10898000 ?Clear@?$TArray@PAUTUIScript@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10898080 ?At@?$TArray@PAUTUIScript@_UI@@@@QAEAAPAUTUIScript@_UI@@H@Z
// FUNCTION: SHH 0x10898170 ?At@?$TArray@PAUTUIScript@_UI@@@@QBEABQAUTUIScript@_UI@@H@Z
// FUNCTION: SHH 0x10898260 ?Erase@?$TArray@PAUTUIScript@_UI@@@@QAEXPAPAUTUIScript@_UI@@0@Z
// FUNCTION: SHH 0x10898340 ?Expand@?$TArray@PAUTUIScript@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x108983e0 ?MoveToNewBuffer@?$TArray@PAUTUIScript@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10898490 ?SetAllocLength@?$TArray@PAUTUIScript@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10898640 ?Allocate@?$TArray@PAUTUIScript@_UI@@@@CAPAPAUTUIScript@_UI@@H@Z

template TArray<_UI::TUIScript*>::TArray();
template TArray<_UI::TUIScript*>::~TArray();
template void TArray<_UI::TUIScript*>::OnHeapSwitch();
template void TArray<_UI::TUIScript*>::OnHeapReset();
template int TArray<_UI::TUIScript*>::Add(_UI::TUIScript* const&);
template bool TArray<_UI::TUIScript*>::Remove(int);
template void TArray<_UI::TUIScript*>::Clear();
template _UI::TUIScript*& TArray<_UI::TUIScript*>::At(int);
template _UI::TUIScript* const& TArray<_UI::TUIScript*>::At(int)const ;
template void TArray<_UI::TUIScript*>::Erase(_UI::TUIScript**, _UI::TUIScript**);
template void TArray<_UI::TUIScript*>::Expand(int);
template void TArray<_UI::TUIScript*>::MoveToNewBuffer();
template void TArray<_UI::TUIScript*>::SetAllocLength(int);
template _UI::TUIScript** TArray<_UI::TUIScript*>::Allocate(int);
// FUNCTION: SHH 0x10897fc0 ??_G?$TArray@PAUTUIScript@_UI@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10897f00 ??$ClearAndDelete@U?$TArray@PAUTUIScript@_UI@@@@@@YAXAAU?$TArray@PAUTUIScript@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUIScript*> >(TArray<_UI::TUIScript*>&);
