#include "RenderAPI.h"
#include "SHV_ISilentHillStreamTrigger.h"
#include "InstanceManager.h"
#include "IStreamGroup.h"
#include "StdDynArray.hpp"
#include "SHV_ISilentHillGuiManager.h"
#include "GOTypes.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "GO.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "SHV_CharClassNames.h"
#undef GetObject
INSTANCE_IMPLEMENT(ISilentHillStreamTrigger, ITrigger) // FUNCTION: SHH 0x10ee0100 // FUNCTION: SHH 0x10ee0110 // FUNCTION: SHH 0x10ee0120 // FUNCTION: SHH 0x10ee0130 // FUNCTION: SHH 0x10ee0140








// Starts idle, with the names of the UI's standard streaming fades.
ISilentHillStreamTrigger::ISilentHillStreamTrigger() // FUNCTION: SHH 0x10ee0180
	: m_pCurrentStreamGroup(0), m_pInitialStreamGroup(0), m_iCurrentGroupIndex(-1), m_elapsedSinceStateChange(0.0f), m_eState(STS_None)
{
	managerFlags |= 0x400;
	m_fadeInControllerName = TIDStringLiteral("StreamingScreenFadeIn");
	m_fadeOutControllerName = TIDStringLiteral("StreamingScreenFadeOut");
}
// Sets up the base trigger and returns whether that worked.
bool ISilentHillStreamTrigger::Init() // FUNCTION: SHH 0x10ee0320
{
	if (!Parent::Init())
		return false;
	return true;

}
// Blocks UI input and starts the fade out, unless a streaming sequence is already running.
void ISilentHillStreamTrigger::Trigger() // FUNCTION: SHH 0x10ee0340
{
	Parent::Trigger();
	if (m_eState != STS_None)
		return;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInputEnabled(false);
	m_iCurrentGroupIndex = -1;
	m_pCurrentStreamGroup = m_pInitialStreamGroup;
	StartFadeOut();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);




}
// Steps through the sequence: fade out, load the stream groups one by one, and fade in again.
void ISilentHillStreamTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ee03c0
{
	Parent::Tick(params);



	m_elapsedSinceStateChange = m_elapsedSinceStateChange + static_cast<double>(params.elapsed);

	switch (m_eState)
	{
	case STS_FadingOut:
		if (m_elapsedSinceStateChange > 2.0)
		{
			StartStreamGroupPreLoading();
			break;
		}
		break;

	case STS_PreLoading:
		StartStreamGroupLoading();
		break;

	case STS_Loading:
		if (m_elapsedSinceStateChange > 2.0)
		{
			if (m_pCurrentStreamGroup)
			{
				IStreamGroup* pGroup = m_pCurrentStreamGroup;
				if (IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(pGroup->m_index))
				{
					StartStreamGroupPostLoading();
					break;
				}
			}
			if (m_pCurrentStreamGroup == 0)
			{
				StartStreamGroupPostLoading();
				break;
			}
		}
		break;

	case STS_PostLoading:
		++m_iCurrentGroupIndex;
		if (m_iCurrentGroupIndex < m_dAdditionalStreamGroups.Length())
		{
			m_pCurrentStreamGroup = m_dAdditionalStreamGroups[m_iCurrentGroupIndex];
			StartStreamGroupLoading();
			break;
		}

		StartFadeIn();

		break;

	case STS_FadingIn:
		if (m_elapsedSinceStateChange > 2.0)
			FinishProcess();
		break;
	}

}





// Returns the index of the current stream group, or -1 if there is none.
int ISilentHillStreamTrigger::GetStreamGroupIndex() const // FUNCTION: SHH 0x10ee05b0
{
	if (m_pCurrentStreamGroup)
		return m_pCurrentStreamGroup->m_index;

	return -1;
}
// Starts the UI fade that hides the screen.
void ISilentHillStreamTrigger::StartFadeOut() // FUNCTION: SHH 0x10ee05f0
{
	_UI::TUIController* pController = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetCurrentScreen()->GetController(m_fadeOutControllerName);

	if (pController)
		pController->Trigger(0);

	m_eState = STS_FadingOut;
	m_elapsedSinceStateChange = 0.0f;
}
// Triggers the objects that are set to react to the start of loading.
void ISilentHillStreamTrigger::StartStreamGroupPreLoading() // FUNCTION: SHH 0x10ee0670
{
	m_eState = STS_PreLoading;
	m_elapsedSinceStateChange = 0.0f;

	int triggerIndex = 0;
	for (const int triggerCount = m_dTriggerWhenStart.Length(); triggerIndex < triggerCount; ++triggerIndex)
	{
		if (m_dTriggerWhenStart[triggerIndex])
			GlobalSendTrigger(m_dTriggerWhenStart[triggerIndex], false, 0, false, 0, false);
	}
}
// Triggers the current stream group. Meanwhile freezes the game and draws only the UI and debug lists.
void ISilentHillStreamTrigger::StartStreamGroupLoading() // FUNCTION: SHH 0x10ee0730
{
	if (m_pCurrentStreamGroup)
		GlobalSendTrigger(m_pCurrentStreamGroup, false, 0, false, 0, false);

	TGO::OverrideFreezeState(true, false, false, false);

	TRndScene::DisableAllActiveLists();
	TRndScene::SetActive(TRndScene::Get3DDebugList(), true);
	TRndScene::SetActive(TRndScene::Get2DDebugList(), true);
	TRndScene::SetActive(TRndScene::GetDefaultUI2DListID(), true);
	TRndScene::SetActive(TRndScene::GetDefaultUI3DListID(), true);
	TRndScene::SetActive(TRndScene::GetDefaultUI2DPost3DListID(), true);

	m_eState = STS_Loading;
	m_elapsedSinceStateChange = 0.0f;
}
// Ends the freeze and draws the whole scene again after a stream group has been loaded.
void ISilentHillStreamTrigger::StartStreamGroupPostLoading() // FUNCTION: SHH 0x10ee0810
{
	TGO::ResumeFreezeState();

	TRndScene::RestoreAllActiveLists();
	TRndScene::SetActive(TRndScene::Get3DDebugList(), true);
	TRndScene::SetActive(TRndScene::Get2DDebugList(), true);
	TRndScene::SetActive(TRndScene::GetDefaultUI2DListID(), true);
	TRndScene::SetActive(TRndScene::GetDefaultUI3DListID(), true);
	TRndScene::SetActive(TRndScene::GetDefaultUI2DPost3DListID(), true);

	m_eState = STS_PostLoading;
	m_elapsedSinceStateChange = 0.0f;
}
// Triggers the completion objects and starts the fade in. Does nothing while game time stands still.
void ISilentHillStreamTrigger::StartFadeIn() // FUNCTION: SHH 0x10ee08a0
{


	if (TGO::Time_GetModifiedElapsed() <= 0.0f)
		return;

	for (int i = 0, listLength = m_dTriggerWhenComplete.Length(); i < listLength; ++i)
	{
		if (m_dTriggerWhenComplete[i])
			GlobalSendTrigger(m_dTriggerWhenComplete[i], false, 0, false, 0, false);
	}

	_UI::TUIController* pController = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetCurrentScreen()->GetController(m_fadeInControllerName);

	if (pController)
		pController->Trigger(0);

	m_eState = STS_FadingIn;
	m_elapsedSinceStateChange = 0.0f;
}
void ISilentHillStreamTrigger::FinishProcess() // FUNCTION: SHH 0x10ee09b0
{
	m_eState = STS_None;
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);

	// Retail sends the fade-out completion list again when the process finishes.
	int triggerIndex = 0;
	for (const int triggerCount = m_dTriggerWhenFadeOutComplete.Length(); triggerIndex < triggerCount; ++triggerIndex)
	{
		if (m_dTriggerWhenFadeOutComplete[triggerIndex])
			GlobalSendTrigger(m_dTriggerWhenFadeOutComplete[triggerIndex], false, 0, false, 0, false);
	}
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInputEnabled(true);
}

// Exposes the stream groups to load, the objects to trigger at each stage and the names of the fades.
void ISilentHillStreamTrigger::Prop_Serialize() // FUNCTION: SHH 0x10ee0a70
{
	Parent::Prop_Serialize();

	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;

	pProperty = pDef->Prop_AddInstPtr("Stream Group", m_pInitialStreamGroup, 0);
	pProperty->SetHelpText("The IStreamGroup to Trigger.  Note that if this is not set, we'll still behave like we're loading one, for consistency's sake.");

	pProperty = pDef->Prop_AddInstPtrList("Additional Stream Groups", m_dAdditionalStreamGroups, 64, 0);
	pProperty->SetHelpText("The IStreamGroups to Trigger.  Note that if this is not set, we'll still behave like we're loading one, for consistency's sake.");

	pProperty = pDef->Prop_AddInstPtrList("Trigger When Start", m_dTriggerWhenStart, 255, 0);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The objects to trigger when the streaming group starts loading.");

	pProperty = pDef->Prop_AddInstPtrList("Trigger When Complete", m_dTriggerWhenComplete, 255, 0);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The objects to trigger when the streaming group is finished loading but before the black screen fades out.");

	pProperty = pDef->Prop_AddInstPtrList("Trigger When Fade Out Complete", m_dTriggerWhenFadeOutComplete, 255, 0);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The objects to trigger when the streaming group is finished loading and the black screen fades out.");

	pProperty = pDef->Prop_AddIDStr("Fade Out Controller Name", m_fadeOutControllerName, 0);
	pProperty->SetHelpText("The name of the UI Controller to Trigger when fading out.  Leave as default unless special behavior is desired.");

	pProperty = pDef->Prop_AddIDStr("Fade In Controller Name", m_fadeInControllerName, 0);
	pProperty->SetHelpText("The name of the UI Controller to Trigger when fading in.  Leave as default unless special behavior is desired.");
}
// Draws blue links to the stream groups and green ones to the start and completion objects.
void ISilentHillStreamTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10ee0c10
{
	Parent::SlayEd_QueryDrawInfo(dList);

	if (m_pInitialStreamGroup)
	{
		dList.Add(new TInstRenderDataLink(this, m_pInitialStreamGroup, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}

	for (short i = 0, listLength = m_dAdditionalStreamGroups.Length(); i < listLength; ++i)
	{
		if (m_dAdditionalStreamGroups[i])
		{
			dList.Add(new TInstRenderDataLink(this, m_dAdditionalStreamGroups[i], TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
		}
	}

	for (int i = 0, listLength = m_dTriggerWhenStart.Length(); i < listLength; ++i)
	{
		if (m_dTriggerWhenStart[i])
		{
			dList.Add(new TInstRenderDataLink(this, m_dTriggerWhenStart[i], TRGB(0.0f, 0.5f, 0.0f), true, 1.0f, false));
		}
	}

	for (int i = 0, listLength = m_dTriggerWhenComplete.Length(); i < listLength; ++i)
	{
		if (m_dTriggerWhenComplete[i])
		{
			dList.Add(new TInstRenderDataLink(this, m_dTriggerWhenComplete[i], TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
		}
	}
}
// Uses the movie player icon in the editor.
const char* ISilentHillStreamTrigger::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10ee1390
{
	return "movieplayer";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee1980 ??_GISilentHillStreamTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee19c0 ??1ISilentHillStreamTrigger@@UAE@XZ
// FUNCTION: SHH 0x10ee1fa0 ??_G?$TScriptDefTemplate@UISilentHillStreamTrigger@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10ee1aa0 ??$Prop_AddInstPtrList@UIStreamGroup@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@FG@Z

// FUNCTION: SHH 0x10ee1b60 ?At@?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@QAEAAU?$IInstancePtr@UIStreamGroup@@@@H@Z

// FUNCTION: SHH 0x10ee1c50 ?CreateInstance@?$TScriptDefTemplate@UISilentHillStreamTrigger@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10ee1dd0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillStreamTrigger@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10ee1e00 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillStreamTrigger@@@@MAEPAUIInstance@@XZ

