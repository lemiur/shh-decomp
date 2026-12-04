#include "ICutscene.h"
#include "IMapTrigger.h"
#include "InstanceManager.h"
#include "StdRTTI.h"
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

enum { CUTSCENE_SKIP_FAST_FORWARD = 3 };







ICutscene* ICutscene::s_pCurrent; // GLOBAL: SHH 0x11aa1758
bool ICutscene::s_bLastCutsceneWasSkipped; // GLOBAL: SHH 0x11aa175c
bool ICutscene::s_bAllowCombat; // GLOBAL: SHH 0x11aa175d








INSTANCE_IMPLEMENT(ICutscene, IEntity) // FUNCTION: SHH 0x1075dfa0 // FUNCTION: SHH 0x1075dfb0 // FUNCTION: SHH 0x1075dfc0 // FUNCTION: SHH 0x1075dfd0 // FUNCTION: SHH 0x1075dfe0






const char* ICutscene::GetSkipModeName(unsigned int nSkipMode) // FUNCTION: SHH 0x1075e020 // The table relocation and byte-count bounds check await matching.
{
	if (nSkipMode < sizeof(s_dSkipModeDesc)) // BUG: The original uses the table's byte size as the index limit.
		return s_dSkipModeDesc[nSkipMode];
	return 0;
}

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

bool ICutscene::IsCurrentSkipping() // FUNCTION: SHH 0x1075e090
{


	bool bSkipping = false;

	if (s_pCurrent)
		bSkipping = s_pCurrent->m_nState == CUTSCENE_SKIPPING;

	return bSkipping;
}


bool ICutscene::IsCurrentFastForwarding() // FUNCTION: SHH 0x1075e0c0 // The dynamic-parameter and skip-mode checks await matching.
{


	bool bFastForwarding = false;

	if (s_pCurrent && s_pCurrent->m_nState == CUTSCENE_SKIPPING)
		bFastForwarding = IStandard->base.pIF->pDynamicParams->ffAllCinematics || s_pCurrent->m_nSkipMode == CUTSCENE_SKIP_FAST_FORWARD;

	return bFastForwarding;
}

unsigned int ICutscene::GetCurrentSkipMode() // FUNCTION: SHH 0x1075e130
{


	unsigned int nSkipMode = 0;

	if (s_pCurrent && s_pCurrent->m_nState == CUTSCENE_SKIPPING)
		nSkipMode = s_pCurrent->m_nSkipMode;

	return nSkipMode;
}


bool ICutscene::SkipCutscene() // FUNCTION: SHH 0x1075e170
{
	if (s_pCurrent && s_pCurrent->m_nState == CUTSCENE_PLAYING)
		return s_pCurrent->DoSkip();

	return true;
}














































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
































bool L_PlayIfPlayerIsDead(IObject* obj) // FUNCTION: SHH 0x1075f780 // The director cast's retail call boundary awaits matching.
{
	IDirector* pDirector = rtti_cast<IDirector>(obj);
	if (pDirector)
		return pDirector->PlayIfPlayerIsDead();
	return true;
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












void ICutscene::DoStop(bool bStopUnderlyingCinematic) // STUB: SHH 0x1075fcd0 // Retail spills the interface pointer before Input(), 4 more frame bytes; the inline that does so is not recovered.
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

















	IStandard->base.pIF->Input()->UnBlockAllDevices();
}
























































































void ICutscene::UpdateAfterInventorySerialization() // FUNCTION: SHH 0x107603a0
{
	if (s_pCurrent)
		s_pCurrent->UpdateHeldItem(true);
}

void ICutscene::HaltCinematics() // STUB: SHH 0x107603d0 // The sorted-array teardown and inline Cine_GetState accessor differ.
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
















































































































void ICutscene::Pause() // FUNCTION: SHH 0x10760940
{
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(true);
}

void ICutscene::UnPause() // FUNCTION: SHH 0x10760970
{
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(false);
}




// FUNCTION: SHH 0x10761670 ??_EICutscene@@UAEPAXI@Z



struct TRTTI;

// FUNCTION: SHH 0x107616b0 ??1?$IInstancePtr@UIMapTrigger@@@@QAE@XZ
// FUNCTION: SHH 0x10761780 ??$rtti_cast@UIMapTrigger@@@@YAPAUIMapTrigger@@PAUTRTTI@@@Z

template IInstancePtr<IMapTrigger>::~IInstancePtr();
template IMapTrigger* rtti_cast<IMapTrigger>(TRTTI*);

// FUNCTION: SHH 0x107617f0 ?CreateInstance@?$TScriptDefTemplate@UICutscene@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10761970 ?GetTypeInfo@?$TScriptDefTemplate@UICutscene@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107619a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICutscene@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10761b40 ??_G?$TScriptDefTemplate@UICutscene@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107616c0 ??$Prop_AddInstPtr@UIMapTrigger@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIMapTrigger@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IMapTrigger>(const char*, IInstancePtr<IMapTrigger>&, unsigned short);
