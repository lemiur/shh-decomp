// include: c:\slayer\PC
#include "Slayer\standard\StdSortedArray.h"
#include "XMLHeader.h"
#include "ICutscene.h"
#include "IMapTrigger.h"
#include "InstanceManager.h"
#include "StdRtti.h"
#include "ICinematicsManager.h"
#include "IDirector.h"
#include "IStreamGroup.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "CommandManager.h"
#include "ICharacter.h"
#include "ILetterBox.h"
#include "../TGCoreInterface.h"
#include "../IUIManager.h"
#include "../UIControllers.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "DialogueEngine.h"
#include "TInstRenderData.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
static const char* s_dSkipModeDesc[] =
{
	"None",
	"Load Level",
	"(Obsolete)",
	"(Obsolete)",
	"Abort",
	"Elapse Director",
	0
}; // GLOBAL: SHH 0x118e8ad8
enum { CUTSCENE_SKIP_FAST_FORWARD = 3 }; static inline TEInterface* IEngine() { return IStandard->base.pIF; }
static const char* s_dPlayerItemFadeMode[] =
{
	"No Change",
	"Instant Fade",
	"Normal Fade",
	"Put Item Away",
	"Put Item Away Instantly", 0
}; // GLOBAL: SHH 0x118e8af4
ICutscene* ICutscene::s_pCurrent; // GLOBAL: SHH 0x11aa1758
bool ICutscene::s_bLastCutsceneWasSkipped = false; // GLOBAL: SHH 0x11aa175c
bool ICutscene::s_bAllowCombat = false; // GLOBAL: SHH 0x11aa175d





INSTANCE_IMPLEMENT(ICutscene, IEntity) // FUNCTION: SHH 0x1075dfa0 // FUNCTION: SHH 0x1075dfb0 // FUNCTION: SHH 0x1075dfc0 // FUNCTION: SHH 0x1075dfd0 // FUNCTION: SHH 0x1075dfe0




// Returns the display name of a skip mode, or null if it is out of range. The range check uses the size of the
// table in bytes, so modes 7 to 27 pass the check and read beyond the end of the table.
const char* ICutscene::GetSkipModeName(unsigned int nSkipMode) // FUNCTION: SHH 0x1075e020 // The table relocation and byte-count bounds check await matching.
{
	if (nSkipMode < sizeof(s_dSkipModeDesc)) // BUG: The original uses the table's byte size as the index limit.
		return s_dSkipModeDesc[nSkipMode];
	return 0;
}
// Makes pNew the current cutscene, after stopping the one that was running. Always returns true.
bool ICutscene::SetCurrent(ICutscene* pNew) // FUNCTION: SHH 0x1075e040
{

	// Retail initializes the result before stopping the previous cutscene.
	bool bResult = false;

	if (s_pCurrent)
	{
		ICutscene* pOld = s_pCurrent;
		s_pCurrent = 0;
		pOld->DoStop(true);
	}

	s_pCurrent = pNew;
	bResult = true;
	return bResult;
}
// Returns true while the current cutscene is being skipped.
bool ICutscene::IsCurrentSkipping() // FUNCTION: SHH 0x1075e090
{


	bool bSkipping = false;

	if (s_pCurrent)
		bSkipping = s_pCurrent->m_nState == CUTSCENE_SKIPPING;

	return bSkipping;
}

// Returns true while the current cutscene is being skipped by fast-forwarding through it.
bool ICutscene::IsCurrentFastForwarding() // FUNCTION: SHH 0x1075e0c0 // The dynamic-parameter and skip-mode checks await matching.
{


	bool bFastForwarding = false;

	if (s_pCurrent && s_pCurrent->m_nState == CUTSCENE_SKIPPING)
		bFastForwarding = IStandard->base.pIF->pDynamicParams->ffAllCinematics || s_pCurrent->m_nSkipMode == CUTSCENE_SKIP_FAST_FORWARD;

	return bFastForwarding;
}
// Returns the skip mode of the current cutscene while it is being skipped, or 0 at any other time.
unsigned int ICutscene::GetCurrentSkipMode() // FUNCTION: SHH 0x1075e130
{


	unsigned int nSkipMode = 0;

	if (s_pCurrent && s_pCurrent->m_nState == CUTSCENE_SKIPPING)
		nSkipMode = s_pCurrent->m_nSkipMode;

	return nSkipMode;
}

// Skips the current cutscene if it is playing. Returns false if its directors must still run to their end.
bool ICutscene::SkipCutscene() // FUNCTION: SHH 0x1075e170
{
	if (s_pCurrent && s_pCurrent->m_nState == CUTSCENE_PLAYING)
		return s_pCurrent->DoSkip();

	return true;
}



// Starts stopped. By default it hides the HUD, uses the letterbox, fades to black for half a second when
// skipped, and is skipped by running its directors to their end.
ICutscene::ICutscene() // FUNCTION: SHH 0x1075e1b0
	: m_bPendingTrigger(false)
{
	m_playerItemFadeMode = 2;
	m_nState = CUTSCENE_STOPPED;
	m_fElapsed = 0.0f;
	m_fLetterBoxOpenTime = 0.5f;
	m_fLetterBoxCloseTime = 0.0f;
	m_fLetterBoxClosePercentage = 0.217f;
	m_bStopWhenTriggered = false;
	m_aFlags = 3;
	m_timerGroup = 0x11;
	m_nSkipMode = 5;
	m_bFadeUponSkip = true;
	m_fadeTime = 0.5f;
	m_fadeColor = TColor::Black();
	m_numHoldFadeTicks = 5;
	m_pMapTrigger = 0;
	m_pSetupObject = 0;
	m_strSetupSequence.Set("");
	m_pAllowSkipWhenStreamGroupIsLoaded = 0;
	managerFlags = 8;
	m_bRestoreHeldItem = true;
	m_bDelayStop = false;
	m_nTicksUntilStop = 0;
	m_pCharWithItemForPlayer = 0;
	m_bAllowCombat = false;
	m_bCanSleep = false;
}









// Stops the cutscene if it is still running, so that the HUD and the player's controls come back.
ICutscene::~ICutscene() // FUNCTION: SHH 0x1075e540
{
	if (m_nState != CUTSCENE_STOPPED)
	{
		if (s_pCurrent == this)
			s_pCurrent = 0;

		m_bDelayStop = false;
		ICutscene::DoStop(true);
	}
}



// Exposes the HUD and letterbox options, how the cutscene is skipped and how the skip fades, what to trigger on
// a skip, what happens to the player's held item, and whether combat goes on.
void ICutscene::Prop_Serialize() // FUNCTION: SHH 0x1075e600
{
	IObject::Prop_Serialize();
	GetScriptDef()->Prop_AddFlg_Begin_("CutScene Flags", m_aFlags, 0, __FILE__, __LINE__);
	GetScriptDef()->Prop_AddFlgBit("Hide HUD", m_aFlags, 0, 1);
	GetScriptDef()->Prop_AddFlgBit("Activate Letterbox", m_aFlags, 0, 2);
	GetScriptDef()->Prop_AddFlg_End();
	GetScriptDef()->Prop_AddFlt("Letterbox slide time", m_fLetterBoxOpenTime, 0, 0.0f, 1e38f)->SetHelpText("The number of seconds to take opening the letterbox.");
	GetScriptDef()->Prop_AddFlt("Letterbox close time", m_fLetterBoxCloseTime, 0, 0.0f, 1e38f)->SetHelpText("The number of seconds to take closing the letterbox.");
	GetScriptDef()->Prop_AddFlt("Letterbox Closed Screen Percentage", m_fLetterBoxClosePercentage, 0, 0.0f, 1e38f)->SetHelpText("The percentage of screen height each half of the letterbox will take up.");
	GetScriptDef()->Prop_AddDrp("Skip Mode", m_nSkipMode, 0, s_dSkipModeDesc, 6)->SetHelpText("What mechanism to use to skip this cutscene.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddBool("Fade Upon Skip", m_bFadeUponSkip, 0)->SetHelpText("If TRUE, the screen will fade in and out upon skipping this cutscene.");
	GetClassScriptDef()->Prop_AddFlt("Fade Time", m_fadeTime, 0, -1e38f, 1e38f);
	GetClassScriptDef()->Prop_AddClr("Fade Color", m_fadeColor, 0);
	GetClassScriptDef()->Prop_AddInt("Hold Fade Ticks", m_numHoldFadeTicks, 0, 0, 0x7fffffff);
	GetScriptDef()->Prop_AddInstPtr("Only skip when segment is loaded", m_pAllowSkipWhenStreamGroupIsLoaded, 0)->SetHelpText("Some cinematics should only be able to skip when a certain segment is loaded, else the player will see undesirables.  Point this to a required-load segment, and the user won't be able to skip until it is loaded");
	GetScriptDef()->Prop_AddDrp("Fade Player Held Item", m_playerItemFadeMode, 0, s_dPlayerItemFadeMode, 5)->SetHelpText("How to deal with any items in buffy's hand during cinematic.");
	GetScriptDef()->Prop_AddInstPtr("Map Trigger", m_pMapTrigger, 0)->SetHelpText("The IMapTrigger entity to trigger when this cutscene is skipped.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddInstPtr("Setup Object", m_pSetupObject, 0)->SetHelpText("The instance to send a cinematic trigger to when this cutscene is skipped.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddStr("Setup Sequence", m_strSetupSequence, 0)->SetHelpText("The name of the sequence to start on the Setup Object.");
	GetScriptDef()->Prop_AddInstPtrList("Trigger Upon Skip", m_dTriggerUponSkip, 16, 0)->SetHelpText("These items will be immediately triggered at the start of cutscene skipping.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddBool("Stop if Triggered", m_bStopWhenTriggered, 0)->SetHelpText("When this property is true, a trigger event will stop this cutscene if it is running.");
	GetScriptDef()->Prop_AddInstPtr("Character With Item For Player", m_pCharWithItemForPlayer, 0)->SetHelpText("For Buffy to fix some bad cinematics.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddBool("Allow Combat?", m_bAllowCombat, 0)->SetHelpText("If TRUE, ai combat continues.");
}
// Shows the cutscene icon in the editor, with links to the objects that a skip will trigger.
void ICutscene::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1075ec10
{
	IEntity::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataSprite("Cutscene", 32.0f));
	if (m_nSkipMode == 2 && m_pSetupObject)
	{
		dList.Add(new TInstRenderDataLink(this, m_pSetupObject, TRGB(0.5f, 0.0f, 1.0f), true, 1.0f, false));
	}
	if (m_nSkipMode == 1 && m_pMapTrigger)
	{
		dList.Add(new TInstRenderDataLink(this, m_pMapTrigger, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
	for (int i = 0; i < m_dTriggerUponSkip.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dTriggerUponSkip[i], TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
}












// Registers the cutscene with the cinematics manager. If a skip should load a level but no map trigger is set,
// the last map trigger in the "Trigger Upon Skip" list is taken off that list and used for it.
bool ICutscene::Init() // FUNCTION: SHH 0x1075f1f0
{



	if (!m_pMapTrigger && m_nSkipMode == 1) // Load Level
	{
		for (int i = m_dTriggerUponSkip.Length() - 1; i >= 0; --i)
		{
			IMapTrigger* pMapTrigger = rtti_cast<IMapTrigger>(m_dTriggerUponSkip[i]);
			if (pMapTrigger)
			{
				Log(TString("ICutscene(%d) : Moving map trigger from trigger list to my 'Map Trigger' property.", GetID()));

				m_pMapTrigger = pMapTrigger;
				m_dTriggerUponSkip.Remove(i);
				break;
			}
		}
	}

	if (IEntity::Init())
	{
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->RegisterCutscene(this);

		return true;
	}

	return false;
}

// Starts a cutscene that waited for the HUD. If another screen opens, returns to the HUD or skips the cutscene.
void ICutscene::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1075f3d0
{
	if (m_bPendingTrigger)
	{
		_UI::IUIManager* pUIManager = _UI::IUIManager::Instance();
		if (pUIManager->GetScreenList()->GetCurrentScreen()->GetName() == TIDStringLiteral("HUD"))
		{
			m_bPendingTrigger = false;
			Trigger();
		}
		return;
	}

	if (m_nState == CUTSCENE_PLAYING)
	{
		_UI::IUIManager* pUIManager = _UI::IUIManager::Instance();
		if (pUIManager->GetScreenList()->GetCurrentScreen()->GetName() != TIDStringLiteral("HUD"))
		{
			_UI::TUIController* pController = pUIManager->GetScreenList()->GetCurrentScreen()->GetController("SwitchToHUD");
			if (pController)
				pController->Trigger(0);
			else
				SkipCutscene();
		}
	}

	if (m_nTicksUntilStop > 0)
	{
		--m_nTicksUntilStop;
		if (m_nTicksUntilStop == 0)
		{
			m_bDelayStop = false;
			DoStop(true);
		}
	}

	if (m_nState == CUTSCENE_PLAYING)
	{
	}
	else if (m_nState == CUTSCENE_SKIPPING)
	{
		if (m_nSkipMode == 4)
		{
			--m_nTicksUntilStop;
			if (m_nTicksUntilStop <= 0)
				DoStop(true);
		}
	}
}
// Returns false only for a director that must not play while the player is dead.
bool L_PlayIfPlayerIsDead(IObject* obj) // FUNCTION: SHH 0x1075f780 // The director cast's retail call boundary awaits matching.
{
	IDirector* pDirector = rtti_cast<IDirector>(obj);
	if (pDirector)
		return pDirector->PlayIfPlayerIsDead();
	return true;
}
// Starts the cutscene once the HUD is up, or stops a running one if set to. A dead player can prevent both.
void ICutscene::Trigger() // FUNCTION: SHH 0x1075f7c0
{
	static bool s_bPauseHack = false;
	if (s_bPauseHack)
	{
		_UI::IUIManager* pManager = _UI::IUIManager::Instance();
		_UI::TUIController* pPauseController = pManager->GetScreenList()->GetCurrentScreen()->GetController("SwitchToPauseScreen");
		if (pPauseController)
			pPauseController->Trigger(0);
	}

	_UI::IUIManager* pUIManager = _UI::IUIManager::Instance();
	if (pUIManager->GetScreenList()->GetCurrentScreen()->GetName() != TIDStringLiteral("HUD"))
	{
		m_bPendingTrigger = true;
		return;
	}

	if (TGO::GetPlayer() && TGO::GetPlayer()->m_health.current <= 0.0f)
	{
		for (int i = 0; i < m_dPassthroughTrigger.Length(); ++i)
		{
			if (!L_PlayIfPlayerIsDead(m_dPassthroughTrigger[i]))
				return;
		}
	}

	switch (m_nState)
	{
	case CUTSCENE_STOPPED:
		DoStart();
		break;
	case CUTSCENE_PLAYING:
	case CUTSCENE_SKIPPING:
		if (m_bStopWhenTriggered)
			DoStop(true);
		break;
	}
}
bool ICutscene::StreamingEnabledSkip() // FUNCTION: SHH 0x1075fa10 // The instance-pointer and streaming state checks await matching.
{
	if (!m_pAllowSkipWhenStreamGroupIsLoaded)
		return true;
	int groupIndex = IStandard->base.pIF->pStreamMgr->GetStreamGroupIndexFromGroupName(m_pAllowSkipWhenStreamGroupIsLoaded->m_instanceName);

	if (groupIndex >= 0)
	{
		TStreamGroupState state = IStandard->base.pIF->pStreamMgr->GetStreamGroupStateByIndex(groupIndex);

		if (state == STREAM_INMEMORY)
			return true;
	}

	return false;
}
// Stops the cutscene if it is playing or being skipped.
void ICutscene::UnTrigger() // FUNCTION: SHH 0x1075fac0 // The switch lowering and virtual call need byte verification.
{
	switch (m_nState)
	{
	case CUTSCENE_PLAYING:
	case CUTSCENE_SKIPPING:
		DoStop(true);
		break;
	}
}

// Ends the current cutscene's hold on the HUD and controls but lets its cinematics run on. Returns false if
// there is no current cutscene.
bool ICutscene::StopCutsceneButDontStopCin() // FUNCTION: SHH 0x1075fb00
{
	if (s_pCurrent)
	{
		s_pCurrent->DoStop(false);
		return true;
	}

	return false;
}
void ICutscene::DoStart() // FUNCTION: SHH 0x1075fb30
{
	if (TGO::PlayCinematics())
	{
		s_bAllowCombat = m_bAllowCombat;
		s_bLastCutsceneWasSkipped = false;
		SetCurrent(this);

		// The flag names are inferred from their effects.
		enum { CUTSCENE_HIDE_HUD = 0x1, CUTSCENE_USE_LETTERBOX = 0x2 };
		if (m_aFlags & CUTSCENE_HIDE_HUD)
			TGO::EnableHUD(false);
		if (m_aFlags & CUTSCENE_USE_LETTERBOX)
			static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(true, m_fLetterBoxCloseTime, m_fLetterBoxClosePercentage);

		TArray<IObject*> players;
		TGCoreInterface::GetGCoreInterface()->Query_Players(players);
		for (int i = 0; i < players.Length(); ++i)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(players[i]);
			if (pCharacter)
			{
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(
					static_cast<unsigned char>(pCharacter->inputId), true, true);
			}
		}

		m_nState = CUTSCENE_PLAYING;
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Event_CutsceneStart(this);
		m_fElapsed = 0.0f;
		UpdateHeldItem(true);
	}
}









// Ends the cutscene: brings back the HUD, the player's controls and the held item, and opens the letterbox.
// During a skip that is still running its directors, the stop is put off for two ticks. With
// bStopUnderlyingCinematic false, it stays the current cutscene and nobody is told that it stopped.
void ICutscene::DoStop(bool bStopUnderlyingCinematic) // FUNCTION: SHH 0x1075fcd0
{
	if (m_bDelayStop)
	{
		m_nTicksUntilStop = 2;
		return;
	}

	s_bAllowCombat = false;


	unsigned int nSkipMode = m_nSkipMode;
	if (IStandard->base.pIF->pDynamicParams->ffAllCinematics)
	{
		nSkipMode = CUTSCENE_SKIP_FAST_FORWARD;
	}
	if (m_nState == CUTSCENE_SKIPPING)
	{
		switch (nSkipMode)
		{
		case CUTSCENE_SKIP_FAST_FORWARD:
			TGO::TimeScalePop(0);
			break;
		}
	}

	enum { CUTSCENE_HIDE_HUD = 0x1, CUTSCENE_USE_LETTERBOX = 0x2 };
	if (m_aFlags & CUTSCENE_HIDE_HUD)
		TGO::EnableHUD(true);
	if (m_aFlags & CUTSCENE_USE_LETTERBOX)
	{
		static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(false, m_fLetterBoxOpenTime, 0.217f);
	}

	if (TCommandManager::GetSingleton())
	{

		TArray<IObject*> players;
		TGCoreInterface::GetGCoreInterface()->Query_Players(players);
		for (int i = 0; i < players.Length(); ++i)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(players[i]);
			if (pCharacter)
			{
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream(static_cast<unsigned char>(pCharacter->inputId), true);
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(static_cast<unsigned char>(pCharacter->inputId), false, true);
			}
		}
	}

	m_nState = CUTSCENE_STOPPED;



	if (bStopUnderlyingCinematic)
	{
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Event_CutsceneStop(this);
		s_pCurrent = 0;
	}

	UpdateHeldItem(false);

















	IEngine()->Input()->UnBlockAllDevices();
}
// Fades out or packs away the player's held item when a cutscene starts. Only a faded item returns at the end.
void ICutscene::UpdateHeldItem(bool bFadeDown) // FUNCTION: SHH 0x1075ff00
{
	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (!pPlayer)
		return;
	IPickup* pHeldItem = pPlayer ? pPlayer->Inventory()->HeldItem() : 0;
	if (m_playerItemFadeMode == 0)
		return;
	if (!bFadeDown)
		pPlayer->Inventory()->FadeControlled(false);
	if (pPlayer && pHeldItem)
	{
		if (!m_bRestoreHeldItem && !bFadeDown)
		{
			if (!pHeldItem->CanPack(pPlayer))
			{
				pPlayer->Inventory()->Drop(pHeldItem);
				pHeldItem->Ghost();
				pHeldItem->SetOwner(0);
			}
			else
			{
				pPlayer->Inventory()->ToggleHeld(true);
			}
			return;
		}

		switch (m_playerItemFadeMode)
		{
		case 2:
			if (bFadeDown)
			{
				pPlayer->Inventory()->FadeControlled(true);
				pHeldItem->FadeDown(1.8f);
			}
			else
			{
				pHeldItem->FadeUp(1.0f, 0);
			}
			break;
		case 1:
			if (bFadeDown)
			{
				pPlayer->Inventory()->FadeControlled(true);
				pHeldItem->FadeDown(-1.0f);
			}
			else
			{
				pHeldItem->FadeUp(-1.0f, 0);
			}
			break;
		case 3:
		case 4:
			if (!pHeldItem->CanPack(pPlayer))
			{
				Warning(WARNING_Programming, TString("Item %s was supposed to be packed but player is holding an unpackable item - fading instead.", pHeldItem->GetScriptName()));
				if (bFadeDown)
				{
					pPlayer->Inventory()->FadeControlled(true);
					if (m_playerItemFadeMode == 4)
						pHeldItem->FadeDown(-1.0f);
					else
						pHeldItem->FadeDown(1.8f);
				}
				else
				{
					pPlayer->Inventory()->FadeControlled(false);
					if (m_playerItemFadeMode == 4)
						pHeldItem->FadeUp(-1.0f, 0);
					else
						pHeldItem->FadeUp(1.0f, 0);
				}
			}
			else if (bFadeDown)
			{
				Log(TString("ICutScene was set to pack item %s, so it will not be restored to player's hand.", pHeldItem->GetScriptName()));
				pPlayer->Inventory()->ToggleHeld(m_playerItemFadeMode == 4);
			}
			break;
		}
	}
}





// Hides the held item again if a cutscene is running. Meant for use after the inventory has been loaded.
void ICutscene::UpdateAfterInventorySerialization() // FUNCTION: SHH 0x107603a0
{
	if (s_pCurrent)
		s_pCurrent->UpdateHeldItem(true);
}
// Stops the cinematics that began after the cutscene did, except those that a director is running.
void ICutscene::HaltCinematics() // FUNCTION: SHH 0x107603d0
{


	TArraySorted<TCinematicInfo, IObject*> dInfo;
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetCinematicsInfo(dInfo);
	for (int ii = dInfo.Length() - 1; ii >= 0; --ii)
	{
		IObject* pObject;
		TCinematicInfo aInfo = dInfo.Get(ii, pObject);
		if (!aInfo.bRunningBeforeCurrentCutscene && pObject->Cine_GetState() != CINESTATE_DIRECTOR_PLAYING)
		{
			pObject->Cine_Play(CINESTATE_STOP, false);
		}
	}
}
// Skips the cutscene as its skip mode says. Returns false if directors must still run to their end.
bool ICutscene::DoSkip() // FUNCTION: SHH 0x107604b0
{
	s_bLastCutsceneWasSkipped = true;
	unsigned int nSkipMode = m_nSkipMode;
	if (IStandard->base.pIF->pDynamicParams->ffAllCinematics)
	{
		nSkipMode = CUTSCENE_SKIP_FAST_FORWARD;
	}
	if (nSkipMode == 0)
		return true;

	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(false);
	m_nState = CUTSCENE_SKIPPING;

	for (int i = m_dTriggerUponSkip.Length() - 1; i >= 0; --i)
	{
		SendTrigger(m_dTriggerUponSkip[i], false);
	}

	switch (nSkipMode)
	{
	case 4:
		TGO::Interface_DialogueEngine()->SkipDialog(false);
		HaltCinematics();
		m_nTicksUntilStop = 1;
		break;
	case 2:
		if (m_pSetupObject)
		{
			HaltCinematics();
			IObject::GlobalSendTrigger(m_pSetupObject, false, this, true, &m_strSetupSequence, false);
			DoStop(true);
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("ICutscene '%s''s Setup Object property is blank.", m_instanceName.ToCharPtr()));
		}
		break;
	case 1:
		if (m_pMapTrigger)
		{
			HaltCinematics();
			DoStop(true);
			m_pMapTrigger->DoMapChange();
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("ICutscene '%s''s Map Trigger property is blank.", m_instanceName.ToCharPtr()));
		}
		break;
	case 5:
		{
			TArraySorted<TCinematicInfo, IObject*> dInfo;
			static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetCinematicsInfo(dInfo);
			m_bDelayStop = true;
			bool bDone = true;
			for (int i = 0; i < dInfo.Length(); ++i)
			{
				IObject* pObject;
				IDirector* pDirector;
				TCinematicInfo aInfo = dInfo.Get(i, pObject);
				if (!aInfo.bRunningBeforeCurrentCutscene)
				{
					pDirector = rtti_cast<IDirector>(pObject);
					if (pDirector)
					{
						pDirector->ElapseToEnd();
						bDone = false;
					}
				}
			}
			TGO::Interface_DialogueEngine()->SkipDialog(true);
			return bDone;
		}
	case 3:
		break;
	}
	return true;
}
































// Pauses the cinematics that the current cutscene started.
void ICutscene::Pause() // FUNCTION: SHH 0x10760940
{
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(true);
}
// Resumes the cinematics that the current cutscene started.
void ICutscene::UnPause() // FUNCTION: SHH 0x10760970
{
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(false);
}




// FUNCTION: SHH 0x10761670 ??_EICutscene@@UAEPAXI@Z



struct TRTTI;

// FUNCTION: SHH 0x107616b0 ??1?$IInstancePtr@UIMapTrigger@@@@QAE@XZ
// FUNCTION: SHH 0x10761780 ??$rtti_cast@UIMapTrigger@@@@YAPAUIMapTrigger@@PAUTRTTI@@@Z




// FUNCTION: SHH 0x107617f0 ?CreateInstance@?$TScriptDefTemplate@UICutscene@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10761970 ?GetTypeInfo@?$TScriptDefTemplate@UICutscene@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107619a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICutscene@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10761b40 ??_G?$TScriptDefTemplate@UICutscene@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107616c0 ??$Prop_AddInstPtr@UIMapTrigger@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIMapTrigger@@@@G@Z

