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
// include: c:\slayer\pc\srccore\gcore
#include "InteractiveConsoleDebugDisplay.hpp"
#include "../../Slayer/Engine/eShellManager/console/consolewindows.h"
#include "ICameraControl.h"
#include "StdMathTrig.h"
static char* g_cameraDebugModes[4] = { "Camera Debug Mode Normal", "Camera Debug Mode SlayEd", "Camera Debug Mode Object Camera", 0 };
static CAMERA_DEBUG_MODES g_eCameraModes[3] = { CAMERA_DEBUG_MODE_NORMAL, CAMERA_DEBUG_MODE_SLAYED, CAMERA_DEBUG_MODE_OBJECT_CAM };

// TControllerCheatDisplay::~TControllerCheatDisplay
TControllerCheatDisplay::~TControllerCheatDisplay() // FUNCTION: SHH 0x10118470
{
	for (int i = 0; i < m_dCheats.Length(); i++)
	{
		delete m_dCheats.At(i).m_pCheat;
	}
}
void TControllerCheatDisplay::Tick() // FUNCTION: SHH 0x10118550
{
	if (!Instance()->CanDisplay())
	{
		((TConsoleWindow*)Instance()->m_hDbgWnd)->SetVisible(false);
		Instance()->m_bCanDisplay = true;
		ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pCharacter)
		{
			Instance()->m_playerInputStream = pCharacter->QueryInputStreamId();
			Instance()->m_dInputStreams.Add(Instance()->m_playerInputStream);
			Instance()->m_dInputStreams.Add((unsigned char&)IStandard->base.pIF->pDynamicParams->inputstream);
			Instance()->m_bLockInput = true;
		}
	}

	if (Instance()->m_bDoDisplay)
		return;

	if (Instance()->m_inputTimer > 0)
	{
		Instance()->m_inputTimer = Instance()->m_inputTimer - 1;
	}
	else if (Instance()->m_inputTimer == 0)
	{
		Instance()->m_displayCommand.SetEnabled(true);
		Instance()->m_inputTimer = Instance()->m_inputTimer - 1;
	}

	Instance()->DrawDebugInfoResetParams();

	if (Instance()->m_displayCommand.Held(true))
	{
		if (!((TConsoleWindow*)Instance()->m_hDbgWnd)->GetVisible())
		{
			((TConsoleWindow*)Instance()->m_hDbgWnd)->SetVisible(true);
		}
		else
		{
			Instance()->Show();
		}
		Instance()->m_bDoDisplay = true;
		Instance()->m_inputTimer = 10;
		Instance()->m_displayCommand.SetEnabled(false);
		return;
	}

	for (int i = Instance()->m_dCheats.Length() - 1; i >= 0; i--)
	{
		if ((Instance()->m_cheatModeFlags & Instance()->m_dCheats[i].m_flag) && Instance()->m_dCheats[i].m_pCheat->m_bTick)
		{
			Instance()->m_dCheats[i].m_pCheat->Tick();
		}
	}
}













bool TControllerCheatDisplay::Init() // FUNCTION: SHH 0x10118810
{
	if (!TInteractiveConsoleDebugDisplay::Init())
		return false;


	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	m_displayCommand.AddCommand(static_cast<unsigned char>(pGameInfoManager->m_CHEATWINDOW_Start1));
	m_displayCommand.AddCommand(static_cast<unsigned char>(pGameInfoManager->m_CHEATWINDOW_Start2));
	m_displayCommand.AddCommand(static_cast<unsigned char>(pGameInfoManager->m_CHEATWINDOW_Start3));
	m_displayCommand.AddCommand(static_cast<unsigned char>(pGameInfoManager->m_CHEATWINDOW_Start4));
	m_displayCommand.SetAndCommands(true);


	AddCheat(new TCameraCheatDisplay);
	AddCheat(new TPhysicsCheatDisplay);
	AddCheat(new TKillAllCheatDisplay);
	AddCheat(new TKillAllButNearestCheatDisplay);
	AddCheat(new TKillNearestCheatDisplay);
	AddCheat(new TGodModeCheatDisplay);
	AddCheat(new TPauseCheatDisplay);
	m_bInited = true;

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

void TControllerCheatDisplay::AddCheat(TCheatDisplayEntry* pCheat) // FUNCTION: SHH 0x10118bb0
{
	ASSERT(!m_pJustExecutedCheat);
	TCheatDisplayEntryWithFlag newCheat;
	newCheat.m_pCheat = pCheat;

	if (!m_pMainGroup)
	{
		CreateMainGroup(0);
	}

	TI_C_D_D_ElementToggleFlags* pFlags = rtti_cast<TI_C_D_D_ElementToggleFlags>(m_pMainGroup->GetFocusElement());
	ASSERT(pFlags);

	newCheat.m_flag = 1 << pFlags->GetNumberOfFlags();

	if (pCheat->m_pCheatDisplay)
	{
		pCheat->m_pCheatDisplay->SetMasterDisplay(this);
	}

	newCheat.m_bOn = false;
	m_dCheats.Add(newCheat);

	pFlags->AddFlag(pCheat->m_name);
}

void TControllerCheatDisplay::CreateMainGroup(TI_C_D_D_ElementGroup* pMainGroup) // FUNCTION: SHH 0x10118cc0
{
	TInteractiveConsoleDebugDisplay::CreateMainGroup(pMainGroup);
	TI_C_D_D_ElementToggleFlags* pFlags = new TI_C_D_D_ElementToggleFlags(this, TString("In Game Cheats"), m_cheatModeFlags);
	TI_C_D_D_ElementToggleFlags::SetStandardPrefixAndColor(pFlags);
	TI_C_D_D_ElementToggleFlags::SetStandardControllerInput(pFlags);
	m_pMainGroup->AddElement(pFlags);
}

void TControllerCheatDisplay::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x10118dd0
{
	ASSERT(m_visibilityLockCount >=0);

	if (!m_bDoDisplay)
	{
		DrawDebugInfoLines(rectangle, textExtent);
		DrawDebugInfoErrorMessages(rectangle, textExtent);
		return;
	}

	if (Instance()->m_inputTimer > 0)
	{
		Instance()->m_inputTimer = Instance()->m_inputTimer - 1;
	}
	else if (Instance()->m_inputTimer == 0)
	{
		Instance()->m_displayCommand.SetEnabled(true);
		Instance()->m_inputTimer = Instance()->m_inputTimer - 1;
	}

	if (m_displayCommand.Held(true))
	{
		if (m_pJustExecutedCheat)
		{
			m_pJustExecutedCheat->m_pCheat->EndDisplay();
			m_cheatModeFlags &= !m_pJustExecutedCheat->m_flag; // original quirk: logical ! instead of ~
			m_pJustExecutedCheat->m_bOn = false;
			if (m_pJustExecutedCheat->m_pCheat->m_bLockVisibility)
			{
				m_visibilityLockCount--;
			}
			m_pJustExecutedCheat = 0;
		}
		if (m_visibilityLockCount == 0)
		{
			((TConsoleWindow*)m_hDbgWnd)->SetVisible(false);
		}
		else
		{
			Hide();
		}
		m_bDoDisplay = false;
		Instance()->m_inputTimer = 10;
		Instance()->m_displayCommand.SetEnabled(false);
	}

	if (m_pJustExecutedCheat)
	{
		if (!m_pJustExecutedCheat->m_pCheat->ContinueDisplay() || !m_pJustExecutedCheat->m_pCheat->m_pCheatDisplay)
		{
			m_pJustExecutedCheat = 0;
			if (m_visibilityLockCount == 0)
			{
				((TConsoleWindow*)m_hDbgWnd)->SetVisible(false);
			}
			else
			{
				Hide();
			}
			m_bDoDisplay = false;
		}
		else
		{
			TInteractiveConsoleDebugDisplay::DrawDebugInfoResizeThis(rectangle, textExtent);
			TInteractiveConsoleDebugDisplay::DrawDebugInfoResetParams();
			m_pJustExecutedCheat->m_pCheat->m_pCheatDisplay->SetFocus(true);
			m_pJustExecutedCheat->m_pCheat->m_pCheatDisplay->Tick();
			TInteractiveConsoleDebugDisplay::DrawDebugInfoLines(rectangle, textExtent);
			TInteractiveConsoleDebugDisplay::DrawDebugInfoErrorMessages(rectangle, textExtent);
		}
		return;
	}

	TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);

	for (int i = m_dCheats.Length() - 1; i >= 0; i--)
	{
		if (!m_dCheats[i].m_bOn && (m_cheatModeFlags & m_dCheats[i].m_flag))
		{
			if (m_bIsMutualyExclusiveCheat)
			{
				ErrorMessage(TString("CURRENTLY ACTIVE CHEAT REQUIRES THAT NO OTHER CHEATS ARE ACTIVE"), 180);
				m_cheatModeFlags &= ~m_dCheats[i].m_flag;
			}
			else
			{
				m_pJustExecutedCheat = &m_dCheats[i];
				if (m_dCheats[i].m_pCheat->m_bMutualyExclusive)
				{
					m_bIsMutualyExclusiveCheat = true;
					m_cheatModeFlags = m_dCheats[i].m_flag;
					for (int j = m_dCheats.Length() - 1; j >= 0; j--)
					{
						if (m_dCheats[j].m_bOn)
						{
							m_dCheats[j].m_pCheat->EndDisplay();
							m_dCheats[j].m_bOn = false;
							m_cheatModeFlags &= ~m_dCheats[i].m_flag; // original quirk: indexes by i instead of j
						}
					}
					m_visibilityLockCount = 0;
				}
				if (m_dCheats[i].m_pCheat->Init())
				{
					m_dCheats[i].m_bOn = true;
					if (m_dCheats[i].m_pCheat->m_bLockVisibility)
					{
						m_visibilityLockCount++;
					}
				}
				else
				{
					m_cheatModeFlags &= ~m_dCheats[i].m_flag;
				}
			}
		}

		if (m_dCheats[i].m_bOn && !(m_cheatModeFlags & m_dCheats[i].m_flag))
		{
			if (m_dCheats[i].m_pCheat->m_bLockVisibility)
			{
				m_visibilityLockCount--;
			}
			m_bIsMutualyExclusiveCheat = false;
			m_dCheats[i].m_bOn = false;
			m_dCheats[i].m_pCheat->EndDisplay();
			m_cheatModeFlags &= ~m_dCheats[i].m_flag;
			if (m_visibilityLockCount == 0)
			{
				((TConsoleWindow*)m_hDbgWnd)->SetVisible(false);
			}
			else
			{
				Hide();
			}
			m_bDoDisplay = false;
		}
	}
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
bool TCameraCheatDisplay::Init() // FUNCTION: SHH 0x101198a0
{
	ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	if (pCam)
	{
		pCam->Debug_SetLockDebugCameraChange(true);
		if (m_pInitEdit)
		{
			TI_C_D_D_Field* pField = new TI_C_D_D_FieldFloat(TControllerCheatDisplay::Instance(), TString("Camera Movement Speed"), pCam->m_MovementScale, 0.1f);
			m_pInitEdit->AddField(pField);
			pField = new TI_C_D_D_FieldFloat(TControllerCheatDisplay::Instance(), TString("Camera Rotation Speed"), pCam->m_RotationScale, 0.1f);
			m_pInitEdit->AddField(pField);
			m_pInitEdit = 0;
		}
	}
	return true;
}

TCameraCheatDisplay::TCameraCheatDisplay() // FUNCTION: SHH 0x10119a80
	: m_eDebugMode(CAMERA_DEBUG_MODE_NORMAL), m_flags(1), m_bDrawCameraMenu(false), m_pCameraMenu(0),
	  m_bPauseGame(false), m_bIncrementLightComplexity(false), m_pInitEdit(0), m_cameraObjectIndex(0)
{
	m_bTick = true;
	TI_C_D_D_ElementToggleFlags* pFlags = new TI_C_D_D_ElementToggleFlags(TControllerCheatDisplay::Instance(), TString("CAMERA DEBUG MODES"), m_flags);
	TI_C_D_D_ElementToggleFlags::SetStandardControllerInput(pFlags);
	TI_C_D_D_ElementToggleFlags::SetStandardPrefixAndColor(pFlags);
	pFlags->SetMutuallyExclusive(true);
	for (int i = 0; g_cameraDebugModes[i] && i < CAMERA_DEBUG_MODE_MAX; i++)
	{
		pFlags->AddFlag(TString(g_cameraDebugModes[i]));
	}
	m_name.Set("Camera Cheat");
	m_pCameraMenu = new TI_C_D_D_ElementGroup(TControllerCheatDisplay::Instance(), TString("Camera Menu"));
	TI_C_D_D_ElementGroup::SetStandardControllerInput(m_pCameraMenu);
	TI_C_D_D_ElementGroup::SetStandardPrefixAndColor(m_pCameraMenu);
	m_pCameraMenu->SetIndent(0);
	m_pCameraMenu->AddElement(pFlags);

	TI_C_D_D_ElementToggle* toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Pause Game"), m_bPauseGame);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Wire Frame"), IStandard->base.pIF->pDynamicParams->conRenderOptions.wire);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Dynamic Lighting"), IStandard->base.pIF->pDynamicParams->conRenderOptions.lighting);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Show Physics"), IStandard->base.pIF->pDynamicParams->drawPhysics);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Show Sector Bound"), IStandard->base.pIF->pDynamicParams->conRenderOptions.sectorBounds);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Show Portals"), IStandard->base.pIF->pDynamicParams->conRenderOptions.portals);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	toggle = new TI_C_D_D_ElementToggle(TControllerCheatDisplay::Instance(), TString("Toggle Show Real Time Lights"), IStandard->base.pIF->pDynamicParams->conRenderOptions.lightFrustums);
	m_pCameraMenu->AddElement(toggle);
	TI_C_D_D_ElementToggle::SetStandardControllerInput(toggle);
	TI_C_D_D_ElementToggle::SetStandardPrefixAndColor(toggle);

	TI_C_D_D_ElementEdit* pEdit = new TCameraCheatDisplayEditElement(TControllerCheatDisplay::Instance());
	TI_C_D_D_ElementEdit::SetStandardControllerInput(pEdit);
	TI_C_D_D_ElementEdit::SetStandardPrefixAndColor(pEdit);

	TI_C_D_D_Field* pField = new TI_C_D_D_FieldUlong(TControllerCheatDisplay::Instance(), TString("Light Complexity"), IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity, 1);
	pEdit->AddField(pField);

	pField = new TI_C_D_D_FieldSlong(TControllerCheatDisplay::Instance(), TString("Object Camera Target Index"), m_cameraObjectIndex, 1);
	pEdit->AddField(pField);

	m_pInitEdit = pEdit;
	m_pCameraMenu->AddElement(pEdit);
	m_pCameraMenu->SetFocus(true);
	m_bLockVisibility = true;
	m_bMutualyExclusive = true;
}

void TCameraCheatDisplay::Tick() // FUNCTION: SHH 0x1011a7c0
{
	int oldCameraIndex = m_cameraObjectIndex;
	unsigned int oldFlags = m_flags;
	m_pCameraMenu->Tick();
	if (oldFlags != m_flags)
	{
		int i;
		for (i = 0; i < CAMERA_DEBUG_MODE_MAX; i++)
		{
			if ((1 << i) & m_flags)
			{
				m_eDebugMode = g_eCameraModes[i];
				ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
				if (pCam)
				{
					pCam->Debug_SetLockDebugCameraChange(false);
					pCam->Debug_SetCameraMode(m_eDebugMode);
					m_cameraObjectIndex = pCam->Debug_GetObjectCameraTarget();
				}
				else
				{
					TControllerCheatDisplay::Instance()->ErrorMessage(TString("CANT FIND CAMERA MANAGER"), 180);
				}
				break;
			}
		}
		if (i == CAMERA_DEBUG_MODE_MAX)
		{
			TControllerCheatDisplay::Instance()->ErrorMessage(TString("UNKNOWN CAMERA MODE GOING TO NORMAL"), 180);
			m_eDebugMode = CAMERA_DEBUG_MODE_NORMAL;
			ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
			if (pCam)
			{
				pCam->Debug_SetLockDebugCameraChange(false);
				pCam->Debug_SetCameraMode(m_eDebugMode);
				m_cameraObjectIndex = pCam->Debug_GetObjectCameraTarget();
			}
			else
			{
				TControllerCheatDisplay::Instance()->ErrorMessage(TString("CANT FIND CAMERA MANAGER"), 180);
			}
		}
	}
	if (oldCameraIndex != m_cameraObjectIndex)
	{
		ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
		if (pCam) pCam->Debug_UpdateObjectCameraTarget(m_cameraObjectIndex);
	}
	gGame->m_pManagerTime->SetFrozen(m_bPauseGame);
	IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity = MClamp((int)IStandard->base.pIF->pDynamicParams->conRenderOptions.lightComplexity, 0, 2);
}

TCameraCheatDisplay::~TCameraCheatDisplay() // FUNCTION: SHH 0x1011aa60
{
	m_pCameraMenu->DeleteAllElements();
	delete m_pCameraMenu;
}

TCameraCheatDisplay::TCameraCheatDisplayEditElement::TCameraCheatDisplayEditElement(TInteractiveConsoleDebugDisplay* pMaster) // FUNCTION: SHH 0x1011aaf0
	: TI_C_D_D_ElementEdit(pMaster), m_valueTickUpCommands(pMaster), m_valueTickDownCommands(pMaster)
{
	m_bDrawParent = false;
	m_valueTickDownCommands.AddCommand(5);
	m_valueTickUpCommands.AddCommand(4);
}

void TCameraCheatDisplay::TCameraCheatDisplayEditElement::Tick() // FUNCTION: SHH 0x1011ac00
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
// FUNCTION: SHH 0x1011bbd0 ?HasInputBeenUsed@TInteractiveConsoleDebugDisplay@@MBE_NXZ
// FUNCTION: SHH 0x1011bbf0 ?SetInputHasBeenUsed@TInteractiveConsoleDebugDisplay@@MAEX_N@Z
// FUNCTION: SHH 0x1011be70 ?AddCommand@TI_C_D_D_CommandList@@QAEXABE@Z
// FUNCTION: SHH 0x1011c0b0 ?AddFlag@TI_C_D_D_ElementToggleFlags@@QAEXABUTString@@@Z
// FUNCTION: SHH 0x1011c1d0 ?AddToGroup@TI_C_D_D_Base@@QAEXXZ
// FUNCTION: SHH 0x1011c270 ?HasInputBeenUsed@TI_C_D_D_Base@@MBE_NXZ
// FUNCTION: SHH 0x1011c2d0 ?SetFocusPrefix@TI_C_D_D_Element@@UAEXABUTString@@@Z
// FUNCTION: SHH 0x1011c310 ?SetIndent@TI_C_D_D_ElementEdit@@UAEXH@Z
// FUNCTION: SHH 0x1011c690 ?SetInputHasBeenUsed@TI_C_D_D_Base@@IBEX_N@Z
// FUNCTION: SHH 0x115bdbf0 ??__FsgManager@?1??GetSingleton@TGameInfoManager@@SAPAU1@XZ@YAXXZ
