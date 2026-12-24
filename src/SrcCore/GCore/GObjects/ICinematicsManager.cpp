// include: c:\slayer\PC
#include "RenderAPI.h"
#include "XMLHeader.h"
#include <Slayer\standard\StdSortedArray.h>
// ICinematicsManager.cpp -- cutscene registration and playback state
#include "ICinematicsManager.h"
#include "GO.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "StdMathInclude.h"
#include "ICharacter.h"
#include "CommandManager.h"
#include "IStreamedCinematicManager.h"
#include "TCinematic.h"
#include "IProjectileManager.h"
#include "ICutscene.h"
INSTANCE_IMPLEMENT(ICinematicsManager, IEntity) // FUNCTION: SHH 0x10758910 // FUNCTION: SHH 0x10758920 // FUNCTION: SHH 0x10758930 // FUNCTION: SHH 0x10758940 // FUNCTION: SHH 0x10758950
// Starts unpaused with no fade active. An elapsed time of -1 means that no cutscene is running.
ICinematicsManager::ICinematicsManager() // FUNCTION: SHH 0x10758990
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_bPaused = false;
	m_nFadeState = FS_None;
	m_fCurrentCutsceneElapsed = -1.0f;
	m_bSkipCommandOnLastTick = false;
	m_holdFadeTicks = 0;
	m_fFadeTimeLeft = 0.0f;
	m_fadeTime = 0.0f;
	m_timerGroup = 18;
}
// Forgets every tracked cinematic object before the normal entity start-up.
bool ICinematicsManager::Init() // FUNCTION: SHH 0x10758ae0
{
	m_dInfo.Reset();
	return IEntity::Init();
}
#include "DialogueEngine.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"

// Returns true on the first tick that the player holds the skip button, unless a fade is on screen. The press
// is then swallowed, so the same button does not also kick, start the game or operate a menu until it is
// released.
bool ICinematicsManager::DoesUserWantToSkip() // FUNCTION: SHH 0x10758b00
{
	if (IsSkipCommandOn() && !m_bSkipCommandOnLastTick)
	{
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
		if (pPlayer)
		{
			TCommandState* pCommandState = NULL;
			enum { COMMAND_KICK = 5, COMMAND_GAME_START = 22, COMMAND_UI_START = 48 };
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream(static_cast<unsigned char>(pPlayer->inputId), true);
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(static_cast<unsigned char>(pPlayer->inputId), GetSkipCommand(), true);





			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(static_cast<unsigned char>(pPlayer->inputId), COMMAND_GAME_START, true);
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(static_cast<unsigned char>(pPlayer->inputId), COMMAND_KICK, true);
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(static_cast<unsigned char>(pPlayer->inputId), COMMAND_UI_START, true);
		}

		return true;
	}

	return false;
}
bool ICinematicsManager::IsSkipCommandOn() // FUNCTION: SHH 0x10758bf0
{
	if (m_fader.IsFading() || m_fader.IsFadedOut())
		return false;








	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (pPlayer && pPlayer->inputId != -1)
	{
		const TCommandState& CommandState = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(static_cast<unsigned char>(pPlayer->inputId), GetSkipCommand(), false, 0);

		if (CommandState.m_Info.m_on)
		{
			return true;
		}
	}
	else
	{
		for (int i = 0; i < INPUT_STREAM_COUNT; i++)
		{
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetActive(static_cast<unsigned char>(i)))
			{
				const TCommandState& CommandState = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(static_cast<unsigned char>(i), GetSkipCommand(), false, 0);
				if (CommandState.m_Info.m_on)
					return true;
			}
		}
	}
	return false;
}
// Returns the input command that skips a cutscene.
unsigned char ICinematicsManager::GetSkipCommand() // FUNCTION: SHH 0x10758d60
{
	enum { SKIP_CUTSCENE = 0x45 };
	return SKIP_CUTSCENE;
}
void ICinematicsManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10758d70
{
	for (int ii = 0; ii < m_dEvent.Length(); ii++)
	{
		m_dEvent.At(ii).fTimeSince += params.elapsed;

		if (m_dEvent[ii].fTimeSince > 20.0f)
		{
			m_dEvent.Remove(ii);
		}
	}

	switch (m_nFadeState)
	{
	case FS_None:
		{
			ICutscene* pCutscene = ICutscene::GetCurrent();

			if (pCutscene)
			{
				m_fCurrentCutsceneElapsed += params.elapsed;

				if (pCutscene->GetSkipMode() && pCutscene->StreamingEnabledSkip() && m_fCurrentCutsceneElapsed > 1.5f && DoesUserWantToSkip())
				{
					if (pCutscene->FadeUponSkip())
					{
						m_fadeColor = pCutscene->FadeColor();
						m_fadeColor.a = 1.0f;
						m_fadeTime = pCutscene->FadeTime();
						m_fader.SetUpFade(m_fadeTime, m_fadeColor);
						m_nFadeState = FS_Hold;
						m_fFadeTimeLeft = m_fadeTime;
					}
					else
					{
						m_fadeTime = 0.0f;
						m_fadeColor = TRGBA::Black();
						m_fadeColor.a = 1.0f;
						ICutscene::SkipCutscene();
						TGO::Interface_DialogueEngine()->SkipDialog(false);
						TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
					}
				}
			}
		}
		break;

	case FS_Hold:
		{
			m_fFadeTimeLeft -= TGO::Time_GetTrueElapsed();

			if (m_fFadeTimeLeft < 0.0f)
			{
				m_nFadeState = FS_Out;
				m_fadeTime = 0.5f;
				m_fFadeTimeLeft = 0.5f;
				m_fadeColor = TRGBA::Black();
				m_holdFadeTicks = 0;

				ICutscene* pCutscene = ICutscene::GetCurrent();
				if (pCutscene)
				{
					ICutscene::SkipCutscene();
					m_fadeTime = pCutscene->FadeTime();
					m_fFadeTimeLeft = m_fadeTime;
					m_fadeColor = pCutscene->FadeColor();
					m_holdFadeTicks = pCutscene->FadeHoldTicks();
				}

				m_fadeColor.a = 0.0f;
				TGO::Interface_DialogueEngine()->SkipDialog(false);
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
			}
			else
			{
				float fadeTime = 0.5f;
				ICutscene* pCutscene = ICutscene::GetCurrent();
				if (pCutscene)
					fadeTime = pCutscene->FadeTime();

				float fAlpha = (fadeTime - m_fFadeTimeLeft) / fadeTime;
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f - fAlpha);
			}
		}
		break;

	case FS_Out:
		{
			if (m_holdFadeTicks > 0)
			{
				m_holdFadeTicks--;
			}
			else
			{
				m_nFadeState = FS_In;
				GetFader().SetUpFade(m_fadeTime, m_fadeColor);
				TGO::Interface_DialogueEngine()->SkipDialog(false);
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
			}
		}
		break;

	case FS_In:
		{
			m_fFadeTimeLeft -= TGO::Time_GetTrueElapsed();

			if (m_fFadeTimeLeft < 0.0f)
			{
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f);
				m_nFadeState = FS_None;
			}
			else
			{
				float fAlpha = m_fFadeTimeLeft / 0.5f;
				TSoundAPI::GetSingleton()->SetMasterVolume(1.0f - fAlpha);
			}
		}
		break;
	}

	m_fader.Tick(TGO::Time_GetTrueElapsed());
	m_bSkipCommandOnLastTick = IsSkipCommandOn();
}










// Adds a streamed cinematic to the list of those now playing. Does nothing if it is already listed.
void ICinematicsManager::AddStreamedCinematic(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10759530
{
	if (!m_playingStreamedCinematics.Contains(pCine))
		m_playingStreamedCinematics.Add(pCine);
}


// Takes a streamed cinematic off the playing list once it has stopped.
void ICinematicsManager::RemoveStreamedCinematic(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10759570
{
	m_playingStreamedCinematics.RemoveItem(pCine);
}
// Starts tracking an object whose cinematic has begun, and logs the start. Ignores objects already tracked.
void ICinematicsManager::AddObject(IObject* pNew) // FUNCTION: SHH 0x107595a0
{
	if (!m_dInfo.Contains(pNew))
	{
		TCinematicInfo aNew;
		m_dInfo.Add(pNew, aNew);

		TCineEventInfo aEventInfo;
		aEventInfo.strDesc.Set("Start : %s(\'%s\')", pNew->GetScriptName(), pNew->m_instanceName.ToCharPtr());
		aEventInfo.nType = TCineEventInfo::CE_Start;
		AddEvent(aEventInfo);
	}
}








// Does nothing. Callers report time and time-scale changes here, but they are not recorded.
void ICinematicsManager::_LogObjEvent(const char* pszDesc, IObject* pObject, TCineEventInfo::EVENTTYPE nType) // FUNCTION: SHH 0x10759680
{}









// Stops tracking an object whose cinematic has ended, and logs the stop if the object was tracked.
void ICinematicsManager::RemoveObject(IObject* pObject) // FUNCTION: SHH 0x10759690
{
	if (m_dInfo.RemoveKey(pObject))
	{
		TCineEventInfo aEventInfo;
		aEventInfo.strDesc.Set("Stop : %s(\'%s\')", pObject->GetScriptName(), pObject->m_instanceName.ToCharPtr());
		aEventInfo.nType = TCineEventInfo::CE_Stop;
		AddEvent(aEventInfo);
	}
}




// Tells the projectile manager and all characters, except hidden or disabled ones, that a cutscene has started.
// Restarts the cutscene clock. Marks the cinematics already running, so that pausing skips them.
void ICinematicsManager::Event_CutsceneStart(ICutscene* pCutscene) // FUNCTION: SHH 0x10759770
{
	TCineEventInfo aEventInfo;
	aEventInfo.nType = TCineEventInfo::CE_Cutscene;



	aEventInfo.strDesc.Set("Cutscene Start : %s('%s')", pCutscene->GetScriptName(), pCutscene->m_instanceName.ToCharPtr());

	AddEvent(aEventInfo);

	for (int ii = m_dInfo.Length() - 1; ii >= 0; ii--)
	{
		m_dInfo[ii].bRunningBeforeCurrentCutscene = true;
	}


	TProjectileManager::GetInstance()->Event_CutsceneStart();

	TArray<ICharacter*> dChar;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChar), TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int n = 0; n < dChar.Length(); n++)
		dChar[n]->Event_CutSceneStart();

	m_fCurrentCutsceneElapsed = 0.0f;
}
// Untriggers the objects waiting for the cutscene's end. Characters are told too, but do nothing.
void ICinematicsManager::Event_CutsceneStop(ICutscene* pCutscene) // FUNCTION: SHH 0x10759980
{
	TCineEventInfo aEventInfo;
	aEventInfo.nType = TCineEventInfo::CE_Cutscene;



	aEventInfo.strDesc.Set("Cutscene Stop : %s('%s')", pCutscene->GetScriptName(), pCutscene->m_instanceName.ToCharPtr());

	AddEvent(aEventInfo);

	for (int ii = m_dUntriggerAtEndOfCutscene.Length() - 1; ii >= 0; ii--)
	{
		SendTrigger(m_dUntriggerAtEndOfCutscene[ii], true);
	}

	m_dUntriggerAtEndOfCutscene.Clear();

	TArray<ICharacter*> dChar;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChar), TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int n = 0; n < dChar.Length(); n++)
		dChar[n]->Event_CutSceneStop();

	m_fCurrentCutsceneElapsed = -1.0f;
}
// Replaces the contents of dObjects with every object that is now playing a cinematic.
void ICinematicsManager::GetActiveCinematicObjects(TArray<IObject*>& dObjects) // FUNCTION: SHH 0x10759b80
{
	dObjects.Clear();

	for (int i = m_dInfo.Length() - 1; i >= 0; --i)
	{
		IObject* pObject;
		m_dInfo.Get(i, pObject);

		dObjects.Add(pObject);
	}
}
// Clears all cutscene and fade state for a level change. Stops streamed cinematics too, but skips every second.
void ICinematicsManager::CleanupSingleton() // FUNCTION: SHH 0x10759bf0
{
	static_cast<ICinematicsManager*>(GetSingleton())->m_dInfo.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_bPaused = false;
	static_cast<ICinematicsManager*>(GetSingleton())->m_dUntriggerAtEndOfCutscene.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_dCutscene.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_dEvent.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->GetFader().Reset();
	static_cast<ICinematicsManager*>(GetSingleton())->ResetFadeState();

	if (!m_playingStreamedCinematics.IsEmpty())
		Warning(WARNING_Programming, "Leaked cinematic is still playing!");

	for (unsigned int i = 0; i < m_playingStreamedCinematics.Length(); i++)
	{
		m_playingStreamedCinematics[i]->StopStreamedCinematic(true, false, true);
	}

	m_playingStreamedCinematics.Clear();

	IStreamedCinematicManager::ClearDeletableMeshes();
}
// Pauses or resumes the cinematics started by the current cutscene. Returns the previous pause state.
bool ICinematicsManager::Pause(bool bPause) // FUNCTION: SHH 0x10759de0
{
	bool bWasPaused = m_bPaused;
	m_bPaused = bPause;
	return bWasPaused;
}
// Returns true if the object's cinematic is paused. Those running before the cutscene are never paused.
bool ICinematicsManager::IsPaused(IObject* pObject) // FUNCTION: SHH 0x10759e10
{
	bool bReturn = false;

	if (m_bPaused)
	{
		TCinematicInfo aInfo;
		if (m_dInfo.Get(pObject, aInfo))
		{
			bReturn = !aInfo.bRunningBeforeCurrentCutscene;
		}
	}

	return bReturn;
}
// Queues objects to be untriggered when the current cutscene ends. Ignored if no cutscene is running.
void ICinematicsManager::AddCutsceneUntriggerItems(TArray<IInstancePtr<IObject> >& dObjects) // FUNCTION: SHH 0x10759e90
{
	if (TGO::Cine_IsCutsceneRunning())
		m_dUntriggerAtEndOfCutscene.Add(dObjects);
}


// Records a cutscene of this level. Each cutscene registers itself when it initializes.
void ICinematicsManager::RegisterCutscene(ICutscene* pCutscene) // FUNCTION: SHH 0x10759ec0
{
	m_dCutscene.Add(pCutscene);
}
// Appends every cutscene of the level to dCutscene. Returns false if the resulting list is empty.
bool ICinematicsManager::GetCutsceneList(TArray<ICutscene *>& dCutscene) // FUNCTION: SHH 0x10759ee0
{
	dCutscene.Add(m_dCutscene);
	return dCutscene.Length() != 0;
}



// Logs a cinematic event with its value and its owner. Does nothing when there are no startup parameters.
void ICinematicsManager::_LogEvent(TCine_Event* pEvent, const TCineElapse* pElapse) // FUNCTION: SHH 0x10759f20
{
	if (IStandard->base.pIF->pStaticParams && pEvent)

	{
		IObject* pOwner = pElapse->m_pEventData->m_pObject;

		TCineEventInfo aEventInfo;

		aEventInfo.strDesc.Set("%s : %s('%s') : %s", pEvent->GetDescription().GetBufPtr(), pOwner->GetScriptName(), pOwner->m_instanceName.ToCharPtr(), pEvent->GetValue().GetBufPtr());


		aEventInfo.nType = TCineEventInfo::CE_Event;
		AddEvent(aEventInfo);
	}

}

// Adds an entry to the cinematic event history, which keeps the newest 20. The entry also goes to the game log
// when cinematic logging is on. Does nothing when there are no startup parameters.
void ICinematicsManager::AddEvent(TCineEventInfo& aEvent) // FUNCTION: SHH 0x1075a060
{
	enum { MAX_CINEMATIC_EVENTS = 20 };
	if (IStandard->base.pIF->pStaticParams)
	{
		m_dEvent.Add(aEvent);
		if (m_dEvent.Length() > MAX_CINEMATIC_EVENTS)
			m_dEvent.Remove(0, m_dEvent.Length() - MAX_CINEMATIC_EVENTS);

		if (IStandard->base.pIF->pDynamicParams->bLogCinematics)
		{
			Log(TString("%.2f @C %s", TGO::TimeGetTotalElapsed(), *aEvent.strDesc));
		}
	}
}
void ICinematicsManager::GetEventList(const TArray<TCineEventInfo>*& pdEvent) // FUNCTION: SHH 0x1075a1a0
{
	pdEvent = &m_dEvent;
}
// Draws the full-screen fade colour for this frame. Draws nothing once it has faded to transparent.
void TFullScreenFade::Tick(float elapsed) // FUNCTION: SHH 0x1075a1c0
{
	if (m_time >= m_fadeTime && m_fadeToColor.a == 0.0)
		return;

	float percent = m_time / m_fadeTime;
	percent = MClamp(percent, 0.0f, 1.0f);
	TRGBA color = m_fadeToColor * percent + m_fadeFromColor * (1.0 - percent);
	TRnd2DPrim::FullScreenRectangle(color, true, 0.0f, false, TRndScene::GetDefaultUI2DListID());
	m_time += elapsed;
}
// Starts a fade from the previous target colour to a new one. A time of 0 or less jumps straight to it.
void TFullScreenFade::SetUpFade(float fadeTime, const TRGBA& fadeToColor) // FUNCTION: SHH 0x1075a320
{
	if (fadeTime <= 0.0)
	{
		m_time = 1.0f;
		m_fadeTime = 1.0f;
	}
	else
	{
		m_time = 0.0f;
		m_fadeTime = fadeTime;
	}
	m_fadeFromColor = m_fadeToColor;
	m_fadeToColor = fadeToColor;
}

// Cancels any fade and makes both of its colours transparent black, so that nothing is drawn.
void TFullScreenFade::Reset() // FUNCTION: SHH 0x1075a3c0
{
	m_time = 0.0f;
	m_fadeTime = 0.0f;
	m_fadeFromColor = TRGBA::Black();
	m_fadeToColor = TRGBA::Black();
}

// FUNCTION: SHH 0x1075abb0 ??0TFullScreenFade@@QAE@XZ
// FUNCTION: SHH 0x1075acb0 ?GetTypeInfo@ICinematicsManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1075ace0 ?IsTypeOf@ICinematicsManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1075ad70 ?GetParentTypeInfo@ICinematicsManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1075ada0 ?GetTypeName@ICinematicsManager@@UAEPBDXZ
// FUNCTION: SHH 0x1075adc0 ?IsEditorType@ICinematicsManager@@UBE_NXZ
// FUNCTION: SHH 0x1075add0 ?GetCinematicsInfo@ICinematicsManager@@UAEXAAU?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@@Z
// FUNCTION: SHH 0x1075ae00 ?IsPaused@ICinematicsManager@@UAE_NXZ
// FUNCTION: SHH 0x1075ae20 ?GetFadeState@ICinematicsManager@@UAE?AW4CM_FADESTATE@@XZ
// FUNCTION: SHH 0x1075ae40 ?ResetFadeState@ICinematicsManager@@UAEXXZ
// FUNCTION: SHH 0x1075ae60 ??_EICinematicsManager@@UAEPAXI@Z
// FUNCTION: SHH 0x1075aea0 ??1ICinematicsManager@@UAE@XZ // The sorted-array destruction boundary still differs.
// FUNCTION: SHH 0x1075af70 ??1TCineEventInfo@@QAE@XZ
// FUNCTION: SHH 0x1075cc40 ?CreateInstance@?$TScriptDefTemplate@UICinematicsManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1075cdc0 ?GetTypeInfo@?$TScriptDefTemplate@UICinematicsManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1075cdf0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICinematicsManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1075cf90 ??_G?$TScriptDefTemplate@UICinematicsManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1075b080 ?Clear@?$TArray@PAUICutscene@@@@QAEXXZ
// FUNCTION: SHH 0x1075b190 ?Add@?$TArray@PAUICutscene@@@@QAEHABQAUICutscene@@@Z
// FUNCTION: SHH 0x1075b2f0 ?Contains@?$TArray@PAUIStreamedCinematicManager@@@@QBE_NABQAUIStreamedCinematicManager@@@Z
// FUNCTION: SHH 0x1075bc80 ?Expand@?$TArray@PAUICutscene@@@@AAEXH@Z
// FUNCTION: SHH 0x1075bd20 ?MoveToNewBuffer@?$TArray@PAUICutscene@@@@AAEXXZ
// FUNCTION: SHH 0x1075bdd0 ??$Add@PBQAUICutscene@@@?$TArray@PAUICutscene@@@@QAEXPBQAUICutscene@@0@Z
// FUNCTION: SHH 0x1075be10 ?Idx@?$TArray@PAUIStreamedCinematicManager@@@@QBEHABQAUIStreamedCinematicManager@@@Z
// FUNCTION: SHH 0x1075c5c0 ?SetAllocLength@?$TArray@PAUICutscene@@@@QAEXH@Z
// FUNCTION: SHH 0x1075c770 ?Allocate@?$TArray@PAUICutscene@@@@CAPAPAUICutscene@@H@Z
// FUNCTION: SHH 0x1075ca70 ?Erase@?$TArray@PAUICutscene@@@@QAEXPAPAUICutscene@@0@Z











// FUNCTION: SHH 0x1075b100 ?Add@?$TArray@PAUICutscene@@@@QAEXABU1@@Z


// FUNCTION: SHH 0x1075b5f0 ??0?$TArray@UTCineEventInfo@@@@QAE@XZ

// FUNCTION: SHH 0x1075b670 ??1?$TArray@UTCineEventInfo@@@@UAE@XZ

// FUNCTION: SHH 0x1075b770 ?Clear@?$TArray@UTCineEventInfo@@@@QAEXXZ

// FUNCTION: SHH 0x1075b800 ?OnHeapSwitch@?$TArray@UTCineEventInfo@@@@UAEXXZ

// FUNCTION: SHH 0x1075b840 ?OnHeapReset@?$TArray@UTCineEventInfo@@@@UAEXXZ

// FUNCTION: SHH 0x1075b910 ?Add@?$TArray@UTCineEventInfo@@@@QAEHABUTCineEventInfo@@@Z

// FUNCTION: SHH 0x1075bbd0 ?Remove@?$TArray@UTCineEventInfo@@@@QAE_NH@Z

// FUNCTION: SHH 0x1075c230 ?At@?$TArray@UTCineEventInfo@@@@QAEAAUTCineEventInfo@@H@Z

// FUNCTION: SHH 0x1075c320 ?Erase@?$TArray@UTCineEventInfo@@@@QAEXPAUTCineEventInfo@@0@Z

// FUNCTION: SHH 0x1075c430 ?Expand@?$TArray@UTCineEventInfo@@@@AAEXH@Z

// FUNCTION: SHH 0x1075c4d0 ?MoveToNewBuffer@?$TArray@UTCineEventInfo@@@@AAEXXZ

// FUNCTION: SHH 0x1075c550 ??$Destroy@PAUTCineEventInfo@@@opt@@YAXPAUTCineEventInfo@@0@Z

// FUNCTION: SHH 0x1075c7c0 ?SetAllocLength@?$TArray@UTCineEventInfo@@@@QAEXH@Z

// FUNCTION: SHH 0x1075c930 ?Allocate@?$TArray@UTCineEventInfo@@@@CAPAUTCineEventInfo@@H@Z

// FUNCTION: SHH 0x1075bc40 ??_G?$TArray@UTCineEventInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1075b350 ?Add@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1075b3c0 ?Add@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAEHABQAUIObject@@ABUTCinematicInfo@@@Z // The template instance still differs in its compiled body or referents.

// FUNCTION: SHH 0x1075be70 ?Remove@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAE_NH@Z

// FUNCTION: SHH 0x1075bfa0 ?SearchItemIndex@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QBEHABQAUIObject@@@Z // The template instance still differs in its compiled body or referents.

// FUNCTION: SHH 0x1075c100 ?SearchItem@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@IBEHABQAUIObject@@@Z // The template instance still differs in its compiled body or referents.














// FUNCTION: SHH 0x1075bb40 ?Remove@?$TArray@UTCineEventInfo@@@@QAE_NHH@Z
// FUNCTION: SHH 0x1075c980 ??$UninitializedCopy@PAUTCineEventInfo@@PAU1@@opt@@YAXPAUTCineEventInfo@@00@Z
// FUNCTION: SHH 0x1075cb50 ??$MoveOpt@PAUTCineEventInfo@@PAU1@@detail@opt@@YAXPAUTCineEventInfo@@00U?$IsPODTag@$0A@@01@@Z
