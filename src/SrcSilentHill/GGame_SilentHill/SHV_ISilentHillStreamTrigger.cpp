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
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#undef GetObject


INSTANCE_IMPLEMENT(ISilentHillStreamTrigger, ITrigger) // FUNCTION: SHH 0x10ee0100 // FUNCTION: SHH 0x10ee0110 // FUNCTION: SHH 0x10ee0120 // FUNCTION: SHH 0x10ee0130 // FUNCTION: SHH 0x10ee0140









ISilentHillStreamTrigger::ISilentHillStreamTrigger() // FUNCTION: SHH 0x10ee0180
	: m_pCurrentStreamGroup(0), m_pInitialStreamGroup(0), m_iCurrentGroupIndex(-1), m_elapsedSinceStateChange(0.0f), m_eState(STS_None)
{
	managerFlags |= 0x400;
	m_fadeInControllerName = TIDStringLiteral("StreamingScreenFadeIn");
	m_fadeOutControllerName = TIDStringLiteral("StreamingScreenFadeOut");
}

bool ISilentHillStreamTrigger::Init() // FUNCTION: SHH 0x10ee0320
{
	if (!Parent::Init())
		return false;
	return true;

}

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






int ISilentHillStreamTrigger::GetStreamGroupIndex() const // FUNCTION: SHH 0x10ee05b0
{
	if (m_pCurrentStreamGroup)
		return m_pCurrentStreamGroup->m_index;

	return -1;
}

void ISilentHillStreamTrigger::StartFadeOut() // STUB: SHH 0x10ee05f0 // Retail inlines the foreground screen at +0xAC. The shared screen-list layout places it at +0xB0.
{
	_UI::TUIController* pController = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetForegroundScreen()->GetController(m_fadeOutControllerName);

	if (pController)
		pController->Trigger(0);

	m_eState = STS_FadingOut;
	m_elapsedSinceStateChange = 0.0f;
}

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

void ISilentHillStreamTrigger::StartStreamGroupLoading() // STUB: SHH 0x10ee0730 // Retail allocates eight frame bytes and this body needs four. The extra slot has no proven source.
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

void ISilentHillStreamTrigger::StartStreamGroupPostLoading() // STUB: SHH 0x10ee0810 // Retail allocates eight frame bytes and this body needs four. The extra slot has no proven source.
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

void ISilentHillStreamTrigger::StartFadeIn() // STUB: SHH 0x10ee08a0 // The shared screen-list foreground pointer is four bytes late. Local spill order also differs.
{


	if (TGO::Time_GetModifiedElapsed() <= 0.0f)
		return;

	int triggerIndex = 0;
	for (const int triggerCount = m_dTriggerWhenComplete.Length(); triggerIndex < triggerCount; ++triggerIndex)
	{
		if (m_dTriggerWhenComplete[triggerIndex])
			GlobalSendTrigger(m_dTriggerWhenComplete[triggerIndex], false, 0, false, 0, false);
	}

	_UI::TUIController* pController = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->GetForegroundScreen()->GetController(m_fadeInControllerName);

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


// void ISilentHillStreamTrigger::Prop_Serialize() // STUB: SHH 0x10ee0a70 // Resolve the registration labels and property help strings.































// void ISilentHillStreamTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10ee0c10 // Reconstruct the editor render-data and mesh transforms.

































const char* ISilentHillStreamTrigger::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10ee1390
{
	return "movieplayer";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee1980 ??_GISilentHillStreamTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee19c0 ??1ISilentHillStreamTrigger@@UAE@XZ
// FUNCTION: SHH 0x10ee1fa0 ??_G?$TScriptDefTemplate@UISilentHillStreamTrigger@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10ee1aa0 ??$Prop_AddInstPtrList@UIStreamGroup@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@FG@Z
template TProperty* TScriptDef::Prop_AddInstPtrList<IStreamGroup>(const char*, TArray<IInstancePtr<IStreamGroup> >&, short, unsigned short);
// FUNCTION: SHH 0x10ee1b60 ?At@?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@QAEAAU?$IInstancePtr@UIStreamGroup@@@@H@Z
template IInstancePtr<IStreamGroup>& TArray<IInstancePtr<IStreamGroup> >::At(int);
// FUNCTION: SHH 0x10ee1c50 ?CreateInstance@?$TScriptDefTemplate@UISilentHillStreamTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillStreamTrigger>::CreateInstance();
// FUNCTION: SHH 0x10ee1dd0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillStreamTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillStreamTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10ee1e00 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillStreamTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillStreamTrigger>::CreateDefaultInstance();
