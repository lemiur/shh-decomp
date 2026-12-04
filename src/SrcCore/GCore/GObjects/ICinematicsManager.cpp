// include: c:\slayer\PC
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
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "StdMathInclude.h"







INSTANCE_IMPLEMENT(ICinematicsManager, IEntity) // FUNCTION: SHH 0x10758910 // FUNCTION: SHH 0x10758920 // FUNCTION: SHH 0x10758930 // FUNCTION: SHH 0x10758940 // FUNCTION: SHH 0x10758950

ICinematicsManager::ICinematicsManager() // STUB: SHH 0x10758990 // The constructor still differs in the sorted-array initialization or unwind referents.
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_bPaused = false;
	m_nFadeState = FS_None;
	m_fCurrentCutsceneElapsed = 0.0f;
	m_bSkipCommandOnLastTick = false;
	m_holdFadeTicks = 0;
	m_fFadeTimeLeft = 0.0f;
	m_fadeTime = 0.0f;
	m_timerGroup = 18;
}

bool ICinematicsManager::Init() // FUNCTION: SHH 0x10758ae0
{
	m_dInfo.Reset();
	return IEntity::Init();
}





































































unsigned char ICinematicsManager::GetSkipCommand() // FUNCTION: SHH 0x10758d60
{
	enum { SKIP_CUTSCENE = 0x45 };
	return SKIP_CUTSCENE;
}






































































































































void ICinematicsManager::AddStreamedCinematic(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10759530
{
	if (!m_playingStreamedCinematics.Contains(pCine))
		m_playingStreamedCinematics.Add(pCine);
}



void ICinematicsManager::RemoveStreamedCinematic(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x10759570
{
	m_playingStreamedCinematics.RemoveItem(pCine);
}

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









void ICinematicsManager::_LogObjEvent(const char* pszDesc, IObject* pObject, TCineEventInfo::EVENTTYPE nType) // FUNCTION: SHH 0x10759680
{}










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



























































void ICinematicsManager::GetActiveCinematicObjects(TArray<IObject*>& dObjects) // STUB: SHH 0x10759b80 // Retail reserves an extra stack slot around the sorted-array lookup.
{
	dObjects.Clear();

	for (int i = m_dInfo.Length() - 1; i >= 0; --i)
	{
		IObject* pObject;
		m_dInfo.Get(i, pObject);

		dObjects.Add(pObject);
	}
}
























bool ICinematicsManager::Pause(bool bPause) // FUNCTION: SHH 0x10759de0
{
	bool bWasPaused = m_bPaused;
	m_bPaused = bPause;
	return bWasPaused;
}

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

void ICinematicsManager::AddCutsceneUntriggerItems(TArray<IInstancePtr<IObject> >& dObjects) // FUNCTION: SHH 0x10759e90
{
	if (TGO::Cine_IsCutsceneRunning())
		m_dUntriggerAtEndOfCutscene.Add(dObjects);
}



void ICinematicsManager::RegisterCutscene(ICutscene* pCutscene) // FUNCTION: SHH 0x10759ec0
{
	m_dCutscene.Add(pCutscene);
}

bool ICinematicsManager::GetCutsceneList(TArray<ICutscene *>& dCutscene) // FUNCTION: SHH 0x10759ee0
{
	dCutscene.Add(m_dCutscene);
	return dCutscene.Length() != 0;
}
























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

void TFullScreenFade::Tick(float elapsed) // STUB: SHH 0x1075a1c0 // The clamp and color-conversion temporaries still occupy different stack slots.
{
	if (m_time >= m_fadeTime && m_fadeToColor.a == 0.0)
		return;

	float ratio = m_time / m_fadeTime;
	ratio = MathMin(MathMax(ratio, 0.0), 1.0);
	TRGBA color = m_fadeToColor * ratio + m_fadeFromColor * (1.0 - ratio);
	TRnd2DPrim::FullScreenRectangle(color, true, 0.0f, false, TRndScene::GetDefaultUI2DListID());
	m_time += elapsed;
}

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


void TFullScreenFade::Reset() // STUB: SHH 0x1075a3c0 // The transparent color assignment still differs in the temporary layout.
{
	m_time = 0.0f;
	m_fadeTime = 0.0f;
	m_fadeFromColor = TColor(TRGBA(0.0f, 0.0f, 0.0f, 0.0f));
	m_fadeToColor = TColor(TRGBA(0.0f, 0.0f, 0.0f, 0.0f));
}

// STUB: SHH 0x1075abb0 ??0TFullScreenFade@@QAE@XZ // The transparent color conversion still differs in the temporary layout.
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
// STUB: SHH 0x1075aea0 ??1ICinematicsManager@@UAE@XZ // The sorted-array destruction boundary still differs.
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

template void TArray<ICutscene*>::Clear();
template int TArray<ICutscene*>::Add(ICutscene* const&);
template bool TArray<IStreamedCinematicManager*>::Contains(IStreamedCinematicManager* const&)const ;
template void TArray<ICutscene*>::Expand(int);
template void TArray<ICutscene*>::MoveToNewBuffer();
template void TArray<ICutscene*>::Add<ICutscene* const*>(ICutscene* const*, ICutscene* const*);
template int TArray<IStreamedCinematicManager*>::Idx(IStreamedCinematicManager* const&)const ;
template void TArray<ICutscene*>::SetAllocLength(int);
template ICutscene** TArray<ICutscene*>::Allocate(int);
template void TArray<ICutscene*>::Erase(ICutscene**, ICutscene**);
// FUNCTION: SHH 0x1075b100 ?Add@?$TArray@PAUICutscene@@@@QAEXABU1@@Z
template void TArray<ICutscene*>::Add(TArray<ICutscene*> const&);

// FUNCTION: SHH 0x1075b5f0 ??0?$TArray@UTCineEventInfo@@@@QAE@XZ
template TArray<TCineEventInfo>::TArray();
// FUNCTION: SHH 0x1075b670 ??1?$TArray@UTCineEventInfo@@@@UAE@XZ
template TArray<TCineEventInfo>::~TArray();
// FUNCTION: SHH 0x1075b770 ?Clear@?$TArray@UTCineEventInfo@@@@QAEXXZ
template void TArray<TCineEventInfo>::Clear();
// FUNCTION: SHH 0x1075b800 ?OnHeapSwitch@?$TArray@UTCineEventInfo@@@@UAEXXZ
template void TArray<TCineEventInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x1075b840 ?OnHeapReset@?$TArray@UTCineEventInfo@@@@UAEXXZ
template void TArray<TCineEventInfo>::OnHeapReset();
// FUNCTION: SHH 0x1075b910 ?Add@?$TArray@UTCineEventInfo@@@@QAEHABUTCineEventInfo@@@Z
template int TArray<TCineEventInfo>::Add(TCineEventInfo const&);
// FUNCTION: SHH 0x1075bbd0 ?Remove@?$TArray@UTCineEventInfo@@@@QAE_NH@Z
template bool TArray<TCineEventInfo>::Remove(int);
// FUNCTION: SHH 0x1075c230 ?At@?$TArray@UTCineEventInfo@@@@QAEAAUTCineEventInfo@@H@Z
template TCineEventInfo& TArray<TCineEventInfo>::At(int);
// FUNCTION: SHH 0x1075c320 ?Erase@?$TArray@UTCineEventInfo@@@@QAEXPAUTCineEventInfo@@0@Z
template void TArray<TCineEventInfo>::Erase(TCineEventInfo*, TCineEventInfo*);
// FUNCTION: SHH 0x1075c430 ?Expand@?$TArray@UTCineEventInfo@@@@AAEXH@Z
template void TArray<TCineEventInfo>::Expand(int);
// FUNCTION: SHH 0x1075c4d0 ?MoveToNewBuffer@?$TArray@UTCineEventInfo@@@@AAEXXZ
template void TArray<TCineEventInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x1075c550 ??$Destroy@PAUTCineEventInfo@@@opt@@YAXPAUTCineEventInfo@@0@Z
template void opt::Destroy<TCineEventInfo*>(TCineEventInfo*, TCineEventInfo*);
// FUNCTION: SHH 0x1075c7c0 ?SetAllocLength@?$TArray@UTCineEventInfo@@@@QAEXH@Z
template void TArray<TCineEventInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x1075c930 ?Allocate@?$TArray@UTCineEventInfo@@@@CAPAUTCineEventInfo@@H@Z
template TCineEventInfo* TArray<TCineEventInfo>::Allocate(int);
// FUNCTION: SHH 0x1075bc40 ??_G?$TArray@UTCineEventInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1075b350 ?Add@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAEXABU1@@Z
template void TArraySorted<TCinematicInfo, IObject*>::Add(const TArraySorted<TCinematicInfo, IObject*>&);
// STUB: SHH 0x1075b3c0 ?Add@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAEHABQAUIObject@@ABUTCinematicInfo@@@Z // The template instance still differs in its compiled body or referents.
template int TArraySorted<TCinematicInfo, IObject*>::Add(IObject* const&, const TCinematicInfo&);
// FUNCTION: SHH 0x1075be70 ?Remove@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAE_NH@Z
template bool TArraySorted<TCinematicInfo, IObject*>::Remove(int);
// STUB: SHH 0x1075bfa0 ?SearchItemIndex@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QBEHABQAUIObject@@@Z // The template instance still differs in its compiled body or referents.
template int TArraySorted<TCinematicInfo, IObject*>::SearchItemIndex(IObject* const&) const;
// STUB: SHH 0x1075c100 ?SearchItem@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@IBEHABQAUIObject@@@Z // The template instance still differs in its compiled body or referents.
template int TArraySorted<TCinematicInfo, IObject*>::SearchItem(IObject* const&) const;

// STUB: SHH 0x10758b00 ?DoesUserWantToSkip@ICinematicsManager@@UAE_NXZ // Needs the original cutscene transition, logging, or event queue implementation.
// STUB: SHH 0x10758bf0 ?IsSkipCommandOn@ICinematicsManager@@UAE_NXZ // Needs the original cutscene transition, logging, or event queue implementation.
// STUB: SHH 0x10758d70 ?Tick@ICinematicsManager@@UAEXABUTGTickParams@@@Z // Needs the original cutscene transition, logging, or event queue implementation.
// STUB: SHH 0x10759770 ?Event_CutsceneStart@ICinematicsManager@@UAEXPAUICutscene@@@Z // Needs the cutscene layout and the original event or transition calls.
// STUB: SHH 0x10759980 ?Event_CutsceneStop@ICinematicsManager@@UAEXPAUICutscene@@@Z // Needs the cutscene layout and the original event or transition calls.

// STUB: SHH 0x10759bf0 ?CleanupSingleton@ICinematicsManager@@UAEXXZ // Needs the original cutscene transition, logging, or event queue implementation.

// STUB: SHH 0x10759f20 ?_LogEvent@ICinematicsManager@@UAEXPAUTCine_Event@@PBUTCineElapse@@@Z // Needs the original cutscene transition, logging, or event queue implementation.


// STUB: SHH 0x1075af90 ??HTRGBA@@QBE?AU0@ABU0@@Z // Needs the original cutscene transition, logging, or event queue implementation.
// STUB: SHH 0x1075bb40 ?Remove@?$TArray@UTCineEventInfo@@@@QAE_NHH@Z // Needs the original template body or its instantiating caller.
// FUNCTION: SHH 0x1075c980 ??$UninitializedCopy@PAUTCineEventInfo@@PAU1@@opt@@YAXPAUTCineEventInfo@@00@Z
// FUNCTION: SHH 0x1075cb50 ??$MoveOpt@PAUTCineEventInfo@@PAU1@@detail@opt@@YAXPAUTCineEventInfo@@00U?$IsPODTag@$0A@@01@@Z
