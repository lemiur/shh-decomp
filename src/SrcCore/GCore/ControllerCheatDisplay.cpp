#include "ControllerCheatDisplay.h"
#include "StdDynArray.hpp"
#include "gameexec.h"
#include "Manager_Time.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GameInfoManager.h"
#include "StdMem_Track.h"
#include "GO.h"
#include "ICharacter.h"
#include "CommandManager.h"
// GLOBAL: SHH 0x11a72878
TControllerCheatDisplay* TControllerCheatDisplay::ms_pInstance;








// TControllerCheatDisplay::~TControllerCheatDisplay
TControllerCheatDisplay::~TControllerCheatDisplay() // FUNCTION: SHH 0x10118470
{
	for (int i = 0; i < m_dCheats.Length(); i++)
	{
		delete m_dCheats.At(i).m_pCheat;
	}
}




































































bool TControllerCheatDisplay::Init() // STUB: SHH 0x10118810 // The recovered body still needs a completed retail byte comparison.
{
	if (!TInteractiveConsoleDebugDisplay::Init())
		return false;


	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	m_displayCommand.AddCommand(static_cast<unsigned char>(pGameInfoManager->m_CHEATWINDOW_Start1));
	m_displayCommand.AddCommand(static_cast<unsigned char>(pGameInfoManager->m_CHEATWINDOW_Start2));
	m_displayCommand.AddCommand(static_cast<unsigned char>(pGameInfoManager->m_CHEATWINDOW_Start3));
	m_displayCommand.AddCommand(static_cast<unsigned char>(pGameInfoManager->m_CHEATWINDOW_Start4));



	AddCheat(new TCameraCheatDisplay);
	AddCheat(new TPhysicsCheatDisplay);
	AddCheat(new TKillAllCheatDisplay);
	AddCheat(new TKillAllButNearestCheatDisplay);
	AddCheat(new TKillNearestCheatDisplay);
	AddCheat(new TGodModeCheatDisplay);
	AddCheat(new TPauseCheatDisplay);


	return true;
}


TControllerCheatDisplay* TControllerCheatDisplay::Instance() // FUNCTION: SHH 0x10118b10
{
	if (!ms_pInstance)
	{
		ms_pInstance = new TControllerCheatDisplay;
		ms_pInstance->Init();
	}
	return ms_pInstance;
}










































































































































































































void TControllerCheatDisplay::DeleteCheats() // FUNCTION: SHH 0x101196c0
{
	for (int i = m_dCheats.Length() - 1; i >= 0; i--)
	{
		delete m_dCheats.At(i).m_pCheat;
	}
	m_dCheats.Clear();
}
// TControllerCheatDisplay::CanDisplay
bool TControllerCheatDisplay::CanDisplay() // FUNCTION: SHH 0x10119740
{
	return m_bCanDisplay;
}
// TControllerCheatDisplay::IsPhysicsCheatActive
bool TControllerCheatDisplay::IsPhysicsCheatActive() // FUNCTION: SHH 0x10119760
{
	return m_bPhysicsCheatActive;
}
// TCheatDisplayEntry::Init
bool TCheatDisplayEntry::Init() // FUNCTION: SHH 0x10119780
{
	return false;
}
// TCheatDisplayEntry::Tick
void TCheatDisplayEntry::Tick() // FUNCTION: SHH 0x10119790
{

}






// TCheatDisplayEntry::ContinueDisplay
bool TCheatDisplayEntry::ContinueDisplay() // FUNCTION: SHH 0x101197f0
{
	return false;
}
// TCheatDisplayEntry::EndDisplay
void TCheatDisplayEntry::EndDisplay() // FUNCTION: SHH 0x10119800
{


}

TCheatDisplayEntry::~TCheatDisplayEntry() // FUNCTION: SHH 0x10119810
{
	if (m_pCheatDisplay)
		delete m_pCheatDisplay;


}
















































































































































TCameraCheatDisplay::~TCameraCheatDisplay() // FUNCTION: SHH 0x1011aa60
{
	m_pCameraMenu->DeleteAllElements();
	delete m_pCameraMenu;
}

TCameraCheatDisplay::TCameraCheatDisplayEditElement::TCameraCheatDisplayEditElement(TInteractiveConsoleDebugDisplay* pMaster) // STUB: SHH 0x1011aaf0 // The recovered body still needs a completed retail byte comparison.
	: TI_C_D_D_ElementEdit(pMaster), m_valueTickUpCommands(pMaster), m_valueTickDownCommands(pMaster)
{
	m_bDrawParent = false;
	m_valueTickDownCommands.AddCommand(5);
	m_valueTickUpCommands.AddCommand(4);
}

void TCameraCheatDisplay::TCameraCheatDisplayEditElement::Tick() // STUB: SHH 0x1011ac00 // The recovered body still needs a completed retail byte comparison.
{
	TI_C_D_D_ElementEdit::Tick();
	if (m_valueTickDownCommands.On(false) && m_bFocus)
	{
		SetInputHasBeenUsed(true);
		ValueTickDownFocusElement();
	}
	else if (m_valueTickUpCommands.On(false) && m_bFocus)
	{
		SetInputHasBeenUsed(true);
		ValueTickUpFocusElement();
	}
}


bool TPhysicsCheatDisplay::Init() // FUNCTION: SHH 0x1011ac80
{
	ICharacter* unk1 = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (unk1)
	{
		unk1->EnablePhysicsDebugMode(true);
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(unk1->QueryInputStreamId(), true, true);
		TControllerCheatDisplay::Instance()->m_bPhysicsCheatActive = true;
	}
	return true;
}

void TPhysicsCheatDisplay::EndDisplay() // FUNCTION: SHH 0x1011ace0
{
	ICharacter* unk1 = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (unk1)
	{
		unk1->EnablePhysicsDebugMode(false);
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(unk1->QueryInputStreamId(), false, true);
		TControllerCheatDisplay::Instance()->m_bPhysicsCheatActive = false;
	}
}

TPhysicsCheatDisplay::TPhysicsCheatDisplay() // FUNCTION: SHH 0x1011ad40
{
	m_name.Set("Physics Cheat");
}

bool TKillAllCheatDisplay::Init() // FUNCTION: SHH 0x1011ada0
{
	gGame->KillAllVisibleCharacters();
	return false;
}

TKillAllCheatDisplay::TKillAllCheatDisplay() // FUNCTION: SHH 0x1011adc0
{
	m_name.Set("Kill All");
}

TKillNearestCheatDisplay::TKillNearestCheatDisplay() // FUNCTION: SHH 0x1011ae20
{
	m_name.Set("Kill Nearest Character");
}

bool TKillNearestCheatDisplay::Init() // FUNCTION: SHH 0x1011ae80
{
	gGame->KillNearestCharacterToCamera(true);
	return false;
}

TKillAllButNearestCheatDisplay::TKillAllButNearestCheatDisplay() // FUNCTION: SHH 0x1011aea0
{
	m_name.Set("Kill All But Nearest");
}

bool TKillAllButNearestCheatDisplay::Init() // FUNCTION: SHH 0x1011af00
{
	gGame->KillAllButNearestCharacterToPlayer();
	return false;
}

TGodModeCheatDisplay::TGodModeCheatDisplay() // FUNCTION: SHH 0x1011af20
{
	m_name.Set("God Mode");
}

bool TGodModeCheatDisplay::Init() // FUNCTION: SHH 0x1011af80
{
	IStandard->base.pIF->pDynamicParams->godMode = true;
	return true;
}

void TGodModeCheatDisplay::EndDisplay() // FUNCTION: SHH 0x1011afa0
{
	IStandard->base.pIF->pDynamicParams->godMode = false;
}

TPauseCheatDisplay::TPauseCheatDisplay() // FUNCTION: SHH 0x1011afc0
{
	m_name.Set("Pause Game");
}

bool TPauseCheatDisplay::Init() // FUNCTION: SHH 0x1011b020
{
	gGame->m_pManagerTime->SetFrozen(true);
	return true;
}

void TPauseCheatDisplay::EndDisplay() // FUNCTION: SHH 0x1011b040
{
	gGame->m_pManagerTime->SetFrozen(false);
}
#include "StdRTTI.h"
struct TRTTI;

struct TI_C_D_D_Field;

// FUNCTION: SHH 0x1011c960 ?Contains@?$TArray@E@@QBE_NABE@Z
// FUNCTION: SHH 0x1011c9c0 ?Contains@?$TArray@H@@QBE_NABH@Z
// FUNCTION: SHH 0x1011ca20 ?Add@?$TArray@PAUTI_C_D_D_Field@@@@QAEHABQAUTI_C_D_D_Field@@@Z
// FUNCTION: SHH 0x1011d3b0 ?At@?$TArray@PAUTI_C_D_D_Field@@@@QAEAAPAUTI_C_D_D_Field@@H@Z
// FUNCTION: SHH 0x1011d4a0 ?Expand@?$TArray@PAUTI_C_D_D_Field@@@@AAEXH@Z
// FUNCTION: SHH 0x1011d540 ?MoveToNewBuffer@?$TArray@PAUTI_C_D_D_Field@@@@AAEXXZ
// FUNCTION: SHH 0x1011d910 ?SetAllocLength@?$TArray@PAUTI_C_D_D_Field@@@@QAEXH@Z
// FUNCTION: SHH 0x1011dac0 ?Allocate@?$TArray@PAUTI_C_D_D_Field@@@@CAPAPAUTI_C_D_D_Field@@H@Z
// FUNCTION: SHH 0x1011dda0 ?Erase@?$TArray@PAUTI_C_D_D_Field@@@@QAEXPAPAUTI_C_D_D_Field@@0@Z

template bool TArray<unsigned char>::Contains(unsigned char const&)const ;
template bool TArray<int>::Contains(int const&)const ;
template int TArray<TI_C_D_D_Field*>::Add(TI_C_D_D_Field* const&);
template TI_C_D_D_Field*& TArray<TI_C_D_D_Field*>::At(int);
template void TArray<TI_C_D_D_Field*>::Expand(int);
template void TArray<TI_C_D_D_Field*>::MoveToNewBuffer();
template void TArray<TI_C_D_D_Field*>::SetAllocLength(int);
template TI_C_D_D_Field** TArray<TI_C_D_D_Field*>::Allocate(int);
template void TArray<TI_C_D_D_Field*>::Erase(TI_C_D_D_Field**, TI_C_D_D_Field**);

// FUNCTION: SHH 0x1011d250 ??$rtti_cast@UTI_C_D_D_ElementToggleFlags@@@@YAPAUTI_C_D_D_ElementToggleFlags@@PAUTRTTI@@@Z
template TI_C_D_D_ElementToggleFlags* rtti_cast<TI_C_D_D_ElementToggleFlags>(TRTTI*);
TControllerCheatDisplay::TControllerCheatDisplay() // FUNCTION: SHH 0x10118380
	: m_displayCommand(0), m_cheatModeFlags(0), m_bIsMutualyExclusiveCheat(false), m_inputTimer(-1),
	  m_pJustExecutedCheat(0), m_bCanDisplay(false), m_visibilityLockCount(0), m_bDoDisplay(false), m_bPhysicsCheatActive(false)
{
	m_displayCommand.SetMasterDisplay(this);
}

TCheatDisplayEntry::TCheatDisplayEntry() // FUNCTION: SHH 0x101197a0
	: m_pCheatDisplay(0), m_bMutualyExclusive(false), m_bLockVisibility(false), m_bTick(false)
{
}

// FUNCTION: SHH 0x1011bc10 ?GetTypeInfo@TControllerCheatDisplay@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1011bc40 ?IsTypeOf@TControllerCheatDisplay@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1011bcc0 ?IsTypeOf@TInteractiveConsoleDebugDisplay@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1011bd40 ?IsTypeOf@TConsoleDebugDisplay@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1011bde0 ?GetParentTypeInfo@TControllerCheatDisplay@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1011be10 ?GetTypeName@TControllerCheatDisplay@@UAEPBDXZ
// FUNCTION: SHH 0x1011be30 ??_ETControllerCheatDisplay@@EAEPAXI@Z
// FUNCTION: SHH 0x1011c130 ??_ETCheatDisplayEntry@@UAEPAXI@Z

#include "GameInfoManager.h"
#include "StdSequenceOptimizers.hpp"

// FUNCTION: SHH 0x1011cb80 ??0?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAE@XZ
template TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::TArray();
// FUNCTION: SHH 0x1011cc00 ??1?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@UAE@XZ
template TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::~TArray();
// FUNCTION: SHH 0x1011cd10 ?Clear@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEXXZ
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::Clear();
// FUNCTION: SHH 0x1011cdb0 ?OnHeapSwitch@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@UAEXXZ
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::OnHeapSwitch();
// FUNCTION: SHH 0x1011cdf0 ?OnHeapReset@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@UAEXXZ
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::OnHeapReset();
// FUNCTION: SHH 0x1011ced0 ?Add@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEHABUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@Z
template int TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::Add(TControllerCheatDisplay::TCheatDisplayEntryWithFlag const&);
// FUNCTION: SHH 0x1011d040 ??1?$TArray@UTGlobalCue@@@@UAE@XZ
template TArray<TGlobalCue>::~TArray();
// FUNCTION: SHH 0x1011d140 ?OnHeapSwitch@?$TArray@UTGlobalCue@@@@UAEXXZ
template void TArray<TGlobalCue>::OnHeapSwitch();
// FUNCTION: SHH 0x1011d180 ?OnHeapReset@?$TArray@UTGlobalCue@@@@UAEXXZ
template void TArray<TGlobalCue>::OnHeapReset();
// FUNCTION: SHH 0x1011d330 ??_G?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1011d370 ??_E?$TArray@UTGlobalCue@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1011d5f0 ?At@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEAAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@H@Z
// FUNCTION: SHH 0x1011d6e0 ?Expand@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@AAEXH@Z
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::Expand(int);
// FUNCTION: SHH 0x1011d780 ?MoveToNewBuffer@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@AAEXXZ
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::MoveToNewBuffer();
// FUNCTION: SHH 0x1011d860 ??$Destroy@PAUTGlobalCue@@@opt@@YAXPAUTGlobalCue@@0@Z
template void opt::Destroy<TGlobalCue*>(TGlobalCue*, TGlobalCue*);
// FUNCTION: SHH 0x1011db10 ?SetAllocLength@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEXH@Z
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::SetAllocLength(int);
// FUNCTION: SHH 0x1011dd50 ?Allocate@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@CAPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@H@Z
// FUNCTION: SHH 0x1011de80 ?Erase@?$TArray@UTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@@@QAEXPAUTCheatDisplayEntryWithFlag@TControllerCheatDisplay@@0@Z
template void TArray<TControllerCheatDisplay::TCheatDisplayEntryWithFlag>::Erase(TControllerCheatDisplay::TCheatDisplayEntryWithFlag*, TControllerCheatDisplay::TCheatDisplayEntryWithFlag*);
// FUNCTION: SHH 0x1011c7e0 ??_ETPhysicsCheatDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x1011c820 ??_GTKillAllCheatDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x1011c860 ??_GTKillNearestCheatDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x1011c8a0 ??_ETKillAllButNearestCheatDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x1011c8e0 ??_ETGodModeCheatDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x1011c920 ??_ETPauseCheatDisplay@@UAEPAXI@Z
#include "ICameraControl.h"
// FUNCTION: SHH 0x1011d2c0 ??$rtti_cast@UICameraControlManager@@@@YAPAUICameraControlManager@@PAUTRTTI@@@Z
template ICameraControlManager* rtti_cast<ICameraControlManager>(TRTTI*);

// FUNCTION: SHH 0x1011bee0 ?GetSingleton@TGameInfoManager@@SAPAU1@XZ
// FUNCTION: SHH 0x1011bf70 ??1TGameInfoManager@@QAE@XZ
// FUNCTION: SHH 0x1011c020 ??1TGlobalAudioInfo@@QAE@XZ
// FUNCTION: SHH 0x1011c090 ??1TGlobalAudioCues@@QAE@XZ
// FUNCTION: SHH 0x1011c230 ??_ETCameraCheatDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x1011c5f0 ??_GTCameraCheatDisplayEditElement@TCameraCheatDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x1011c400 ?IsTypeOf@TI_C_D_D_ElementEdit@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1011c480 ?IsTypeOf@TI_C_D_D_Element@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1011c500 ?IsTypeOf@TI_C_D_D_Base@@UBE_NUTTypeInfoPrim@@@Z
