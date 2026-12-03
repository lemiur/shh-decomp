#include "gameexec.h"
#include "StdFileName.h"
#include "StdDynArray.hpp"
#include "GObjects/ICameraControl.h"
TManager_Base* TManager_Base::s_pManager; // GLOBAL: SHH 0x11a91698
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
TStandardPersistent* TManager_Base::s_pPersistent; // GLOBAL: SHH 0x11a9169c
#include "GObjects/ICharacter.h"




































































































































void TStandardPersistent::FinishLoad() // FUNCTION: SHH 0x1023cfa0
{
	gGame->BindPlayerToInputStream(static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream));
}

void TStandardPersistent::Singleton_OnMapEvent(const char* szMapName, unsigned int eEvent, unsigned int flags) // FUNCTION: SHH 0x1023cfd0 // Both virtual calls need byte and vtable verification.
{
	if (pCharacter)
	{
		pCharacter->Singleton_OnMapEvent(szMapName, static_cast<IObject::EMapEvent>(eEvent), flags);
	}

	if (m_pCameraManager)
	{
		m_pCameraManager->Singleton_OnMapEvent(szMapName, static_cast<IObject::EMapEvent>(eEvent), flags);
	}
}










































TManager_Base::TManager_Base(TGameStatus* pStatus) // FUNCTION: SHH 0x1023d0d0
{
	m_pGameStatus = pStatus;

	if (gGame)
		gGame->m_dManager.Add(this);


}
TManager_Base::~TManager_Base() // FUNCTION: SHH 0x1023d120
{
}














void TManager_Base::RemovePersistent() // FUNCTION: SHH 0x1023d320
{
	delete s_pPersistent;
	s_pPersistent = 0;
}

















































void TManager_Base::Game_SetManager(TManager_Base* pValue) // FUNCTION: SHH 0x1023d6a0
{
	s_pManager = pValue;
}
TManager_Base* TManager_Base::Game_GetManager() // FUNCTION: SHH 0x1023d6b0
{
	return s_pManager;
}

// FUNCTION: SHH 0x1023db60 ??_ETManager_Base@@UAEPAXI@Z

// FUNCTION: SHH 0x1023de50 ??1?$TArray@UTFileName@@@@UAE@XZ
// FUNCTION: SHH 0x1023df80 ?OnHeapSwitch@?$TArray@UTFileName@@@@UAEXXZ
// FUNCTION: SHH 0x1023dfc0 ?OnHeapReset@?$TArray@UTFileName@@@@UAEXXZ
// FUNCTION: SHH 0x1023e100 ??_G?$TArray@UTFileName@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1023e140 ?At@?$TArray@UTFileName@@@@QAEAAUTFileName@@H@Z

template TArray<TFileName>::~TArray();
template void TArray<TFileName>::OnHeapSwitch();
template void TArray<TFileName>::OnHeapReset();
template TFileName& TArray<TFileName>::At(int);

// FUNCTION: SHH 0x1023dba0 ??0?$TArray@UTPair@TStandardPersistent@@@@QAE@XZ
template TArray<TStandardPersistent::TPair>::TArray();
// FUNCTION: SHH 0x1023dc20 ??1?$TArray@UTPair@TStandardPersistent@@@@UAE@XZ
template TArray<TStandardPersistent::TPair>::~TArray();
// FUNCTION: SHH 0x1023dd30 ?OnHeapSwitch@?$TArray@UTPair@TStandardPersistent@@@@UAEXXZ
template void TArray<TStandardPersistent::TPair>::OnHeapSwitch();
// FUNCTION: SHH 0x1023dd70 ?OnHeapReset@?$TArray@UTPair@TStandardPersistent@@@@UAEXXZ
template void TArray<TStandardPersistent::TPair>::OnHeapReset();
// FUNCTION: SHH 0x1023e0c0 ??_E?$TArray@UTPair@TStandardPersistent@@@@UAEPAXI@Z
