// include: c:\slayer\pc
#include <slayer\stdglobal\StdGlobalResource.h>
#include "DialogueEngine.h"
#include "DialogueInput.h"
#include "GOTypes.h"
#include "StdSequenceOptimizers.hpp"
#include "StdDynArray.hpp"
#include "IAnimatedMesh.h"
#include "StdRTTI.h"
#undef GetObject
#include "GO.h"
#include "ICameraControl.h"
struct IPickup;
#include "StdMem_Helper.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
struct TTagList { unsigned int compare; TArray<ICharacter*> dCharacter; };
// include: c:\slayer\PC\Slayer
#include "SequenceUsageTracker.h"
#include "TMeshInfo.h"
#include <standard/StdPack.h>
#include "IStreamedCinematicManager.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "StdIDString.hpp"
// GLOBAL: SHH 0x11a729c0
TFeedbackEngine g_feedbackEngine;
#include "IPoint.h"
#include "TGameFacialAnimation.h"
#include "ICutscene.h"
#include "GameCharState.h"
#include "../../Slayer/Standard/StdThreading.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ILevelProperties.h"
#include "ICinematicsManager.h"
#include "ILetterBox.h"
#include "CharScriptImplement.h"
#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "GameConsoleDebugDisplays.h"
#define DIALOGUE_DATABASE_FILEVERSION 0xabcd0003
#define DIALOGUE_DATABASE_FILEVERSION_1 0xabcd0004
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include "IDialogCondition.h"
#include "CameraTools.h"
#include "gameexec.h"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "TargetFinder.h"
#include "TGCoreInterface.h"



































































void TFeedbackEngine::Add(TFeedbackEngine::E_FEEDBACK_LEVEL level, const char* prefix, const TString& string) // FUNCTION: SHH 0x10121670
{
	TString _temp("%s%s", prefix, string.GetBufPtr());
	TString _log;
	TRGBA color;

	switch (level)
	{
	case E_FB_INFO:
		color = g_colorWhite;
		break;

	case E_FB_WARNING:
		color = g_colorYellow;
		break;

	case E_FB_ERROR:
		color = g_colorRed;
		break;
	}

	TColorString colorString(color, _temp);
	TFeedbackEntry newEntry(colorString, TGO::GetTotalElapsedGameTime());
	while (m_dEntries.Length() > 200)
	{
		m_dEntries.Remove(0);
	}
	m_dEntries.Add(newEntry);
}





template <class T> inline T ClampMinimum(T value, T minimum)
{
	return value <= minimum ? minimum : value;
}

void TFeedbackEngine::GetColorStrings(TArray<TColorString>& dStrings, const int max, const float maxElapsed) // FUNCTION: SHH 0x10121850
{
	float currentTime = TGO::GetTotalElapsedGameTime();
	int count = m_dEntries.Length();
	for (unsigned int i = max == 0 ? 0 : ClampMinimum(count - max, 0); i < count; ++i)
	{
		const TFeedbackEntry& entry = m_dEntries[i];
		if (maxElapsed == 0.0 || currentTime - static_cast<double>(maxElapsed) < entry.m_timeAdded)
		{
			dStrings.Add(entry.m_colorString);
		}
	}
}























void TDialogueEngine::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x10121910
{
	// Every character in the world, and the player, may speak a line.
	TArray<ICharacter*> dList;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dList), TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, true);

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pCharacter)
		dList.Add(pCharacter);

	// Only lines with events can start sequences.
	for (int i = 0; i < Lines.Length(); i++)
	{
		const TDialogueLine& line = Lines.At(i);
		if (line.DialogueEvents.GetHead())
			Lines.At(i).GatherSequences(pSequences, dList, *this);
	}
}






















void TDialogueCameraFuncAdaptor_Default::UpdateAdaptor() // FUNCTION: SHH 0x10121a50
{
	if (DoUpdateCamera())
	{
		float FOV = 45.0f;
		TMatrix4 m;
		bool bSameCharacter = Dialogue()->LastCameraDirection != 0 && Dialogue()->LastCameraDirection == Dialogue()->CurrentCameraDirection && Dialogue()->LastTalkerTag == Dialogue()->CurrentCameraFocusTag;
		if (GetCameraData(m, FOV, bSameCharacter))
		{
			ICameraControlManager* pCamera = TGO::Interface_MasterCamera();
			pCamera->SetLockedCameraMatrix(m);
			pCamera->SetLockedFOV(FOV);
		}
		IStandard->base.pIF->pDynamicParams->fov = FOV;
	}
	Dialogue()->LastCameraDirection = Dialogue()->CurrentCameraDirection;
	Dialogue()->LastTalkerTag = Dialogue()->CurrentCameraFocusTag;
}








bool TDialogueCameraFuncAdaptor_Default::GetCameraData(TMatrix4& m, float& FOV, bool bUsedCachedFocus) // FUNCTION: SHH 0x10121c50
{
	enum { CAMERA_ABSOLUTE = 1, CAMERA_RELATIVE = 2, CAMERA_RELATIVE_DISTANCE = 4, CAMERA_TRACK_FOCUS = 8, CAMERA_LOOK_AT = 0x100 };
	IObject* pFocus = Dialogue()->GetActorFromTag(Dialogue()->CurrentCameraFocusTag);
	if (!pFocus)
		pFocus = TGO::GetPlayer();
	else if (Dialogue()->CurrentCameraFocusTag.IsEmpty())
		Dialogue()->CurrentCameraFocusTag = pFocus->m_SpeakerTag;


	ICharacter* pCharacter = rtti_cast<ICharacter>(pFocus);


	TCameraDirection* pDirection = Dialogue()->CurrentCameraDirection;


	int playingIndex = Dialogue()->FindPlayingIndex(Dialogue()->CurrentLineIndex);

	float time = 0.0f;

	if (!Dialogue()->CurrentCameraEvent)

		time = GetDialogueTime(IsHudType(Dialogue()->Playing[playingIndex].Thread)) - Dialogue()->Playing[playingIndex].StartTime;
	else
	{



		time = GetDialogueTime(IsHudType(Dialogue()->Playing[playingIndex].Thread)) - Dialogue()->CurrentCameraEvent->m_lastTimeTriggered;

		if (Dialogue()->CurrentCameraEvent->m_duration != 0.0 && time > Dialogue()->CurrentCameraEvent->m_duration)

			time = Dialogue()->CurrentCameraEvent->m_duration;
	}


	FOV = pDirection->FOV;

	if (pDirection->Zoom != 0.0)

		FOV = MMin(MMax(FOV + pDirection->Zoom * time, 5.0f), 170.0f);
	if (!bUsedCachedFocus)
	{

		if (pCharacter)
		{

			Dialogue()->height = pCharacter->GetDefaultHeight();


			pCharacter->GetHeadBoneWorldMatrix(m);

			if (g_bHackStickyHeadTracking)
			{

				static TIDString bindHead("bind_head");
				pCharacter->GetBoneWorldMatrixByName(bindHead, m);
			}
		}


		else
		{
			Dialogue()->height = 0.0f;
			m = pFocus->Mtx_GetWorld();
		}






		Dialogue()->HeadPosY = m.rl.y;
		Dialogue()->TalkerPos = pFocus->Mtx_GetWorld().rl;
		Dialogue()->TalkerPos.y = Dialogue()->HeadPosY;
	}

	if (pDirection->Flags & CAMERA_LOOK_AT)
	{



		TVector focus(Dialogue()->TalkerPos);


		focus.y += pDirection->Height;
		TMatrix4 tm(TGO::Interface_MasterCamera()->Mtx_GetWorld());

		tm.rl += tm.rz * 2500.0f;

		TVector offset = (tm.rl - focus).Normal();
		TVector pos = focus + offset * pDirection->Distance;
		pos.y += pDirection->Pos.y;
		m = ConstructLookatMatrix(pos, focus, m, false);
		return true;
	}
	if (pDirection->Flags & (CAMERA_ABSOLUTE | CAMERA_RELATIVE))
	{

		m = MMatrixFromQuat(pDirection->Rot);

		m.rl = pDirection->Pos;
		if (pDirection->Flags & CAMERA_RELATIVE)
		{


			TMatrix4 tm(pFocus->Mtx_GetWorld());
			tm.rl.Set(0.0f, 0.0f, 0.0f);
			m = m * tm;

			if (pDirection->Flags & CAMERA_RELATIVE_DISTANCE)
				m.rl *= pDirection->Distance / m.rl.Length();
			Dialogue()->TalkerPos.y = Dialogue()->HeadPosY;

			m.rl += Dialogue()->TalkerPos;
		}
	}
	else
	{
		m = TGO::GetCamera()->Mtx_GetWorld();
		m.rl = Dialogue()->TalkerPos - m.rz * (pDirection->Distance != 0.0 ? pDirection->Distance : 50.0f);
	}
	if (pDirection->Flags & CAMERA_TRACK_FOCUS)
	{
		TVector Rel = m.rl - Dialogue()->TalkerPos;
		if (Rel.LengthSquared() < 0.01f)
			Rel = -m.rz;
		if (pDirection->Dolly != 0.0)
		{
			float distance = Rel.Length();
			float newDistance;
			Rel = (Rel / distance) * (newDistance = MMax(10.0f, distance - pDirection->Dolly * time));

			Dialogue()->TalkerPos.y = Dialogue()->HeadPosY;
		}
		m.rl = Dialogue()->TalkerPos + Rel;
	}
	return (pDirection->Flags & (CAMERA_ABSOLUTE | CAMERA_RELATIVE | CAMERA_TRACK_FOCUS)) != 0;
}



bool TDialogueCameraFuncAdaptor_Default::DoUpdateCamera() // FUNCTION: SHH 0x10122ea0
{
	IObject* pTalker = TGO::GetObject(Dialogue()->m_talker, false);
	bool bUpdate = true;
	bUpdate &= bUpdate && pTalker != 0;
	bUpdate &= bUpdate && pTalker != TGO::Interface_MasterCamera();
	bUpdate &= bUpdate && Dialogue()->CurrentLineIndex != -1;
	bUpdate &= bUpdate && Dialogue()->CurrentCameraDirection != 0;
	bUpdate &= bUpdate && !(Dialogue()->CurrentCameraDirection->Flags & 0x50);
	return bUpdate;
}







void TDialogueCameraFuncAdaptor_Default::OnBeginDialogue() // FUNCTION: SHH 0x10122fd0
{
	if (DoUpdateCamera())
	{
		ICameraControlManager* pCamera = TGO::Interface_MasterCamera();
		if (!pCamera->IsCameraLocked())
		{
			pCamera->SetCameraLocked(true);
		}
	}

	UpdateAdaptor();
}



void TDialogueCameraFuncAdaptor_Default::OnEndDialogue() // FUNCTION: SHH 0x10123020
{
	ICameraControlManager* pCamera = TGO::Interface_MasterCamera();
	if (pCamera->IsCameraLocked())
	{
		pCamera->SetCameraLocked(false);
		pCamera->Reset(0.0f);
	}
}



float TDialogueCameraFuncAdaptor_Default::GetDialogueTime(bool bUsePauseTime) // FUNCTION: SHH 0x10123070
{
	return Dialogue()->GetDialogueTime(bUsePauseTime);
}



bool TDialogueCameraFuncAdaptor_Default::IsHudType(int thread) // FUNCTION: SHH 0x101230a0
{
	return Dialogue()->IsHudType(thread);
}











localization::TText TDialogueLine::GetLocalizedText() // FUNCTION: SHH 0x101230d0
{
	localization::TText text = IStandard->base.pIF->pStringTable->GetLocalText(TIDString(*SoundName), 3);
	return text;
}



static unsigned int GetTagCompareValue(const char* tag);

void TDialogueLine::GatherSequences(TSequenceUsageTracker* pSequences, TArray<ICharacter *>& dList, TDialogueEngine& engine) // FUNCTION: SHH 0x101231b0
{
	TArray<TTagList> dTags;
	TArray<const char*> dTag;
	for (int i = 0; i < dList.Length(); ++i)
	{
		ICharacter* pCharacter = dList[i];
		dTag.Clear();
		dTag.Add(*pCharacter->m_SpeakerTag);
		for (int j = 0; j < dTag.Length(); ++j)
		{
			unsigned int value = GetTagCompareValue(dTag[j]);
			bool found = false;
			for (int k = 0; k < dTags.Length(); ++k)
			{
				if (dTags[k].compare == value)
				{
					TTagList& item = dTags[k];
					TFileName myFile(pCharacter->pBaseInformation->Get_MeshName(pCharacter->m_MeshIdentifier, false), LOWERCASE);
					for (int l = 0; l < item.dCharacter.Length(); ++l)
					{
						TFileName thisFile(item.dCharacter[l]->pBaseInformation->Get_MeshName(item.dCharacter[l]->m_MeshIdentifier, false), LOWERCASE);
						if (myFile.Compare(thisFile, 0x0f))
						{
							found = true;
							break;
						}
					}
					if (!found)
						item.dCharacter.Add(pCharacter);
					found = true;
					break;
				}
			}
			if (!found)
			{
				TTagList item;
				item.compare = value;
				item.dCharacter.Add(pCharacter);
				dTags.Add(item);
			}
		}
	}

	for (TSList<TDialogueEvent>::iterator i = DialogueEvents.begin(); i != DialogueEvents.end(); ++i)
	{
		TDialogueEvent& DE = i.pNode->item;
		if (DE.m_type == DD_Animation)
		{
			TAnimationDirection& AD = engine.DialogueDirections.m_animationDirections[DE.m_index];
			if (!AD.m_animName.IsEmpty())
			{
				const char* tag;
				if (!DE.m_tag.IsEmpty())
					tag = *DE.m_tag;
				else
					tag = *Name + 3;
				unsigned int compareTag = GetTagCompareValue(tag);
				bool found = false;
				for (int i = 0; i < dTags.Length(); ++i)
				{
					if (dTags[i].compare == compareTag)
					{
						for (int j = 0; j < dTags[i].dCharacter.Length(); ++j)
						{
							pSequences->Mesh_Begin(dTags[i].dCharacter[j]);
							pSequences->Mesh_InsertSequence(*AD.m_animName);
							pSequences->Mesh_End();
						}
						found = true;
						break;
					}
				}
			}
		}
	}
}
static unsigned int GetTagCompareValue(const char* tag) // FUNCTION: SHH 0x101237e0 static ?GetTagCompareValue@@YAIPBD@Z
{
	return *reinterpret_cast<const unsigned int*>(tag);
}






















float TDialogueEngine::GetDialogueTime(bool bUsePauseTime) // FUNCTION: SHH 0x101237f0
{
	if (m_bSkipping)
		return m_skipTime;
	else if (bUsePauseTime)
		return TGO::GetTotalElapsedGameTimeWithPause();
	else
		return TGO::GetTotalElapsedGameTime();
}





void TDialogueEngine::SkipDialog(bool bTriggerEvents) // FUNCTION: SHH 0x10123830
{
	if (m_bSkipping)
		return;
	ICutscene::SetLastCutSceneWasSkipped(true);
	m_skipTime = GetDialogueTime(false);
	m_bSkipping = true;
	m_bTriggerSkipEvents = bTriggerEvents;
	while (Playing.Length() || Queued.Length() || Stopped.Length())
	{
		TickDialog(0.2f);
		Threading_Sleep(0.03f, false);
		m_skipTime += 0.2f;
	}
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer && pPlayer->pState->IsCurCategory(1, 12, 23))
	{
		TArray<IObject *> dList;
		TGO::List_GetNearObject(dList, TProximity(pPlayer->Mtx_GetPosition(), 100.0f), ICharacter::GetClassScriptDef(), true, -1, false);
		for (int i = 0; i < dList.Length(); i++)
		{
			((ICharacter*)dList[i])->GetFA().SetExpression("", 0.0f, 0.2f);
		}
	}
	CurrentCameraEvent = 0;
	CurrentAnimationEvent = 0;
	CurrentSoundDirection = 0;
	m_bSkipping = false;
}












































void TDialogueEngine::StopThread(int index) // FUNCTION: SHH 0x10123a90
{

	lastStoppedIndex = index;
	CheckThreadFlags(Playing[index].Thread, -1);
}


TDialogueEngine::TDialogueEngine() // FUNCTION: SHH 0x10123ad0
: m_forceTickTime(-1.0f), m_forceQueue(false), m_bEnabled(false), bInitialized(false), m_bIsPrecached(false)
{
	m_skipTime = 0.0f;
	m_hndDialogGeneric = 0;
	m_hndDialogMap = 0;
	LastCameraDirection = 0;
	m_genericPhonemeData = 0;
	m_specificPhonemeData = 0;
	m_cameraAdaptor = 0;
	m_linePlayingLastTick = false;
	m_bHudMode = false;
	m_bOverideHudType = false;
	m_bDialogTablesLoaded = false;
	height = 0.0f;
	HeadPosY = 0.0f;
	TalkerPos.Zero();
	m_bDialogueTreeActive = false;
	Reset();
}


TDialogueEngine::~TDialogueEngine() // STUB: SHH 0x10124130 // Member cleanup uses a larger frame and different unwind funclets. // /Ob1 probe: frame 0x134 vs retail 0x118; retail frame with a 8-store inline call first in the body (+8 IL charged before the first site) or one more inline site after the last one (one more later site)
{
	for (int i = 0; i < Playing.Length(); ++i)
		StopLine(i, true);
	if (m_genericPhonemeData != 0)
	{
		IEngine()->Res()->Unlock(m_genericPhonemeData.m_pResBase, false, false);
		m_genericPhonemeData = 0;
	}
	if (m_specificPhonemeData != 0)
	{
		IEngine()->Res()->Unlock(m_specificPhonemeData.m_pResBase, false, false);
		m_specificPhonemeData = 0;
	}
	if (m_cameraAdaptor)
		delete m_cameraAdaptor;
}







int TDialogueEngine::PlayDialog(IObject* Actor, const TString& Type, const TString& Tag, const TString& ListenerTag, const TString& SpeakerTag, const TString& LineID) // FUNCTION: SHH 0x101244a0
{
	if (!m_bEnabled || !Lines.Length())
		return 0;
	g_feedbackEngine.Add(TFeedbackEngine::E_FB_INFO, "PLAY: ", TString("Actor:%s SpkrTag:%s Type:%s Tag:%s LstnrTag:%s LineID:%s", Actor ? Actor->m_instanceName.ToCharPtr() : "NULL", *SpeakerTag, *Type, *Tag, *ListenerTag, *LineID));
	if (Type.Length() != 3)
	{
		g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Invalid 'Type' specified ['%s']", *Type));
		return 0;
	}
	ICharacter* pChar = rtti_cast<ICharacter>(Actor);
	if (pChar)
	{
		if (pChar->DLG.m_bDisabled)
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Character cannot speak as his dialogue has been disabled"));
			return 0;
		}
		if (!CanCharacterPlayType(pChar, Type))
			return 0;
	}
	TString LineSpec;
	int count = CreateLineSpec(LineSpec, Actor, Type, ListenerTag, SpeakerTag, LineID);
	if (count < 4 && Tag == "")
	{
		g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Could not determine enough information to query database. ['%s']", *LineSpec));
		return 0;
	}
	TConsoleDebugDisplayDialogLoad::BeginAddLine(Actor);
	int ret = PlayDialogLine(Actor, LineSpec, Tag, 1, -1);
	TConsoleDebugDisplayDialogLoad::EndAddLine();
	return ret;
}








































int TDialogueEngine::FindPlayingIndex(int index) // FUNCTION: SHH 0x10124780
{
	for (int i = 0; i < Playing.Length(); ++i)
		if (Playing[i].Index == index)
			return i;
	return -1;
}



int TDialogueEngine::FindPlayingThread(int thread) // FUNCTION: SHH 0x101247e0
{
	for (int i = 0; i < Playing.Length(); ++i)
		if ((Playing[i].Thread & 0x00ffffff) == thread)
			return i;
	return -1;
}



void TDialogueEngine::ClearTalkerData() // FUNCTION: SHH 0x10124850
{
	CurrentSoundDirection = 0;
	CurrentAnimationDirection = 0;
	CurrentCameraDirection = 0;
	CurrentCameraFocusTag.Empty();
	m_talker = 0;
	m_listener = 0;
	CurrentLineType = "";
	CurrentLineIndex = -1;
	CurrentEvent.Empty();
}



void TDialogueEngine::NoteActorDestroyed(IObject* Actor) // FUNCTION: SHH 0x101248c0
{





	ASSERTMSG(this, TErrorString("NoteActorDestroyed being called on a NULL dialogue engine!"));
	for (int i = 0; i < Playing.Length(); i++)
	{
		if (Playing[i].Actor == Actor)
		{
			if (Playing[i].Index == CurrentLineIndex)
				ClearTalkerData();
			Playing[i].Actor = 0;
			break;
		}
	}
	for (int i = 0; i < Queued.Length(); i++)
	{
		if (Queued[i].Actor == Actor)
		{
			Queued.Remove(i);
			i--;
		}
	}
}
void TDialogueEngine::QueueStoppedLine(int Index, float deltaTime) // FUNCTION: SHH 0x10124a60
{
	TDialogueLine& line = Lines[Playing[Index].Index];
	float maxTime = 0.0f;
	for (TSList<TDialogueEvent>::iterator it = line.DialogueEvents.begin(); it != line.DialogueEvents.end(); ++it)
	{
		if (it.pNode->item.m_startTime > maxTime)
			maxTime = it.pNode->item.m_startTime;
	}
	maxTime += Playing[Index].StartTime;
	if (maxTime >= GetDialogueTime(IsHudType(Playing[Index].Thread)) - deltaTime)
		Stopped.Add(TDialogueStopped(Playing[Index].Thread, Playing[Index].Index, Playing[Index].StartTime, maxTime));
}

void TDialogueEngine::StopLine(int Index, bool bForceStopSound) // FUNCTION: SHH 0x10124c10
{
	if (Playing[Index].Actor && Playing[Index].Index == CurrentLineIndex)
		ClearTalkerData();

	if (Playing[Index].m_pSound)
	{
		GSound* pSound = Playing[Index].m_pSound;
		if (bForceStopSound || m_bSkipping)
		{
			pSound->Stop();
			TSoundAPI::GetSingleton()->StopDuck();
		}

		for (int i = 0; i < Playing.Length(); ++i)
		{
			if (Index != i && Playing[i].m_pSound == pSound)
				return;
		}

		if (ICharacter* pChar = rtti_cast<ICharacter>(Playing[Index].Actor))
		{
			if (pChar->m_pMesh)
				pChar->GetFA().StopPhonemeData();
		}

		TAudioDeleteMonitor adm;
		adm.m_pSound = pSound;
		m_dAudioPendingDelete.Add(adm);
		Playing[Index].m_pSound = 0;
	}
}

























void TDialogueEngine::SetThreadFlags(int _Thread, int _Flags) // FUNCTION: SHH 0x10124db0
{
	int Thread = _Thread & 0x00ffffff;
	int flags = _Flags & 0xff000000;
	int Index = FindPlayingThread(Thread);
	if (Index >= 0)
	{
		if ((Playing[Index].Thread & 0xff000000) != flags)
		{
			CheckThreadFlags(flags, 1);
			CheckThreadFlags(Playing[Index].Thread, -1);
			Playing[Index].Thread = (Playing[Index].Thread & 0xff000000) | Thread | flags;
		}
	}
	else
	{
		for (Index = 0; Index < Queued.Length(); Index++)
		{
			if ((Queued[Index].Thread & 0x00ffffff) == Thread)
				break;
		}
		if (Index != Queued.Length())
		{
			if ((Queued[Index].Thread & 0xff000000) != flags)
			{
				Queued[Index].Thread = (Queued[Index].Thread & 0xff000000) | Thread | flags;
			}
		}
		else
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Unable to find thread '%d' in order to set thread flags [%8X]", Thread, flags));
		}
	}
}













void TDialogueEngine::SetCameraAdaptor(TDialogueCameraFuncAdaptor* newAdaptor) // FUNCTION: SHH 0x10124fc0
{

	if (newAdaptor)
	{
		if (m_cameraAdaptor)

			delete m_cameraAdaptor;

		m_cameraAdaptor = newAdaptor;
	}
}




void TDialogueEngine::CheckThreadFlags(int flags, int incdec) // FUNCTION: SHH 0x10125010
{
	if ((flags & 0x01000000) && incdec)
	{
		m_cinematicLockCount += incdec;
		if (m_cinematicLockCount == 0)
		{
			((ICinematicsManager*)ICinematicsManager::GetSingleton())->Pause(false);
		}
		else if (incdec > 0 && m_cinematicLockCount == 1)
		{
			((ICinematicsManager*)ICinematicsManager::GetSingleton())->Pause(true);
		}
	}
	if (flags & 0x02000000)
	{
		if (incdec)
		{
			m_cameraLockCount += incdec;
			ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
			if (pPlayer)
			{
				pPlayer->pScriptData->lCommandLockCount += incdec;
				if (pPlayer->pScriptData->lCommandLockCount < 0)
					pPlayer->pScriptData->lCommandLockCount = 0;
			}
		}
		TCameraDirection* pDefaultCam = 0;
		if (DefaultCameraDirectionIndex != -1 && !m_bDialogueTreeActive)
		{
			pDefaultCam = &DialogueDirections.m_cameraDirections[DefaultCameraDirectionIndex];
		}
		if (m_cameraLockCount == 0 && incdec)
		{
			if (CurrentCameraDirection == pDefaultCam)
				CurrentCameraDirection = 0;
			m_cameraAdaptor->OnEndDialogue();
		}
		else if (m_cameraLockCount > 0 && !CurrentCameraDirection)
		{
			CurrentCameraDirection = pDefaultCam;
			CurrentCameraFocusTag.Empty();
		}
		if (m_cameraLockCount == 1 && incdec)
		{
			m_cameraAdaptor->OnBeginDialogue();
		}
	}
	if ((flags & 0x04000000) && incdec)
	{
		m_letterBoxLockCount += incdec;
		if (m_letterBoxLockCount == 0)
		{
			if (((ILetterBox*)ILetterBox::GetSingleton())->IsClosed())
				((ILetterBox*)ILetterBox::GetSingleton())->Activate(false, 0.5f, 0.125f);
		}
		else if (incdec > 0 && m_letterBoxLockCount == 1)
		{
			if (!((ILetterBox*)ILetterBox::GetSingleton())->IsClosed())
				((ILetterBox*)ILetterBox::GetSingleton())->Activate(true, 0.5f, 0.125f);
		}
	}
}


























void TDialogueEngine::ForceNextTickTime(float DeltaTime) // FUNCTION: SHH 0x101252a0
{
	m_forceTickTime = DeltaTime;
}





bool TDialogueEngine::HasCinematicElapsed(float time) // FUNCTION: SHH 0x101252c0
{
	IStreamedCinematicManager* pCinematic = IStreamedCinematicManager::IsStreamingCinePlaying();
	if (pCinematic && !m_bSkipping)
	{
		time -= m_audioLatency + 0.1f;
		float elapsed = pCinematic->GetTickCount();
		return time <= elapsed;
	}
	return true;
}

inline bool TDialogueEngine::IsPauseTimeAbsolute(float pause) { return pause >= 1000.0f; }

void TDialogueEngine::TickDialog(float DeltaTime) // FUNCTION: SHH 0x10125350
{
	if (!m_bEnabled)
		return;


	int previousPlayingCount;
	bool isLinePlaying;
	float tickTimeError = 0.0f;
	bool isLineQueued;


	if (m_forceTickTime >= 0.0)
	{

		tickTimeError = DeltaTime - m_forceTickTime;
		m_forceTickTime = -1.0f;
	}




	if (!Lines.Length() || DeltaTime == 0.0)
		return;
	for (int i = m_dAudioPendingDelete.Length() - 1; i >= 0; --i)
	{
		TAudioDeleteMonitor& monitor = m_dAudioPendingDelete[i];
		if (!monitor.m_pSound->IsPlaying())
		{

			monitor.m_timer -= DeltaTime;
			if (monitor.m_timer < 0.0)
			{
				delete monitor.m_pSound;
				m_dAudioPendingDelete.Remove(i);
				if (!IsDialoguePlaying())
					TSoundAPI::GetSingleton()->StopDuck();
			}
		}
	}






	isLineQueued = false;


	isLinePlaying = false;














	for (int i = 0; i < Playing.Length(); ++i)
	{













		Playing[i].Elapsed += DeltaTime;





		Playing[i].ErrorTime += tickTimeError;




		bool frozen = gGame->m_bDialogFrozen;
		GSound* pSound = Playing[i].m_pSound;


		if (((!pSound || (!pSound->IsPlaying() && !pSound->IsPreparing())) && Playing[i].StopTime < GetDialogueTime(IsHudType(Playing[i].Thread))) || frozen)
		{
			previousPlayingCount = Playing.Length();




			QueueStoppedLine(i, DeltaTime);
			StopLine(i, false);



			if (frozen)
				Playing[i].Actor = 0;

			if (Lines[Playing[i].Index].Event.Length() > 0)

				ProcessEvent(*Lines[Playing[i].Index].Event);



			int result = 0;

			if (Playing[i].Actor)
			{
				// BUG: The original clears the speaker before passing it to the follow-up line.
				Playing[i].Actor = 0;
				if (Lines[Playing[i].Index].NextLineIndex != -1)
				{

					bool loops = false;
					if (m_bSkipping)
					{
						short index = Playing[i].Index;
						short next = Lines[index].NextLineIndex;
						while (next != index && next != -1)
							next = Lines[next].NextLineIndex;

						if (next != -1)

							loops = true;
					}


					if (!loops)
						result = StartLine(Playing[i].Actor, Lines[Playing[i].Index].NextLineIndex, i, 0, false);
				}
				else if (Lines[Playing[i].Index].NextLine.Length() > 0)
				{
					result = PlayDialogLine(Playing[i].Actor, Lines[Playing[i].Index].NextLine, TString(""), 1, i);
				}
				else if (Playing[i].Return != -1)
				{
					int returnIndex = Playing[i].Return;
					Playing[i].Return = -1;
					const char* returnLineName = 0;
					if (Lines[returnIndex].ReturnLineIndex != -1)
						returnLineName = *Lines[Lines[returnIndex].ReturnLineIndex].Name;
					else if (Lines[returnIndex].ReturnLine.Length() > 0)
						returnLineName = *Lines[returnIndex].ReturnLine;
					if ((returnLineName && StrNCmp(returnLineName, "HCL", 3) != 0) || StrNCmp(*Lines[Playing[i].Index].Name, "HCL", 3) != 0)
					{
						if (Lines[returnIndex].ReturnLineIndex != -1)
							result = StartLine(Playing[i].Actor, Lines[returnIndex].ReturnLineIndex, i, 0, false);
						else if (Lines[returnIndex].ReturnLine.Length() > 0)
							result = PlayDialogLine(Playing[i].Actor, Lines[returnIndex].ReturnLine, TString(""), 1, i);
					}
				}
			}
			if (previousPlayingCount != Playing.Length() && lastStoppedIndex < i)
				--i;
			if (!result || !Playing[i].Actor)
			{
				StopThread(i);
				Playing.Remove(i);
				--i;
			}
			if (result)
				isLinePlaying = true;
		}
		else
		{
			Lines[Playing[i].Index].TickDialogueLine(Playing[i].Index, Playing[i].StartTime, GetDialogueTime(IsHudType(Playing[i].Thread)), DeltaTime, *this);
			isLinePlaying = true;
		}
	}
	for (int i = 0; i < Queued.Length() && m_playedThisTick < 1; ++i)
	{
		isLineQueued = true;
		int j;

		for (j = 0; j < Playing.Length(); ++j)
		{

			if (Queued[i].Actor == Playing[j].Actor && Playing[j].Actor != TGO::Interface_MasterCamera())
				break;
		}
		if (j == Playing.Length() && (!IsPauseTimeAbsolute(Lines[Queued[i].Index].Pause) || HasCinematicElapsed(Lines[Queued[i].Index].Pause - 1000.0)))
		{
			int queuedCount = Queued.Length();
			int result = StartLine(Queued[i].Actor, Queued[i].Index, -1, Queued[i].Thread, false);
			if (queuedCount == Queued.Length() && result)
			{
				CheckThreadFlags(Queued[i].Thread, 1);
				Queued.Remove(i);
				--i;
			}
		}
	}

	for (int i = 0; i < Stopped.Length(); ++i)
	{
		Lines[Stopped[i].m_index].TickDialogueLine(Stopped[i].m_index, Stopped[i].m_startTime, GetDialogueTime(IsHudType(Stopped[i].m_thread)), DeltaTime, *this);

		if (Stopped[i].m_destroyTime < GetDialogueTime(IsHudType(Stopped[i].m_thread)))
		{
			Stopped.Remove(i);
			--i;
		}
	}

	DialogueInputTick(DeltaTime);






	m_cameraAdaptor->UpdateAdaptor();

	if (!isLinePlaying && !isLineQueued && m_linePlayingLastTick)
		m_cameraAdaptor->OnEndDialogue();


	m_playedThisTick = 0;

	m_linePlayingLastTick = isLinePlaying;
}

int TDialogueEngine::CreateLineSpec(TString& LineSpec, IObject* Actor, const TString& Type, const TString& ListenerTag, const TString& m_SpeakerTag, const TString& LineID) // FUNCTION: SHH 0x101264d0
{
	TString speakerTag = (m_SpeakerTag == "") ? ((Actor && Actor->m_SpeakerTag != "") ? *Actor->m_SpeakerTag : "") : *m_SpeakerTag;
	LineSpec = Type.Caps() + speakerTag.Caps();
	if (ListenerTag != "")
	{
		if (LineSpec.Length() == 3)
			LineSpec += "???";
		LineSpec += TString(*ListenerTag).Caps();
	}
	if (LineID.Length() == 3)
	{
		int len = LineSpec.Length();
		if (len == 3)
			LineSpec += "??????";
		else if (len == 6)
			LineSpec += "???";
		LineSpec += LineID;
	}
	return LineSpec.Length();
}












int TDialogueEngine::FindBestDialogLine(int& Index, IObject* Actor, const TString& LineSpec, const TString& Tag, short ExcludeFlags, bool* pbTimersBlocked, bool* pbCannotFindListener) // FUNCTION: SHH 0x10126750
{
	TArray<TDialogueLine*> Matches;
	Index = FindMatchingLines(LineSpec, Matches, ExcludeFlags);

	if (Matches.Length() > 0)
	{
		enum { SCORE_FLOOR = -9999999, TAG_BONUS = 100000, CONDITION_BONUS = 1500, GENERIC_PENALTY = 1000, PLAY_COUNT_PENALTY = 1000 };


		int BestScore = SCORE_FLOOR;
		int BestLineIndex = -1;


		if (pbTimersBlocked)
			*pbTimersBlocked = false;
		const TString& type = LineSpec.Left(3);
		int typeIndex = GetTypeIndex(type, -1);
		TDialogueType& t = Types[typeIndex];



		bool bRandom = t.m_bRandomize;



		float time = GetDialogueTime(false);
		const char* pTag = *Tag;

		bool bIsRecID = Tag.Length() == 6 && IsDigit(pTag[4]) && IsDigit(pTag[5]);
		IObject* pOrigin = Actor ? Actor : TGO::GetPlayer();
		TArray<IObject*> dList;
		TGO::List_GetNearObject(dList, TProximity(pOrigin->Mtx_GetPosition(), 800.0f), 0x800000);








		for (int i = 0; i < Matches.Length(); ++i)
		{
			TDialogueLine* pLine = Matches[i];
			int Score = 0;


			if (!Tag.IsEmpty())
			{

				if (bIsRecID)
				{

					if (pLine->SoundName != Tag)

						continue;
				}
				else
				{
					if (pLine->Tag != Tag)

						continue;
				}
			}
			else if (!pLine->Tag.IsEmpty())
			{



				if (Actor && Actor->m_DialogueTag == pLine->Tag)

					Score += TAG_BONUS;
				else

					continue;
			}
			if (StrNCmp(pLine->Name.GetSubStr(6), "___", 3) != 0)
			{


				bool foundListener = false;



				for (int j = 0; j < dList.Length(); ++j)
				{


					if (StrNCmp(pLine->Name.GetSubStr(6), *dList[j]->m_SpeakerTag, 3) == 0)
					{

						foundListener = true;

						break;
					}
				}
				if (!foundListener)
				{
					if (pbCannotFindListener)
						*pbCannotFindListener = true;
					continue;
				}
			}
			if (CheckMissionType(pLine->Remap, false) < 0)
				continue;




			if (pLine->Conditional.Length() > 0)
			{
				if (Conditional(Actor, *pLine->Conditional, &t) <= 0)
					continue;
				else
				{
					Score += CONDITION_BONUS;
					if (StrStr(*pLine->Conditional, "SpecialCondition"))
						Score += CONDITION_BONUS;
				}
			}
			if (t.m_minTimeSame > 0.0 && pLine->LastTimePlayed > 0.0 && static_cast<double>(time) - pLine->LastTimePlayed < t.m_minTimeSame)
			{
				if (pbTimersBlocked)
					*pbTimersBlocked = true;
				continue;
			}
			if (StrNCmp(pLine->Name.GetSubStr(12), "GEN", 3) == 0)
				Score -= GENERIC_PENALTY;
			Score -= AToI(*pLine->Name.Mid(9, 3));
			Score -= pLine->PlayedCount * PLAY_COUNT_PENALTY;
			if (bRandom)
				Score += static_cast<int>(TGO::Rand(3000.0f));
			if (Score < BestScore)
				continue;
			BestScore = Score;
			BestLineIndex = pLine->Remap;
		}
		Index = BestLineIndex;
	}
	return Matches.Length();
}
bool TDialogueEngine::IsThreadPlaying(int _Thread) // FUNCTION: SHH 0x10126fa0
{
	enum { THREAD_ID_MASK = 0x00ffffff }; // Name inferred from the thread lookup.
	int Thread = _Thread & THREAD_ID_MASK; // Local name reconstructed from its use.
	for (int i = 0; i < Playing.Length(); ++i)
	{
		if ((Playing[i].Thread & THREAD_ID_MASK) == Thread)
			return true;
	}

	for (int j = 0; j < Queued.Length(); ++j)
	{
		if ((Queued[j].Thread & THREAD_ID_MASK) == Thread)
			return true;
	}
	return false;
}
enum { THREAD_CGC = 0x02000000 }; // Name inferred from IsCGCPlaying.
bool TDialogueEngine::IsCGCPlaying() const // FUNCTION: SHH 0x10127060
{
	for (int i = 0; i < Playing.Length(); ++i)
	{
		if (Playing[i].Thread & THREAD_CGC)
			return true;
	}
	return false;
}

bool TDialogueEngine::IsDialoguePlaying() // FUNCTION: SHH 0x101270c0
{


	bool bPlaying = false;
	bPlaying |= Playing.Length() > 0;
	bPlaying |= Queued.Length() > 0;
	if (!bPlaying)
	{
		TSoundAPI::GetSingleton()->StopDuck();
	}
	return bPlaying;
}


bool TDialogueEngine::IsTypePlaying(const char* Type) // FUNCTION: SHH 0x10127130
{
	for (int i = 0; i < Playing.Length(); ++i)
	{
		if (StrNCmp(Lines[Playing[i].Index].Name.GetBufPtr(), Type, 3) == 0)
			return true;
	}
	return false;
}

bool TDialogueEngine::IsLineSpecial(int Index) // FUNCTION: SHH 0x101271c0
{

	if (Index >= 0 &&
		Lines[Index].PlayedCount == 0 &&
		AToI(*Lines[Index].Name.Mid(9, 3)) < 800 &&
		((Lines[Index].Tag != "" && StrLen(*Lines[Index].Tag) != 3) ||
			Lines[Index].Conditional.Length() > 0))
	{
		return true;
	}
	return false;
}

int TDialogueEngine::IsObjectTalking(IObject* pObject) // FUNCTION: SHH 0x10127350
{
	for (int i = 0; i < Playing.Length(); ++i)
	{
		if (Playing[i].Actor == pObject)
			return i;
	}
	return -1;
}




int TDialogueEngine::PlayDialogLine(IObject* Actor, const TString& LineSpec, const TString& Tag, short ExcludeFlags, int ExistingSlot) // FUNCTION: SHH 0x101273b0
{
	if (!m_bEnabled)
		return 0;
	if (m_bDialogueTreeActive)
	{
		for (int i = 0, numLines = Lines.Length(); i < numLines; ++i)
		{
			if (Lines[i].Tag == Tag)
				return StartLine(Actor, i, ExistingSlot, 0, false);
		}
		g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Could not match Tag '%s'", *Tag));
		return 0;
	}
	int Index;
	bool bTimersBlocked = false;
	bool bCannotFindListener = false;
	int matchCount = FindBestDialogLine(Index, Actor, LineSpec, Tag, ExcludeFlags, &bTimersBlocked, &bCannotFindListener);
	if (matchCount == 0)
	{
		g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Could not find any matching dialog lines for '%s'", *LineSpec));
		return 0;
	}
	if (Index == -1)
	{
		if (bTimersBlocked)
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Match found but timers blocked this line from playing"));
		}
		else if (bCannotFindListener)
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Match found but 'Listener' field (in db) specifies character that doesn't exist"));
		}
		else if (!Tag.IsEmpty())
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Match found but could not match Tag '%s'", *Tag));
		}
		else
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Match found but 'Conditions' could not be resolved"));
		}
		return 0;
	}
	return StartLine(Actor, Index, ExistingSlot, 0, false);
}

























void TDialogueEngine::StopTrivialDialogLines(unsigned int killPriority) // FUNCTION: SHH 0x10127740
{
	for (int i = Playing.Length() - 1; i >= 0; --i)
	{
		if (Lines[Playing[i].Index].Priority >= killPriority)
		{
			StopLine(i, true);
			StopThread(i);
			Playing.Remove(i);
		}
	}
}



void TDialogueEngine::StopDialogLine(int thread, bool bImmediatelyStopAudio) // FUNCTION: SHH 0x101277f0
{
	int index = FindPlayingThread(thread);
	if (index >= 0)
	{
		StopLine(index, bImmediatelyStopAudio);
		StopThread(index);
		Playing.Remove(index);
	}
}

void TDialogueEngine::StopActorThreads(IObject* actor) // FUNCTION: SHH 0x10127850
{
	for (int i = Playing.Length() - 1; i >= 0; --i)
	{
		if (Playing[i].Actor == actor)
			StopDialogLine(Playing[i].Thread, true);
	}
}






IObject* TDialogueEngine::GetActorFromTag(const TString& tag) // FUNCTION: SHH 0x101278d0
{



	IObject* pObj = 0;
	if (tag.Length() == 0 && CurrentLineIndex > 0)
	{
		int index = FindPlayingIndex(CurrentLineIndex);
		if (index > -1)
			pObj = Playing[index].Actor;
	}



	if (!pObj)
	{
		TString temp;
		pObj = GetSpeakerActor(tag, temp);
	}
	return pObj;
}
IObject* TDialogueEngine::GetSpeakerActor(const TString& SpeakerTag, const TString& Tag) // FUNCTION: SHH 0x10127990
{
	IObject* bestObj = 0;
	float dist = 0.0f;
	float bestDist = 0.0f;
	if (SpeakerTag.Length() || Tag.Length())
	{
		TVector camPos = TGO::Interface_MasterCamera()->Mtx_GetPosition();
		TArray<IObject*> dList;
		TGO::List_GetNearObject(dList, TProximity(), 0x800000);
		if (g_bHackStickyHeadTracking)
		{
			TArray<IObject*> supplementalList;
			TGO::List_GetNearObject(supplementalList, TProximity(), IPoint::GetClassScriptDef(), true, -1, false);
			dList.Add(supplementalList);
		}
		for (int i = 0; i < dList.Length(); ++i)
		{
			IObject* pObj = dList[i];
			if (pObj->m_SpeakerTag == SpeakerTag)
			{
				dist = (camPos - pObj->Mtx_GetPosition()).LengthSquared();
				if (!bestObj || dist < bestDist)
				{
					bestObj = pObj;
					bestDist = dist;
				}
			}
			if (Tag.Length() && pObj->m_DialogueTag == Tag)
			{
				bestObj = pObj;
				break;
			}
		}
		if (bestObj)
			return bestObj;
	}
	return TGO::Interface_MasterCamera();
}







IObject* TDialogueEngine::GetListenerActor(IObject* Talker, const TString& ListenerTag) // FUNCTION: SHH 0x10127d90
{
	IObject* bestObj = 0;
	bool bMatched = false;
	float bestDist = 640000.0f;
	TArray<IObject*> dList;
	TGO::List_GetNearObject(dList, TProximity(Talker->Mtx_GetPosition(), 800.0f), 0x800000);
	if (g_bHackStickyHeadTracking)
	{
		TArray<IObject*> supplementalList;
		TGO::List_GetNearObject(supplementalList, TProximity(), IPoint::GetClassScriptDef(), true, -1, false);
		dList.Add(supplementalList);
	}
	for (int i = 0; i < dList.Length(); ++i)
	{
		IObject* pObj = dList[i];
		if (pObj != Talker)
		{
			float dist = (pObj->Mtx_GetPosition() - Talker->Mtx_GetPosition()).LengthSquared();
			if (pObj == TGO::GetPlayer())
				dist *= 0.2f;
			if ((!bMatched && dist < bestDist) || pObj->m_SpeakerTag == ListenerTag)
			{
				if (bestObj && bestObj->m_SpeakerTag == ListenerTag)
				{
					if (dist > bestDist || pObj->m_SpeakerTag != ListenerTag)
						continue;
				}
				if (pObj->m_SpeakerTag == ListenerTag)
					dist *= 0.01f;
				bestObj = pObj;
				bestDist = dist;
			}
		}
	}
	return bestObj;
}





int TDialogueEngine::StartExplicitLine(IObject* Actor, TString ID) // FUNCTION: SHH 0x101282a0
{
	if (!m_bEnabled)
		return 0;
	for (int i = 0; i < Lines.Length() - 1; i++)
	{
		if (StrICmp(*ID, *Lines[i].SoundName) == 0)
			return StartLine(Actor, i, -1, 0, false);
	}
	IEngine()->Console()->printf(TString("Unable to play dialogue line '%s'", *ID));
	return -1;
}


































void TDialogueEngine::PlayDialogAsUnmanagedSound(const char* nameID) // FUNCTION: SHH 0x10128410
{
	static GSound sound;
	if (!sound.IsPlaying() && sound.Init("English", nameID))
	{
		sound.Set3D(false);
		sound.Play();
	}
}







int TDialogueEngine::GetNextThread(int idx) // FUNCTION: SHH 0x101284c0
{
	enum { THREAD_ID_MASK = 0x00ffffff, THREAD_HUD = 0x08000000 }; // Names inferred from the thread allocation and HUD test.
	int thread = NextThread & THREAD_ID_MASK;
	++NextThread;
	if (!thread)
		++thread;
	if (m_bOverideHudType || StrNCmp(Lines[idx].Name.GetBufPtr(), "HUD", 3) == 0)
		thread |= THREAD_HUD;

	return thread;
}

int TDialogueEngine::StartLine(IObject* Actor, int Index, int ExistingSlot, int ExistingThread, bool bForceOverride) // FUNCTION: SHH 0x10128550
{
	lastLocalizedText = Lines[Index].GetLocalizedText();

	if (!m_bEnabled)
		return 0;

















	TDialogueType& type = Types[Lines[Index].TypeIndex];









	bool bCameraLine = false;

	TString SpeakerTag = Lines[Index].Name.Mid(3, 3);




	if (bCameraLine || !Actor || (SpeakerTag != Actor->m_SpeakerTag && !bForceOverride))
	{



		if (bCameraLine)
			Actor = TGO::Interface_MasterCamera();
		else if (!Actor)

			Actor = GetSpeakerActor(Lines[Index].Name.Mid(3, 3), Lines[Index].Tag);
	}






















	ICharacter* pSpeaker = rtti_cast<ICharacter>(Actor);


	if (pSpeaker && pSpeaker->DLG.m_bDisabled)
	{

		g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Character cannot speak as his dialogue has been disabled"));
		return 0;
	}
	bool bQueue = m_forceQueue;

	if (Playing.Length() >= 3 && ExistingSlot == -1)
	{
		bool bFound = false;
		for (int i = 0; i < Playing.Length(); i++)
		{

			int diff = Lines[Playing[i].Index].Priority - Lines[Index].Priority;

			if (bForceOverride || diff > 0)
			{
				StopLine(i, true);
				StopThread(i);
				Playing.Remove(i);
				bFound = true;
				break;
			}
			else if (diff == 0)
			{
				bQueue = true;
				bFound = true;
			}
		}
		if (!bFound)
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Blocked - Too many higher priority lines playing already"));
			return 0;
		}
	}
	if (!bForceOverride)
	{

		for (int i = 0; i < Playing.Length(); i++)
		{

			if ((!type.m_bMultipleSpeak && !Types[Lines[Playing[i].Index].TypeIndex].m_bMultipleSpeak && Playing[i].Actor) || (Playing[i].Actor == Actor && Actor != TGO::Interface_MasterCamera()))
			{


				int diff = Lines[Playing[i].Index].Priority - Lines[Index].Priority;
				if ((diff < 0 && !type.m_bCanQueue) || (diff == 0 && !type.m_bCanOverride && !type.m_bCanQueue))
				{

					g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Already playing line '%s' that blocks '%s'", *Lines[Playing[i].Index].Name, *Lines[Index].Name));
					return 0;
				}
				else if (diff > 0)
				{
					StopLine(i, true);
					StopThread(i);
					Playing.Remove(i);
					if (ExistingSlot != -1 && i < ExistingSlot)
						ExistingSlot--;
					break;
				}
				else
				{
					bQueue = true;
					break;
				}
			}
		}
	}


	float pause = Lines[Index].Pause;
	if (IsPauseTimeAbsolute(pause) && !HasCinematicElapsed(pause - 1000.0))
		bQueue = true;
	int thread;

	if (bQueue || m_playedThisTick >= 1)
	{
		if (!IsPauseTimeAbsolute(pause) && (!type.m_bCanQueue || ExistingThread != 0))
			return 0;
		int queueIndex = Queued.Add(TDialogueQueued());
		if (ExistingSlot != -1)
			thread = Playing[ExistingSlot].Thread;
		else if (ExistingThread != 0)
			thread = ExistingThread;
		else
			thread = GetNextThread(Index);
		Queued[queueIndex].Thread = thread;
		Queued[queueIndex].Actor = Actor;
		Queued[queueIndex].Index = Index;
		return thread;
	}
	if (!ExistingThread)
	{
		for (int i = 0; i < Queued.Length(); i++)
		{
			if (Queued[i].Actor == Actor && Lines[Queued[i].Index].Priority > Lines[Index].Priority)
			{
				Queued.Remove(i);
				i--;
			}
		}
	}


	int originalIndex = Index;
	Index = CheckMissionType(Index, true);
	if (Index < 0)
	{
		g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Could not find a line to play for this specific player character that matches: %s", *Lines[originalIndex].Name));
		return 0;
	}
	int slot;
	if (ExistingSlot != -1)
	{
		slot = ExistingSlot;
		thread = Playing[slot].Thread;
	}
	else
	{
		slot = Playing.Add(TDialoguePlaying());
		if (ExistingThread != 0)
			thread = ExistingThread;
		else
			thread = GetNextThread(Index);
	}

	localization::TText localizedText = Lines[Index].GetLocalizedText();





	float duration = 0.0f;
	GSound* pSound = NULL;
	bool bSoundLoaded = false;
	bool bNoAudio = (Lines[Index].Flags & 4) != 0;

	int soundHandle = 0;
	if (!m_bSkipping && !bNoAudio)
	{
		pSound = new GSound;
		bool bEvent = StrNCmp(*Lines[Index].Name, "EVT", 3) == 0;
		bSoundLoaded = pSound->Init("English", *Lines[Index].SoundName);
		if (!bSoundLoaded)
		{
			delete pSound;
			pSound = NULL;
			duration = 0.0f;
		}
		Playing[slot].m_pSound = pSound;
	}
	else
		duration = 0.0f;



	if (!IsPauseTimeAbsolute(pause))
		duration += pause;
	Playing[slot].Thread = thread;
	Playing[slot].Index = Index;
	Playing[slot].Actor = Actor;

	Playing[slot].StartTime = GetDialogueTime(IsHudType(thread)) - 0.001f;
	Playing[slot].StopTime = Playing[slot].StartTime + duration;


	Playing[slot].AudioLatency = 0.0f;
	Playing[slot].Elapsed = 0.0f;
	if (IStreamedCinematicManager::IsStreamingCinePlaying()) {} // R36: the original's then-branch is empty (retail tests, then jumps over nothing)
	else Playing[slot].StopTime += 0.25f;
	if (ExistingSlot == -1 || Playing[slot].Return == -1)
		Playing[slot].Return = (Lines[Index].ReturnLineIndex == -1 && Lines[Index].ReturnLine.Length() <= 0) ? -1 : Index;

	IObject* pTalker = Actor;
	IObject* pListener = NULL;











	if (bSoundLoaded)
	{
		bool bDuck = StrNCmp(*Lines[Index].Name, "CIN", 3) == 0 || (TGO::Cine_IsCutsceneRunning() && pTalker == TGO::GetPlayer());
		bool b2D = m_bHudMode | bDuck;






		if (!b2D && pTalker)
			pSound->LinkToObject(pTalker->id);
		else
			pSound->Set3D(false);

		if (bDuck)
			TSoundAPI::GetSingleton()->StartDuck();
		pSound->Play();
		soundHandle = pSound->mHandle;
		m_playedThisTick++;
	}


	else if (!m_bSkipping && !bNoAudio)
	{

		g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Could not load '%s' audio. WAV probably does not exist in XAct project.", *Lines[Index].SoundName));
	}

	if (pTalker)
	{
		if (Lines[Index].Name[0] != 'H')

			pListener = GetListenerActor(pTalker, Lines[Index].Name.Mid(6, 3));


		bool bTTP = StrNCmp(*Lines[Index].Name, "TTP", 3) == 0;


		if (bTTP && pListener)
		{


			int talking = IsObjectTalking(pListener);


			if (talking >= 0)
			{
				StopLine(talking, true);
				StopThread(talking);

				Playing.Remove(talking);
				if (talking < slot)
					slot--;
			}
		}




		ICameraControlManager* pCamera = TGO::Interface_MasterCamera();




		TVector camPos = pCamera->Mtx_GetPosition();

		if (CurrentLineIndex == -1 || !pTalker || Lines[Index].Priority < Lines[CurrentLineIndex].Priority
			|| (Lines[Index].Priority == Lines[CurrentLineIndex].Priority
				&& (bTTP || !TGO::GetObject(m_talker, false) || pTalker->GetID() == m_talker
					|| (camPos - pTalker->Mtx_GetPosition()).LengthSquared() <= (camPos - TGO::GetObject(m_talker, false)->Mtx_GetPosition()).LengthSquared())))



		{

			m_talker = pTalker ? pTalker->GetID() : 0;

			m_listener = pListener ? pListener->GetID() : 0;



			CurrentLineType = TString(*Lines[Index].Name.Left(3));
			CurrentLineIndex = Index;
		}
		if (!m_bSkipping)


		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(pTalker);

			if (!localizedText.IsEmpty() && !bNoAudio)



			{
				localization::TText speakerName;
				if (pCharacter && pCharacter->pBaseInformation)
					speakerName = pCharacter->GetSpeakerName();
				else if (pTalker->m_SpeakerTag.Length() != 0)


				{
					char buffer[256];
					sprintf(buffer, "IDS_SPEAKER_%s", *pTalker->m_SpeakerTag);
					speakerName = IStandard->base.pIF->pStringTable->GetLocalText(TIDString(buffer), 0);
				}
				else
				{
					char buffer[256];
					sprintf(buffer, "IDS_SPEAKER_");
					unsigned int length = StrLen(buffer);
					StrNCpy(buffer + length, *Lines[Index].SoundName, 3);
					buffer[length + 3] = 0;
					speakerName = IStandard->base.pIF->pStringTable->GetLocalText(TIDString(buffer), 0);
				}


				TGCoreInterface::GetGCoreInterface()->DisplayDialogText(thread, speakerName, localizedText, pTalker, soundHandle, *Lines[Index].Name, 0.0f);

			}
			if (pCharacter && type.m_expressionIndex > 1)
				pCharacter->GetFA().SetExpression(*Expressions[type.m_expressionIndex - 1].Name, MathMax(IStandard->base.pIF->pDynamicParams->expressionTweenTime, duration - 0.4f), IStandard->base.pIF->pDynamicParams->expressionTweenTime);

			if (pCharacter && pListener)
			{















				TTargetConditionBase* pCondition = pCharacter->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
				TTC_DialogDirectorControl* pDirector = rtti_cast<TTC_DialogDirectorControl>(pCondition);
				if (pDirector)
				{
					pDirector->TurnOn(pListener);
					pDirector->DisableForExpressiveHeadMovement(false, 1.0e38f);
					if (Lines[Index].SoundName == TString("ELE710"))
						pDirector->DisableForExpressiveHeadMovement(true, 1.0e38f);
				}
			}
		}
	}
	Lines[Index].PlayedCount++;

	CheckThreadFlags(thread, 0);



	if (!m_bSkipping && pTalker)
		Playing[slot].Phonemes = PlayPhonemeData(pTalker, *Lines[Index].SoundName, pSound);

	Lines[Index].TickDialogueLine(Index, Playing[slot].StartTime - 0.001f, Playing[slot].StartTime, 0.0011f, *this);
	SetPlayedTimers(Actor, Index);
	return thread;
}





int TDialogueEngine::CheckMissionType(int Index, bool FindAlternative) // FUNCTION: SHH 0x1012ac20
{
	return Index;
}






























































int StrNCmpWild(const char* A, const char* B, int Count) // FUNCTION: SHH 0x1012ac30
{

	int i;
	for (i = 0; i < Count; ++i)
	{
		if (A[i] != '?' && B[i] != '_' && A[i] != B[i])
			return i;
	}
	return i;
}






int TDialogueEngine::FindMatchingLines(const TString& LineSpec, TArray<TDialogueLine *>& Matches, short ExcludeFlags) // FUNCTION: SHH 0x1012ac90
{
	int i = 0;
	int lastLine = -1;
	int Len = LineSpec.Length();
	int wildPos = LineSpec.InStr("?");
	if (wildPos >= 0)
		wildPos = MMin(6, wildPos);
	else
		wildPos = MMin(6, Len);
	if (wildPos > 0 && Lines.Length() > 1)
	{
		int best = 0;
		int low = 0;
		int high = Lines.Length() - 1;
		while (low <= high)
		{
			i = low + (high - low) / 2;
			int cmp = StrNCmp(*LineSpec, *Lines[i].Name, wildPos);
			if (cmp == 0)
			{
				best = i;
				cmp--;
			}
			if (cmp < 0)
				high = i - 1;
			else
				low = i + 1;
		}
		i = best;
	}
	for (; i < Lines.Length(); i++)
	{
		int matchLen = StrNCmpWild(*LineSpec, *Lines[i].Name, Len);
		if (matchLen == Len)
		{
			if (!(ExcludeFlags & Lines[i].Flags))
			{
				Matches.Add(&Lines[i]);
				lastLine = i;
			}
		}
		else if (matchLen < wildPos)
		{
			break;
		}
	}
	return lastLine;
}
























void TDialogueEngine::Reset() // FUNCTION: SHH 0x1012aed0
{
	for (int i = 0; i < Playing.Length(); i++)
		StopLine(i, true);
	for (int i = 0; i < m_dAudioPendingDelete.Length(); i++)
		delete m_dAudioPendingDelete[i].m_pSound;
	m_dAudioPendingDelete.Reset();
	m_audioLatency = 0.0f;
	lastStoppedIndex = -1;
	CurrentLineIndex = -1;
	DefaultCameraDirectionIndex = -1;
	DefaultSoundDirectionIndex = -1;
	ClearTalkerData();
	CurrentCameraEvent = 0;
	CurrentAnimationEvent = 0;
	CurrentSoundEvent = 0;
	m_pConditionOverride = 0;
	m_bSkipping = false;
	m_cinematicLockCount = 0;
	m_cameraLockCount = 0;
	m_letterBoxLockCount = 0;
	bInitialized = false;
	Missions.Reset();
	Types.Reset();
	Speakers.Reset();
	Expressions.Reset();
	Actions.Reset();
	Channels.Reset();
	Lines.Reset();
	Playing.Reset();
	Queued.Reset();
	Stopped.Reset();
	DialogueDirections.Reset();
	Shortcuts.Reset();
	m_bDialogTablesLoaded = false;
	ExpressionData.Reset();
	IStandard->base.pIF->pStringTable->UnloadLanguageTable(3);
	dQueryTalkerList.Reset();
	dQueryObjectList.Reset();
	delete m_cameraAdaptor;
	m_cameraAdaptor = 0;
}








void TDialogueEngine::OnMapUnload() // FUNCTION: SHH 0x1012b1c0
{
}




void TDialogueEngine::InitDialog() // FUNCTION: SHH 0x1012b1d0
{
	m_dDialogCondition.Clear();
	TProximity prox;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(m_dDialogCondition), prox, IDialogCondition::GetClassScriptDef(), true, 0xffffffff, false);
	for (int i = m_dDialogCondition.Length() - 1; i >= 0; --i)
	{
		const char* pDesc = m_dDialogCondition[i]->Description();
		if (!pDesc || !pDesc[0])
			m_dDialogCondition.Remove(i);
	}
	NextThread = 1;
	if (bInitialized)
	{
		Log(TString("Dialog Engine - Reinitialized"));
	}
	else
	{
		bInitialized = true;
		m_cameraAdaptor = new TDialogueCameraFuncAdaptor_Default(this);
	}
}














void TDialogueEngine::SetPlayedTimers(IObject* pObject, int index) // FUNCTION: SHH 0x1012b400
{
	float time = GetDialogueTime(false);

	TDialogueLine& l = Lines[index];
	TDialogueType& t = Types[l.TypeIndex];

	l.LastTimePlayed = time;
	t.m_lastSpokenTime = time;

	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	if (pCharacter)
	{
		pCharacter->DLG.LastAttemptedSpeakTime = time;
		pCharacter->DLG.LastSpeakTime = time;
		pCharacter->DLG.LastSpokenLine = index;
		if (VerifyCharacterTypeTableExists(pCharacter))
		{
			TDialogueCharTable& ct = pCharacter->DLG.m_charTable[l.TypeIndex];
			ct.m_lastLineSpoken = index;
			ct.m_lastTimeSpoken = time;
			ct.m_lastTimeAttempted = time;
		}
	}
}

bool TDialogueEngine::WillPlayingLineBlock(const IObject* pObject, const TDialogueType& t) // FUNCTION: SHH 0x1012b500
{
	unsigned int queuedCount = Queued.Length();
	for (int i = 0, numPlaying = Playing.Length(); i < numPlaying; i++)
	{
		TDialogueType& curType = Types[Lines[Playing[i].Index].TypeIndex];
		int priorityDiff = Lines[Playing[i].Index].Priority - t.m_priority;
		if (priorityDiff <= 0)
		{
			if (Playing[i].Actor == pObject)
			{
				if (priorityDiff < 0 || (!t.m_bCanOverride && !t.m_bCanQueue) || (!t.m_bCanOverride && queuedCount > 2))
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Already playing line '%s' blocked this line from playing", *Lines[Playing[i].Index].Name));
					return true;
				}
			}
			else
			{
				if ((priorityDiff < 0 && !curType.m_bMultipleSpeak) || (!curType.m_bMultipleSpeak && !t.m_bMultipleSpeak))
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Already playing line '%s' blocked this line from playing", *Lines[Playing[i].Index].Name));
					return true;
				}
			}
		}
	}
	return false;
}






int TDialogueEngine::GetTypeIndex(const TString& type, int lineNumber) // FUNCTION: SHH 0x1012b810
{

	for (int i = 0; i < Types.Length(); ++i)
	{
		if (Types[i].m_name == type)
			return i;
	}

	return -1;
}







bool TDialogueEngine::CanCharacterPlayType(ICharacter* pCharacter, const TString& type) // FUNCTION: SHH 0x1012b8b0
{
	if (pCharacter->m_health.isDead && type != "DIE")
		return false;

	if (VerifyCharacterTypeTableExists(pCharacter))
	{
		int index = GetTypeIndex(type, -1);
		if (index >= 0)
			return CanCharacterPlayTypeIndex(pCharacter, index, true);
	}
	return false;
}




bool TDialogueEngine::VerifyCharacterTypeTableExists(ICharacter* pCharacter) // FUNCTION: SHH 0x1012b930
{

	if (!pCharacter->DLG.m_charTable && Types.Length() > 0)
	{
		pCharacter->DLG.m_charTable = new TDialogueCharTable[Types.Length()];

		TDialogueCharTable* pCT = pCharacter->DLG.m_charTable;
		TDialogueType* pT = &Types[0];
		for (int i = 0; i < Types.Length(); ++i, ++pCT, ++pT)
		{
			if (!pT->m_bPlayerSays)
				pCT->m_lastTimeAttempted = TGO::Rand(0.5f) * pT->m_minTimeChar;
		}
	}
	return pCharacter->DLG.m_charTable != 0;
}


bool TDialogueEngine::CanCharacterPlayTypeIndex(ICharacter* pCharacter, int index, bool bReportErrors) // FUNCTION: SHH 0x1012bab0
{
	if (index >= 0)
	{
		TDialogueCharTable* pCT = pCharacter->DLG.m_charTable;
		if (pCT)
		{
			TDialogueCharTable& ct = pCT[index];
			if (!ct.m_bBlocked)
			{
				float time = GetDialogueTime(false);
				TDialogueType& t = Types[index];
				if (t.m_minTimeChar == 0.0 || ((ct.m_lastTimeAttempted == 0.0 || time - ct.m_lastTimeAttempted > t.m_minTimeChar) && (ct.m_lastTimeSpoken == 0.0 || time - ct.m_lastTimeSpoken > t.m_minTimeChar)))
				{
					if (t.m_lastSpokenTime == 0.0 || t.m_minTimeAny == 0.0 || time - t.m_lastSpokenTime > t.m_minTimeAny)
					{
						if (!WillPlayingLineBlock(pCharacter, t))
							return true;
						ct.m_lastTimeAttempted = MathMax(0.0f, time - t.m_minTimeChar * TGO::Rand(0.5f));
					}
					else
					{
						if (bReportErrors)
							g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Timer blocked *any* character from playing this Type"));
					}
				}
				else
				{
					if (bReportErrors)
						g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Timer blocked *this* character from playing this Type"));
				}
			}
			else
			{
				if (bReportErrors)
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString("Type is permanently blocked from playing on this character"));
			}
		}
	}
	return false;
}







void TDialogueEngine::ClearTypeTimer(ICharacter* pCharacter, const TString& type) // FUNCTION: SHH 0x1012bd70
{
	int index = GetTypeIndex(type, -1);
	if (index >= 0)
	{
		TDialogueType& t = Types[index];
		t.m_lastSpokenTime = 0.0f;
		TDialogueCharTable* pCT = pCharacter->DLG.m_charTable;
		if (pCT)
		{
			TDialogueCharTable& ct = pCT[index];
			ct.m_lastLineSpoken = -1;
			ct.m_lastTimeSpoken = 0.0f;
			ct.m_lastTimeAttempted = 0.0f;
		}
	}
}


bool TDialogueEngine::InitializeSpeakerTag(ICharacter* pCharacter) // FUNCTION: SHH 0x1012be10
{
	for (int i = 0; i < Speakers.Length(); ++i)
	{
		if (pCharacter->m_SpeakerTag == Speakers[i].Tag)
			return true;
	}
	pCharacter->m_SpeakerTag = pCharacter->pBaseInformation->Get_DialogueTag(pCharacter->m_MeshIdentifier);
	for (int i = 0; i < Speakers.Length(); ++i)
	{
		if (pCharacter->m_SpeakerTag == Speakers[i].Tag)
			return true;
	}
	if (pCharacter->m_SpeakerTag != "NPC")
		Warning(WARNING_Design, TString("Speaker tag '%s' unrecognized on character '%s'", pCharacter->m_SpeakerTag.GetBufPtr(), pCharacter->m_instanceName.ToString().GetBufPtr()));
	return false;
}




void TDialogueEngine::GetDialogueName(const TString& mapName, TString& DialogueName) // FUNCTION: SHH 0x1012c0d0
{
	if (!ILevelProperties::GetGlobalInstance()->dialogueFile.IsEmpty())
	{
		TString testName = ILevelProperties::GetGlobalInstance()->dialogueFile;
		TString fileName("%s\\%s", "Dialogue", *testName);
		if (IEngine()->Res()->QueryResourceExists(fileName, RESOURCETYPE_DIALOGUE))
			DialogueName = testName;
	}
	if (DialogueName.IsEmpty())
	{
		if (IsDigit((*mapName)[1]) && IsDigit((*mapName)[2]))
		{
			TString testName;
			if (IsDigit((*mapName)[3]))
				testName = mapName.Left(4) + "_Dialogue";
			else
				testName = mapName.Left(3) + "_Dialogue";
			TString fileName("%s\\%s", "Dialogue", *testName);
			if (IEngine()->Res()->QueryResourceExists(fileName, RESOURCETYPE_DIALOGUE))
				DialogueName = testName;
		}
	}
}


void TDialogueEngine::PreCache(const TString& mapName) // FUNCTION: SHH 0x1012c4d0
{
	m_bEnabled = IEngine()->pStaticParams->dialogueEnabled;
	if (!m_bEnabled)
		return;
	IEngine()->Res()->RegisterAssetType(RESOURCETYPE_DIALOGUE, true, SerializeBinary, 0, 0, 0, 0, 0);
	bool bGenericOnly = false;
	TString ddbName;
	GetDialogueName(mapName, ddbName);
	if (ddbName.IsEmpty())
	{
		ddbName = "Gen_Dialogue";
		bGenericOnly = true;
	}
	if (!m_bDialogTablesLoaded)
	{
		IStandard->base.pIF->pStringTable->LoadLanguageTable("Gen_Dialogue", 3);
		if (!bGenericOnly)
			IStandard->base.pIF->pStringTable->LoadLanguageTable(*ddbName, 3);
		m_bDialogTablesLoaded = true;
	}
	bool bEnglish = true;
	TString phpName("Gen_Dialogue");
	if (!IEngine()->Res()->QueryResourceExists(phpName, RESOURCETYPE_PHONEME_PACKFILE) && !bEnglish)
	{
		Warning(WARNING_Programming, TString("ERROR: Failed to precache foreign PHP file '%s'. Using English...", *phpName));
		phpName.Set("Gen_Dialogue");
	}
	IEngine()->Res()->PreCache(m_genericPhonemeData, phpName, RESOURCETYPE_PHONEME_PACKFILE, 0);



	if (!bGenericOnly)
	{
		phpName = ddbName;
		if (!IEngine()->Res()->QueryResourceExists(phpName, RESOURCETYPE_PHONEME_PACKFILE) && !bEnglish)
		{
			Warning(WARNING_Programming, TString("ERROR: Failed to precache foreign PHP file '%s'. Trying English...", *phpName));
			phpName = ddbName;
		}
		IEngine()->Res()->PreCache(m_specificPhonemeData, phpName, RESOURCETYPE_PHONEME_PACKFILE, 0);



	}
	IEngine()->Res()->PreCache(m_dialogueData, ddbName, RESOURCETYPE_DIALOGUE, 0);



}


























void TDialogueEngine::LoadDialogueDatabase(const TString& mapName) // FUNCTION: SHH 0x1012cb40
{

	unsigned __int64 startClocks = TTimerManager::GetClocks();



	m_bEnabled = IEngine()->pStaticParams->dialogueEnabled;
	if (!m_bEnabled)
		return;


	if (!m_bIsPrecached)
		IEngine()->Res()->RegisterAssetType(RESOURCETYPE_DIALOGUE, true, SerializeBinary, 0, 0, 0, 0, 0);



	bool bGenericOnly = false;

	TString ddbName;


	GetDialogueName(mapName, ddbName);


	if (ddbName.IsEmpty())
	{
		ddbName = "Gen_Dialogue";
		bGenericOnly = true;
	}

	if (!m_bDialogTablesLoaded)
	{
		IStandard->base.pIF->pStringTable->LoadLanguageTable("Gen_Dialogue", 3);
		if (!bGenericOnly)
			IStandard->base.pIF->pStringTable->LoadLanguageTable(*ddbName, 3);
		m_bDialogTablesLoaded = true;
	}



	TString phpName("Gen_Dialogue");
	IEngine()->Res()->GetResource(m_genericPhonemeData, phpName, RESOURCETYPE_PHONEME_PACKFILE);
	IEngine()->Res()->Lock(m_genericPhonemeData.m_pResBase, 0);
	if (!bGenericOnly)
	{




		phpName = ddbName;
		IEngine()->Res()->GetResource(m_specificPhonemeData, phpName, RESOURCETYPE_PHONEME_PACKFILE);
		IEngine()->Res()->Lock(m_specificPhonemeData.m_pResBase, 0);
	}





	IEngine()->Res()->GetResource(m_dialogueData, ddbName, RESOURCETYPE_DIALOGUE);
	IEngine()->Res()->Lock(m_dialogueData.m_pResBase, 0);








	InitDialog();

	FixUpTypeJumpTable();
	if (m_dialogueData != 0)
	{
		float elapsedMs = TTimerManager::GetClocksDeltaAndConvertMs(startClocks);
		Log(TString("*** DIALOG ENGINE - Initialized '%s' (%.2f secs)", m_dialogueData.m_pResBase->m_filename.ToCharPtr(), elapsedMs * 0.001f));
	}
	else
	{
		Log(TString("*** DIALOG ENGINE - Failed to initialize for map \"%s\"", *mapName));
	}



}





TPhonemeData* TDialogueEngine::GetPhonemeData(const char* name) // FUNCTION: SHH 0x1012d150
{

	TPhonemeData* pData = 0; // Local name reconstructed from its use.
	if (name)
	{


		if (m_genericPhonemeData.IsPtrValid())
			pData = static_cast<TPhonemeData*>(m_genericPhonemeData->GetData(name));

		if (!pData && m_specificPhonemeData.IsPtrValid())
			pData = static_cast<TPhonemeData*>(m_specificPhonemeData->GetData(name));
	}

	return pData;
}
TPhonemeData* TDialogueEngine::PlayPhonemeData(IObject* talker, const char* name, GSound* pSound) // FUNCTION: SHH 0x1012d220
{


	TPhonemeData* pData = 0;
	if (talker && name)
	{

		// A character plays the phonemes on its mesh's facial animation.
		ICharacter* pCharacter = rtti_cast<ICharacter>(talker);
		if (pCharacter && pCharacter->m_pMesh)
		{
			pData = GetPhonemeData(name);
			if (pData)
				pCharacter->GetFA().PlayPhonemeData(pData, pSound);
		}















		else
		{

			// Any other animated mesh plays them directly.

			IAnimatedMesh* pMesh = rtti_cast<IAnimatedMesh>(talker);
			if (pMesh)
			{
				pData = GetPhonemeData(name);
				if (pData)
					pMesh->GetFA()->PlayPhonemeData(pData, pSound);
			}
		}
	}



	return pData;
}



void TDialogueEngine::GetExpressionList(TArray<const char*>& names) // FUNCTION: SHH 0x1012d2e0
{
	names.Clear();
	unsigned int i = 0;
	for (unsigned int length = Expressions.Length(); i < length; ++i)
	{
		const char* name = Expressions[i].Name.GetBufPtr();
		names.Add(name);
	}
}
const char* TDialogueEngine::GetExpressionName(unsigned int index) // FUNCTION: SHH 0x1012d360 // The emitted instructions still differ from retail.
{
	unsigned int count = ExpressionData.Length();
	return count > 0 ? *Expressions[index % count].Name : "<Empty>";
}



int TDialogueEngine::GetExpressionIndex(const char* name) // FUNCTION: SHH 0x1012d3c0
{

	for (unsigned int i = 0, numExpressions = Expressions.Length(); i < numExpressions; ++i)
		if (StrIStr(Expressions[i].Name.GetBufPtr(), name))
			return i;
	return -1;
}



void TDialogueEngine::GetExpressionData(unsigned int index, unsigned char& eyebrows, unsigned char& eyeballs, unsigned char& eyelids, unsigned char& mouth) // FUNCTION: SHH 0x1012d440
{
	eyebrows = eyeballs = eyelids = mouth = 0;
	unsigned int count = ExpressionData.Length();
	if (count > 0)
	{

		index %= count;
		const TDialogueExpression& expression = ExpressionData.At(index);
		eyebrows = expression.m_eyebrowsFrame;
		eyeballs = expression.m_eyeballsFrame;
		eyelids = expression.m_eyesFrame;
		mouth = expression.m_mouthFrame;
	}
}


void TDialogueEngine::GetExpressionData(const char* name, unsigned char& eyebrows, unsigned char& eyeballs, unsigned char& eyelids, unsigned char& mouth) // FUNCTION: SHH 0x1012d4d0
{
	eyebrows = eyeballs = eyelids = mouth = 0;
	int index = GetExpressionIndex(name);
	if (index > -1)
		GetExpressionData(index, eyebrows, eyeballs, eyelids, mouth);
}





const char* L_FindPhonemeMatch(TResource<TPackFile>& pPackFile, const char* pSpeakerName, int& index) // FUNCTION: SHH 0x1012d530
{
	if (pPackFile.IsPtrValid())
	{
		unsigned int numFiles = pPackFile->GetHeader()->m_count;
		for (;;)
		{
			index++;
			if (index >= numFiles)
			{
				index = -1;
				break;
			}
			const char* pName = pPackFile->GetName(index);
			if (StrNICmp(pSpeakerName, pName, 3) == 0)
				return pName;
		}
	}
	return 0;
}





void TDialogueEngine::DebugPlayPhonemeLine(ICharacter* pCharacter) // FUNCTION: SHH 0x1012d5f0
{
	// Alternate between the generic and the speaker's own phoneme packs, one line per call.
	static bool bSearchingGen = true;
	static int index1 = -1;
	static int index2 = -1;
	const char* pSpeakerName = *pCharacter->m_SpeakerTag;
	if (pSpeakerName)
	{
		const char* pLine = 0;
		for (unsigned int i = 0; i < 2; i++)
		{
			if (bSearchingGen)
			{
				pLine = L_FindPhonemeMatch(m_genericPhonemeData, pSpeakerName, index1);
				if (index1 == -1)
					bSearchingGen = false;
			}
			if (!bSearchingGen)
			{
				pLine = L_FindPhonemeMatch(m_specificPhonemeData, pSpeakerName, index2);
				if (index2 == -1)
					bSearchingGen = true;
			}
			if (pLine)
			{
				StartExplicitLine(pCharacter, TString(pLine));
				break;
			}
		}
	}

}




bool TDialogueEngine::SetConditionValue(const char* condition, bool value) // FUNCTION: SHH 0x1012d6e0
{
	for (int i = 0; i < Conditions.Length(); ++i)
		if (StrICmp(condition, *Conditions[i].m_name) == 0)
		{
			Conditions[i].m_value = value;
			return true;
		}
	g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Could not set condition '%s' as it was unrecognized", condition));
	return false;
}






int TDialogueEngine::GetConditionValue(const char* condition, bool bReportError) // FUNCTION: SHH 0x1012d7d0
{
	for (int i = 0; i < Conditions.Length(); ++i)
		if (StrICmp(condition, *Conditions[i].m_name) == 0)
			return Conditions[i].m_value;

	if (bReportError)
		g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString("Unrecognized condition '%s'", condition));
	return -1;
}





void TDialogueEngine::ProcessEvent(const char* pEvent) // FUNCTION: SHH 0x1012d8d0
{
	if (m_bSkipping && !m_bTriggerSkipEvents)
		return;
	IObject* pPlayer = TGO::GetPlayer();
	bool bFound = false;
	if (false)
		bFound = true;
	TArray<IObject*> dList;
	TGO::List_GetNearObject(dList, TProximity(), IObject::GetClassScriptDef(), true, -1, false);
	bool bEnable = (*pEvent != '~');
	TIDString instanceName;
	if (bEnable)
		instanceName = TIDString(pEvent);
	else
		instanceName = TIDString(pEvent + 1);
	for (int i = 0; i < dList.Length(); ++i)
	{
		if (dList[i]->m_instanceName == instanceName)
		{
			IObject::GlobalSendTrigger(dList[i], !bEnable, 0, false, 0, false);
			bFound = true;
		}
	}
	if (!bFound)
		Warning(WARNING_Design, TString("Couldn't match dialog event %s to an object or special event.", pEvent));
}
























int TDialogueEngine::Conditional(IObject* pObject, const char* pCondition, TDialogueType* pType) // FUNCTION: SHH 0x1012dc50
{
	if (StrCmp(pCondition, "false") == 0)
		return 0;
	TString str(pCondition);
	TArray<TString> dList;
	str.GetMultiDelimited(dList, 4, " (),", false);
	bool bResult = false;
	bool bInvert = false;
	for (int i = 0; i < dList.Length(); ++i)
	{
		if (StrICmp(*dList[i], "and") == 0)
		{
			if (!bResult)
				return 0;
		}
		else if (StrICmp(*dList[i], "or") == 0)
		{
			if (bResult)
				return 1;
		}
		else if (StrICmp(*dList[i], "!") == 0)
		{
			bInvert = true;
		}
		else
		{
			TArray<const char*> dCondition;
			int cur = i;
			while (cur < dList.Length())
			{
				if (StrICmp(*dList[cur], "and") != 0 && StrICmp(*dList[cur], "or") != 0)
				{
					dCondition.Add(*dList[cur]);
					++cur;
				}
				else
				{
					break;
				}
			}
			if (dCondition.Length())
				i = cur - 1;
			int result = EventConditional(pObject, dCondition, bInvert, pType);
			switch (result)
			{
			case -1:
				return -1;
				break;
			case 0:
				bResult = false;
				break;
			case 1:
				bResult = true;
				break;
			}
			bInvert = false;
		}
	}
	return bResult;
}
















int TDialogueEngine::EventConditional(IObject* pObject, TArray<char const*>& dCondition, bool bInvert, TDialogueType* pType) // FUNCTION: SHH 0x1012e010
{
	if (!dCondition.Length())
		return -1;

	if (dCondition[0][0] == '!')
	{
		bInvert = true;
		++dCondition[0];
	}

	int result = TestCondition(pObject, dCondition, pType);
	if (bInvert)
	{
		if (result == 1)
			result = 0;
		else if (result == 0)
			result = 1;
	}

	return result;
}







int TDialogueEngine::IsObjectTypeOf(IObject* pObject, char* pName) // FUNCTION: SHH 0x1012e0b0
{
	if (!pObject)
		return 0;

	TString name("I%s", pName);
	TScriptDef* pDef = TInstanceManager::FindScriptDef(*name);

	if (!pDef)
		return 0;

	TTypeInfoPrim runTimeID = pDef->GetTypeInfo();

	if (pObject->IsTypeOf(runTimeID))
		return 1;
	else
		return 0;
}






int TDialogueEngine::IsObjectTypeOf(unsigned int id, char* pName) // FUNCTION: SHH 0x1012e1c0
{
	return IsObjectTypeOf(TGO::GetObject(id, false), pName);
}






int TDialogueEngine::TestCondition(IObject* pObject, TArray<const char*>& dCondition, TDialogueType* pType) // FUNCTION: SHH 0x1012e1f0
{















	if (!StrICmp(dCondition[0], "ENEMYISA"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;
		char* pName = const_cast<char*>(dCondition[1]);


		if (pType && !StrICmp(*pType->m_name, "KIL"))
		{
			ICharacter* pEnemy = static_cast<ICharacter*>(TGO::GetObject(pCharacter->DLG.m_lastHitTarget, false));
			if (pEnemy)
			{
				if (IsObjectTypeOf(pEnemy, pName))
					return 1;

				if (pEnemy->IsMatchForDialogName(pName))
					return 1;
			}
		}
		else
		{
			const TArray<unsigned int>& dEnemies = pCharacter->GetAI()->GetWorkingMemory()->GetCachedEnemies(pCharacter->GetAI());

			for (int n = 0; n < dEnemies.Length(); n++)
			{
				ICharacter* pEnemy = static_cast<ICharacter*>(TGO::GetObject(dEnemies[n], false));
				if (pEnemy)
				{
					if (IsObjectTypeOf(pEnemy, pName))
						return 1;

					if (pEnemy->IsMatchForDialogName(pName))
						return 1;
				}
			}
		}

		return 0;
	}

	if (!StrICmp(dCondition[0], "NEWESTENEMYISA"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;

		ICharacter* pEnemy = static_cast<ICharacter*>(TGO::GetObject(pCharacter->DLG.acquiredNewEnemy, false));
		if (pEnemy)
		{
			char* pName = const_cast<char*>(dCondition[1]);

			if (IsObjectTypeOf(pEnemy, pName))
				return 1;

			if (pEnemy->IsMatchForDialogName(pName))
				return 1;
		}

		return 0;
	}



	if (!StrICmp(dCondition[0], "SPECIALCONDITION"))
	{
		if (dCondition.Length() != 2) return -1;

		for (int n = 0; n < m_dDialogCondition.Length(); n++)
		{
			if (m_dDialogCondition[n]->Description())
			{
				if (!StrICmp(m_dDialogCondition[n]->Description(), dCondition[1]))
				{
					if (m_dDialogCondition[n]->State())
						return 1;
					else
						return 0;
				}
			}
		}


		return 0;
	}


	if (!StrICmp(dCondition[0], "PICKEDUP"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;


		if (m_pConditionOverride && !StrICmp(m_pConditionOverride, dCondition[1]))
			return 1;

		if (!pCharacter->DLG.m_lastPickup)
			return 0;

		IPickup* pPickup = static_cast<IPickup*>(TGO::GetObject(pCharacter->DLG.m_lastPickup, false));

		if (pPickup && pPickup->MatchDialogCondition(dCondition[1]))
			return 1;

		return 0;
	}


	if (!StrICmp(dCondition[0], "HITWITH"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;


		if (m_pConditionOverride && !StrICmp(m_pConditionOverride, dCondition[1]))
			return 1;

		if (!pCharacter->DLG.m_lastAttackItemHit)
			return 0;

		return IsObjectTypeOf(pCharacter->DLG.m_lastAttackItemHit, const_cast<char*>(dCondition[1]));
	}


	if (!StrICmp(dCondition[0], "FACEENEMY"))
	{
		if (dCondition.Length() != 1) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;

		if (pCharacter->GetAI()->GetWorkingMemory()->FindFactCharacterEnemy(pCharacter->GetAI()))
			return 1;

		return 0;
	}



	if (!StrICmp(dCondition[0], "FACEFRIEND"))
	{
		if (dCondition.Length() != 1) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;


		TAIWMFact* pFactNearest = pCharacter->GetAI()->GetWorkingMemory()->FindFactCharacterNearest(pCharacter->GetAI(), pCharacter->Mtx_GetPosition(), false, false);
		if (pFactNearest && pFactNearest->GetTargetObject())
		{
			if (!TAITools::ShouldAttack(pCharacter->GetAI(), pFactNearest->GetTargetObject(), true))
			{
				return 1;
			}
		}

		return 0;
	}



	if (!StrICmp(dCondition[0], "FACETHREATENEDFRIEND"))
	{
		if (dCondition.Length() != 1) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;

		const TArray<unsigned int>& dFriends = pCharacter->GetAI()->GetWorkingMemory()->GetCachedFriendlies(pCharacter->GetAI());
		const TArray<unsigned int>& dEnemies = pCharacter->GetAI()->GetWorkingMemory()->GetCachedEnemies(pCharacter->GetAI());

		for (int f = 0; f < dFriends.Length(); f++)
		{
			ICharacter* pFriend = static_cast<ICharacter*>(TGO::GetObject(dFriends[f], false));
			if (!pFriend)
				continue;

			for (int n = 0; n < dEnemies.Length(); n++)
			{
				ICharacter* pEnemy = static_cast<ICharacter*>(TGO::GetObject(dEnemies[n], false));
				if (!pEnemy)
					continue;

				if ((pEnemy->Mtx_GetPosition() - pFriend->Mtx_GetPosition()).LengthSquared() < 640000.0)
					return 1;
			}
		}
		return 0;
	}


	if (!StrICmp(dCondition[0], "FACEOBLIVIOUSFRIEND"))
	{
		if (dCondition.Length() != 1) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;

		const TArray<unsigned int>& dFriends = pCharacter->GetAI()->GetWorkingMemory()->GetCachedFriendlies(pCharacter->GetAI());
		const TArray<unsigned int>& dEnemies = pCharacter->GetAI()->GetWorkingMemory()->GetCachedEnemies(pCharacter->GetAI());

		for (int f = 0; f < dFriends.Length(); f++)
		{
			ICharacter* pFriend = static_cast<ICharacter*>(TGO::GetObject(dFriends[f], false));
			if (!pFriend)
				continue;

			for (int n = 0; n < dEnemies.Length(); n++)
			{
				ICharacter* pEnemy = static_cast<ICharacter*>(TGO::GetObject(dEnemies[n], false));
				if (!pEnemy)
					continue;


				TVector delta = pFriend->Mtx_GetPosition() - pEnemy->Mtx_GetPosition();

				if ((delta ^ pFriend->Mtx_GetWorld().rz) > 0.0f &&
					(pEnemy->Mtx_GetPosition() - pFriend->Mtx_GetPosition()).LengthSquared() < 640000.0)
					return 1;
			}
		}

		return 0;
	}








	if (!StrICmp(dCondition[0], "CONDITION"))
	{
		if (dCondition.Length() != 2) return -1;
		return GetConditionValue(dCondition[1], false);
	}

	else if (!StrICmp(dCondition[0], "PLAYERHITWITH"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());

		if (!pPlayer->DLG.m_lastAttackItemHit)
			return 0;

		return IsObjectTypeOf(pPlayer->DLG.m_lastAttackItemHit, const_cast<char*>(dCondition[1]));
	}

	else if (!StrICmp(dCondition[0], "HASITEM"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());

		const TArray<IPickup*>& dItems = pPlayer->Inventory()->Items();

		for (int n = 0; n < dItems.Length(); n++)
		{
			if (IsObjectTypeOf(dItems[n], const_cast<char*>(dCondition[1])) == 1)
				return 1;
		}

		return 0;
	}

	else if (!StrICmp(dCondition[0], "GAVE"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;

		if (!pCharacter->DLG.m_lastGiveItem)
			return 0;

		return IsObjectTypeOf(pCharacter->DLG.m_lastGiveItem, const_cast<char*>(dCondition[1]));
	}

	else if (!StrICmp(dCondition[0], "ENEMYISINTELLIGENT"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;
		IObject* pEnemy = 0; if (pCharacter->IsAIControlled()) pEnemy = pCharacter->GetAI()->Enemy();
		else { int targetID = pCharacter->pScriptData->m_pTargetFinder->GetTarget(); pEnemy = TGO::GetObject(targetID, false); }
		if (!pEnemy) return 0;
		if (pEnemy == TGO::GetPlayer())
			return 1;

		return 0;
	}

	else if (!StrICmp(dCondition[0], "IDLING"))
	{
		if (dCondition.Length() != 1) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;

		if (pCharacter->pState->IsCurCategory(_sqcat_idle))
			return 1;

		return 0;
	}

	else if (!StrICmp(dCondition[0], "SAFE"))
	{
		if (dCondition.Length() != 1) return -1;
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject); if (!pCharacter) return 0;

		if (!pCharacter->GetAI()->GetWorkingMemory()->FindFactCharacterEnemy(pCharacter->GetAI()))
		{
			return 1;
		}

		return 0;
	}

	else if (!StrICmp(dCondition[0], "PLAYERIS"))
	{
		if (dCondition.Length() != 2) return -1;
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
		char* pName = const_cast<char*>(dCondition[1]);
		if (pPlayer)
		{
			if (IsObjectTypeOf(pPlayer, pName))
				return 1;
		}
		if (pPlayer->IsMatchForDialogName(pName))
			return 1;

		return 0;
	}
	return 0;
}




void TDialogueEngine::OverideHudType(const bool& bEnable) // FUNCTION: SHH 0x1012f6a0
{
	m_bOverideHudType = bEnable;
}



bool TDialogueEngine::IsHudType(int thread) // FUNCTION: SHH 0x1012f6c0
{
	return (thread & 0x08000000) != 0;
}



void* TDialogueEngine::SerializeBinary(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x1012f6e0
{
	unsigned int ver = DIALOGUE_DATABASE_FILEVERSION;
	aArchive << ver;
	if (aArchive.IsReading())
	{










		ASSERTMSG(ver == DIALOGUE_DATABASE_FILEVERSION || ver == DIALOGUE_DATABASE_FILEVERSION_1, TErrorString("DDB version out of date!  Rebuild DDB files (dialogue database)"));
	}
	TDialogueEngine* engine = TGO::Interface_DialogueEngine();
	aArchive << engine->DialogueDirections;
	aArchive << engine->DefaultCameraDirectionIndex;
	aArchive << engine->DefaultSoundDirectionIndex;
	aArchive << engine->Shortcuts;
	aArchive << engine->Expressions;
	if (ver == DIALOGUE_DATABASE_FILEVERSION_1)
		aArchive << engine->ExpressionData;
	aArchive << engine->Actions;
	aArchive << engine->Conditions;
	aArchive << engine->Types;
	aArchive << engine->Lines;
	aArchive << engine->Speakers;
	aArchive << engine->Missions;
	aArchive << ver;
	if (aArchive.IsReading())
	{


		ASSERTMSG(ver == DIALOGUE_DATABASE_FILEVERSION || ver == DIALOGUE_DATABASE_FILEVERSION_1, TErrorString("DDB version out of date!  Rebuild DDB files (dialogue database)"));
	}
	return 0;
}



























































































































// FUNCTION: SHH 0x10133830 ??C?$TResource@UTPackFile@@@@QAEPAUTPackFile@@XZ
template TPackFile* TResource<TPackFile>::operator->();
// FUNCTION: SHH 0x10133990 ??0?$TArray@PAUIObject@@@@QAE@XZ
// FUNCTION: SHH 0x10133a10 ??1?$TArray@PAUIObject@@@@UAE@XZ
// FUNCTION: SHH 0x10133b00 ?Reset@?$TArray@PAUIObject@@@@QAEXXZ
// FUNCTION: SHH 0x10133bb0 ?OnHeapSwitch@?$TArray@PAUIObject@@@@UAEXXZ
// FUNCTION: SHH 0x10133bf0 ?OnHeapReset@?$TArray@PAUIObject@@@@UAEXXZ
// FUNCTION: SHH 0x10138170 ??1?$TArray@PAUIDialogCondition@@@@UAE@XZ
// FUNCTION: SHH 0x10138260 ?Clear@?$TArray@PAUIDialogCondition@@@@QAEXXZ
// FUNCTION: SHH 0x101382e0 ?OnHeapSwitch@?$TArray@PAUIDialogCondition@@@@UAEXXZ
// FUNCTION: SHH 0x10138320 ?OnHeapReset@?$TArray@PAUIDialogCondition@@@@UAEXXZ
// FUNCTION: SHH 0x101383e0 ?Remove@?$TArray@PAUIDialogCondition@@@@QAE_NH@Z
// FUNCTION: SHH 0x10138610 ?Clear@?$TArray@PBD@@QAEXXZ
// FUNCTION: SHH 0x10138690 ??0?$TArray@PAUICharacter@@@@QAE@XZ
// FUNCTION: SHH 0x10138710 ??1?$TArray@PAUICharacter@@@@UAE@XZ
// FUNCTION: SHH 0x10138800 ?OnHeapSwitch@?$TArray@PAUICharacter@@@@UAEXXZ
// FUNCTION: SHH 0x10138840 ?OnHeapReset@?$TArray@PAUICharacter@@@@UAEXXZ
// FUNCTION: SHH 0x10138900 ?Add@?$TArray@PAUICharacter@@@@QAEHABQAUICharacter@@@Z
// FUNCTION: SHH 0x10138e70 ??1?$TArray@PAUTDialogueLine@@@@UAE@XZ
// FUNCTION: SHH 0x10138f60 ?OnHeapSwitch@?$TArray@PAUTDialogueLine@@@@UAEXXZ
// FUNCTION: SHH 0x10138fa0 ?OnHeapReset@?$TArray@PAUTDialogueLine@@@@UAEXXZ
// FUNCTION: SHH 0x10139060 ?Add@?$TArray@PAUTDialogueLine@@@@QAEHABQAUTDialogueLine@@@Z
// FUNCTION: SHH 0x101391c0 ??$rtti_cast@UIAnimatedMesh@@@@YAPAUIAnimatedMesh@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1013a5e0 ??_G?$TArray@PAUIObject@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013aaa0 ??_E?$TArray@PAUIDialogCondition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013ab50 ??_E?$TArray@PAUICharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013abd0 ??_E?$TArray@PAUTDialogueLine@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013ae20 ?At@?$TArray@I@@QBEABIH@Z
// FUNCTION: SHH 0x1013af10 ??$Add@PBQAUIObject@@@?$TArray@PAUIObject@@@@QAEXPBQAUIObject@@0@Z
// FUNCTION: SHH 0x1013db20 ?At@?$TArray@PAUIDialogCondition@@@@QAEAAPAUIDialogCondition@@H@Z
// FUNCTION: SHH 0x1013dc10 ?Erase@?$TArray@PAUIDialogCondition@@@@QAEXPAPAUIDialogCondition@@0@Z
// FUNCTION: SHH 0x1013de10 ?At@?$TArray@PAUIPickup@@@@QBEABQAUIPickup@@H@Z
// FUNCTION: SHH 0x1013df00 ??0?$TArray@PAUICharacter@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1013dfd0 ?At@?$TArray@PAUICharacter@@@@QAEAAPAUICharacter@@H@Z
// FUNCTION: SHH 0x1013e0c0 ?Expand@?$TArray@PAUICharacter@@@@AAEXH@Z
// FUNCTION: SHH 0x1013e160 ?MoveToNewBuffer@?$TArray@PAUICharacter@@@@AAEXXZ
// FUNCTION: SHH 0x1013e490 ?At@?$TArray@PAUTDialogueLine@@@@QAEAAPAUTDialogueLine@@H@Z
// FUNCTION: SHH 0x1013e580 ?Expand@?$TArray@PAUTDialogueLine@@@@AAEXH@Z
// FUNCTION: SHH 0x1013e620 ?MoveToNewBuffer@?$TArray@PAUTDialogueLine@@@@AAEXXZ
// FUNCTION: SHH 0x10141550 ?SetAllocLength@?$TArray@PAUICharacter@@@@QAEXH@Z
// FUNCTION: SHH 0x10141700 ?Allocate@?$TArray@PAUICharacter@@@@CAPAPAUICharacter@@H@Z
// FUNCTION: SHH 0x101419f0 ?SetAllocLength@?$TArray@PAUTDialogueLine@@@@QAEXH@Z
// FUNCTION: SHH 0x10141ba0 ?Allocate@?$TArray@PAUTDialogueLine@@@@CAPAPAUTDialogueLine@@H@Z
// FUNCTION: SHH 0x10143310 ?Erase@?$TArray@PAUICharacter@@@@QAEXPAPAUICharacter@@0@Z
// FUNCTION: SHH 0x101433f0 ??$Add@PBQAUICharacter@@@?$TArray@PAUICharacter@@@@QAEXPBQAUICharacter@@0@Z
// FUNCTION: SHH 0x10143530 ?Erase@?$TArray@PAUTDialogueLine@@@@QAEXPAPAUTDialogueLine@@0@Z
// FUNCTION: SHH 0x10144eb0 ?Reset@?$TArray@PAUICharacter@@@@QAEXXZ

template TArray<IObject*>::TArray();
template TArray<IObject*>::~TArray();
template void TArray<IObject*>::Reset();
template void TArray<IObject*>::OnHeapSwitch();
template void TArray<IObject*>::OnHeapReset();
template TArray<IDialogCondition*>::~TArray();
template void TArray<IDialogCondition*>::Clear();
template void TArray<IDialogCondition*>::OnHeapSwitch();
template void TArray<IDialogCondition*>::OnHeapReset();
template bool TArray<IDialogCondition*>::Remove(int);
template void TArray<char const*>::Clear();
template TArray<ICharacter*>::TArray();
template TArray<ICharacter*>::~TArray();
template void TArray<ICharacter*>::OnHeapSwitch();
template void TArray<ICharacter*>::OnHeapReset();
template int TArray<ICharacter*>::Add(ICharacter* const&);
template TArray<TDialogueLine*>::~TArray();
template void TArray<TDialogueLine*>::OnHeapSwitch();
template void TArray<TDialogueLine*>::OnHeapReset();
template int TArray<TDialogueLine*>::Add(TDialogueLine* const&);
template IAnimatedMesh* rtti_cast<IAnimatedMesh>(TRTTI*);
template unsigned int const& TArray<unsigned int>::At(int)const ;
template void TArray<IObject*>::Add<IObject* const*>(IObject* const*, IObject* const*);
template IDialogCondition*& TArray<IDialogCondition*>::At(int);
template void TArray<IDialogCondition*>::Erase(IDialogCondition**, IDialogCondition**);
template IPickup* const& TArray<IPickup*>::At(int)const ;
template TArray<ICharacter*>::TArray(TArray<ICharacter*> const&);
template ICharacter*& TArray<ICharacter*>::At(int);
template void TArray<ICharacter*>::Expand(int);
template void TArray<ICharacter*>::MoveToNewBuffer();
template TDialogueLine*& TArray<TDialogueLine*>::At(int);
template void TArray<TDialogueLine*>::Expand(int);
template void TArray<TDialogueLine*>::MoveToNewBuffer();
template void TArray<ICharacter*>::SetAllocLength(int);
template ICharacter** TArray<ICharacter*>::Allocate(int);
template void TArray<TDialogueLine*>::SetAllocLength(int);
template TDialogueLine** TArray<TDialogueLine*>::Allocate(int);
template void TArray<ICharacter*>::Erase(ICharacter**, ICharacter**);
template void TArray<ICharacter*>::Add<ICharacter* const*>(ICharacter* const*, ICharacter* const*);
template void TArray<TDialogueLine*>::Erase(TDialogueLine**, TDialogueLine**);
template void TArray<ICharacter*>::Reset();
// FUNCTION: SHH 0x10133cb0 ?Add@?$TArray@PAUIObject@@@@QAEXABU1@@Z
template void TArray<IObject*>::Add(TArray<IObject*> const&);
// FUNCTION: SHH 0x101414c0 ?Add@?$TArray@PAUICharacter@@@@QAEXABU1@@Z
template void TArray<ICharacter*>::Add(TArray<ICharacter*> const&);
// FUNCTION: SHH 0x101443e0 ??4?$TArray@PAUICharacter@@@@QAEAAU0@ABU0@@Z
template TArray<ICharacter*>& TArray<ICharacter*>::operator=(TArray<ICharacter*> const&);

// FUNCTION: SHH 0x101357f0 ??1?$TArray@UTTalker@@@@UAE@XZ
template TArray<TTalker>::~TArray();
// FUNCTION: SHH 0x10135900 ?Reset@?$TArray@UTTalker@@@@QAEXXZ
template void TArray<TTalker>::Reset();
// FUNCTION: SHH 0x101359d0 ?OnHeapSwitch@?$TArray@UTTalker@@@@UAEXXZ
template void TArray<TTalker>::OnHeapSwitch();
// FUNCTION: SHH 0x10135a10 ?OnHeapReset@?$TArray@UTTalker@@@@UAEXXZ
template void TArray<TTalker>::OnHeapReset();
// FUNCTION: SHH 0x10138450 ?Add@?$TArray@UTColorString@@@@QAEHABUTColorString@@@Z
template int TArray<TColorString>::Add(TColorString const&);
// FUNCTION: SHH 0x1013dcf0 ?Expand@?$TArray@UTColorString@@@@AAEXH@Z
template void TArray<TColorString>::Expand(int);
// FUNCTION: SHH 0x1013dd90 ?MoveToNewBuffer@?$TArray@UTColorString@@@@AAEXXZ
template void TArray<TColorString>::MoveToNewBuffer();
// FUNCTION: SHH 0x10141240 ?SetAllocLength@?$TArray@UTColorString@@@@QAEXH@Z
template void TArray<TColorString>::SetAllocLength(int);
// FUNCTION: SHH 0x101413b0 ?Allocate@?$TArray@UTColorString@@@@CAPAUTColorString@@H@Z
template TColorString* TArray<TColorString>::Allocate(int);
// FUNCTION: SHH 0x10143190 ?Erase@?$TArray@UTColorString@@@@QAEXPAUTColorString@@0@Z
template void TArray<TColorString>::Erase(TColorString*, TColorString*);
// FUNCTION: SHH 0x101432a0 ??$Destroy@PAUTColorString@@@opt@@YAXPAUTColorString@@0@Z
template void opt::Destroy<TColorString*>(TColorString*, TColorString*);
// FUNCTION: SHH 0x1013a7a0 ??_E?$TArray@UTTalker@@@@UAEPAXI@Z

// Compiler-generated functions
// FUNCTION: SHH 0x10133230 ??1TColorString@@QAE@XZ
// FUNCTION: SHH 0x1013aae0 ??0TColorString@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10141400 ??$UninitializedCopy@PAUTColorString@@PAU1@@opt@@YAXPAUTColorString@@00@Z
// FUNCTION: SHH 0x10144310 ??$MoveOpt@PAUTColorString@@PAU1@@detail@opt@@YAXPAUTColorString@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x10133d40 ?Add@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@QAEHABUTFeedbackEntry@TFeedbackEngine@@@Z
template int TArray<TFeedbackEngine::TFeedbackEntry>::Add(TFeedbackEngine::TFeedbackEntry const&);
// FUNCTION: SHH 0x10133f40 ?Remove@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@QAE_NH@Z
template bool TArray<TFeedbackEngine::TFeedbackEntry>::Remove(int);
// FUNCTION: SHH 0x10133fb0 ??0?$TArray@UTCameraDirection@@@@QAE@XZ
template TArray<TCameraDirection>::TArray();
// FUNCTION: SHH 0x10134030 ??1?$TArray@UTCameraDirection@@@@UAE@XZ
template TArray<TCameraDirection>::~TArray();
// FUNCTION: SHH 0x10134140 ?Reset@?$TArray@UTCameraDirection@@@@QAEXXZ
template void TArray<TCameraDirection>::Reset();
// FUNCTION: SHH 0x10134210 ?OnHeapSwitch@?$TArray@UTCameraDirection@@@@UAEXXZ
template void TArray<TCameraDirection>::OnHeapSwitch();
// FUNCTION: SHH 0x10134250 ?OnHeapReset@?$TArray@UTCameraDirection@@@@UAEXXZ
template void TArray<TCameraDirection>::OnHeapReset();
// FUNCTION: SHH 0x10134330 ??0?$TArray@UTAnimationDirection@@@@QAE@XZ
template TArray<TAnimationDirection>::TArray();
// FUNCTION: SHH 0x101343b0 ??1?$TArray@UTAnimationDirection@@@@UAE@XZ
template TArray<TAnimationDirection>::~TArray();
// FUNCTION: SHH 0x101344b0 ?Reset@?$TArray@UTAnimationDirection@@@@QAEXXZ
template void TArray<TAnimationDirection>::Reset();
// FUNCTION: SHH 0x10134570 ?OnHeapSwitch@?$TArray@UTAnimationDirection@@@@UAEXXZ
template void TArray<TAnimationDirection>::OnHeapSwitch();
// FUNCTION: SHH 0x101345b0 ?OnHeapReset@?$TArray@UTAnimationDirection@@@@UAEXXZ
template void TArray<TAnimationDirection>::OnHeapReset();
// FUNCTION: SHH 0x10134680 ??0?$TArray@UTEventDirection@@@@QAE@XZ
template TArray<TEventDirection>::TArray();
// FUNCTION: SHH 0x10134700 ??1?$TArray@UTEventDirection@@@@UAE@XZ
template TArray<TEventDirection>::~TArray();
// FUNCTION: SHH 0x10134800 ?Reset@?$TArray@UTEventDirection@@@@QAEXXZ
template void TArray<TEventDirection>::Reset();
// FUNCTION: SHH 0x101348c0 ?OnHeapSwitch@?$TArray@UTEventDirection@@@@UAEXXZ
template void TArray<TEventDirection>::OnHeapSwitch();
// FUNCTION: SHH 0x10134900 ?OnHeapReset@?$TArray@UTEventDirection@@@@UAEXXZ
template void TArray<TEventDirection>::OnHeapReset();
// FUNCTION: SHH 0x101349d0 ??0?$TArray@UTSoundDirection@@@@QAE@XZ
template TArray<TSoundDirection>::TArray();
// FUNCTION: SHH 0x10134a50 ??1?$TArray@UTSoundDirection@@@@UAE@XZ
template TArray<TSoundDirection>::~TArray();
// FUNCTION: SHH 0x10134b60 ?Reset@?$TArray@UTSoundDirection@@@@QAEXXZ
template void TArray<TSoundDirection>::Reset();
// FUNCTION: SHH 0x10134c30 ?OnHeapSwitch@?$TArray@UTSoundDirection@@@@UAEXXZ
template void TArray<TSoundDirection>::OnHeapSwitch();
// FUNCTION: SHH 0x10134c70 ?OnHeapReset@?$TArray@UTSoundDirection@@@@UAEXXZ
template void TArray<TSoundDirection>::OnHeapReset();
// FUNCTION: SHH 0x10135af0 ??1?$TArray@UTDialogueEventShortcut@@@@UAE@XZ
template TArray<TDialogueEventShortcut>::~TArray();
// FUNCTION: SHH 0x10135bf0 ?Reset@?$TArray@UTDialogueEventShortcut@@@@QAEXXZ
template void TArray<TDialogueEventShortcut>::Reset();
// FUNCTION: SHH 0x10135cb0 ?OnHeapSwitch@?$TArray@UTDialogueEventShortcut@@@@UAEXXZ
template void TArray<TDialogueEventShortcut>::OnHeapSwitch();
// FUNCTION: SHH 0x10135cf0 ?OnHeapReset@?$TArray@UTDialogueEventShortcut@@@@UAEXXZ
template void TArray<TDialogueEventShortcut>::OnHeapReset();
// FUNCTION: SHH 0x10135dc0 ??1?$TArray@UTDialogueName@@@@UAE@XZ
template TArray<TDialogueName>::~TArray();
// FUNCTION: SHH 0x10135ec0 ?Reset@?$TArray@UTDialogueName@@@@QAEXXZ
template void TArray<TDialogueName>::Reset();
// FUNCTION: SHH 0x10135f80 ?OnHeapSwitch@?$TArray@UTDialogueName@@@@UAEXXZ
template void TArray<TDialogueName>::OnHeapSwitch();
// FUNCTION: SHH 0x10135fc0 ?OnHeapReset@?$TArray@UTDialogueName@@@@UAEXXZ
template void TArray<TDialogueName>::OnHeapReset();
// FUNCTION: SHH 0x10136090 ??1?$TArray@UTDialogueSpeaker@@@@UAE@XZ
template TArray<TDialogueSpeaker>::~TArray();
// FUNCTION: SHH 0x10136190 ?Reset@?$TArray@UTDialogueSpeaker@@@@QAEXXZ
template void TArray<TDialogueSpeaker>::Reset();
// FUNCTION: SHH 0x10136250 ?OnHeapSwitch@?$TArray@UTDialogueSpeaker@@@@UAEXXZ
template void TArray<TDialogueSpeaker>::OnHeapSwitch();
// FUNCTION: SHH 0x10136290 ?OnHeapReset@?$TArray@UTDialogueSpeaker@@@@UAEXXZ
template void TArray<TDialogueSpeaker>::OnHeapReset();
// FUNCTION: SHH 0x10136360 ??1?$TArray@UTDialogueExpression@@@@UAE@XZ
template TArray<TDialogueExpression>::~TArray();
// FUNCTION: SHH 0x10136470 ?Reset@?$TArray@UTDialogueExpression@@@@QAEXXZ
template void TArray<TDialogueExpression>::Reset();
// FUNCTION: SHH 0x10136540 ?OnHeapSwitch@?$TArray@UTDialogueExpression@@@@UAEXXZ
template void TArray<TDialogueExpression>::OnHeapSwitch();
// FUNCTION: SHH 0x10136580 ?OnHeapReset@?$TArray@UTDialogueExpression@@@@UAEXXZ
template void TArray<TDialogueExpression>::OnHeapReset();
// FUNCTION: SHH 0x10136660 ??1?$TArray@UTDialogueCondition@@@@UAE@XZ
template TArray<TDialogueCondition>::~TArray();
// FUNCTION: SHH 0x10136760 ?OnHeapSwitch@?$TArray@UTDialogueCondition@@@@UAEXXZ
template void TArray<TDialogueCondition>::OnHeapSwitch();
// FUNCTION: SHH 0x101367a0 ?OnHeapReset@?$TArray@UTDialogueCondition@@@@UAEXXZ
template void TArray<TDialogueCondition>::OnHeapReset();
// FUNCTION: SHH 0x10136870 ??1?$TArray@UTDialogueType@@@@UAE@XZ
template TArray<TDialogueType>::~TArray();
// FUNCTION: SHH 0x10136970 ?Reset@?$TArray@UTDialogueType@@@@QAEXXZ
template void TArray<TDialogueType>::Reset();
// FUNCTION: SHH 0x10136a30 ?OnHeapSwitch@?$TArray@UTDialogueType@@@@UAEXXZ
template void TArray<TDialogueType>::OnHeapSwitch();
// FUNCTION: SHH 0x10136a70 ?OnHeapReset@?$TArray@UTDialogueType@@@@UAEXXZ
template void TArray<TDialogueType>::OnHeapReset();
// FUNCTION: SHH 0x10136b40 ??1?$TArray@UTDialogueLine@@@@UAE@XZ
template TArray<TDialogueLine>::~TArray();
// FUNCTION: SHH 0x10136c40 ?Reset@?$TArray@UTDialogueLine@@@@QAEXXZ
template void TArray<TDialogueLine>::Reset();
// FUNCTION: SHH 0x10136d00 ?OnHeapSwitch@?$TArray@UTDialogueLine@@@@UAEXXZ
template void TArray<TDialogueLine>::OnHeapSwitch();
// FUNCTION: SHH 0x10136d40 ?OnHeapReset@?$TArray@UTDialogueLine@@@@UAEXXZ
template void TArray<TDialogueLine>::OnHeapReset();
// FUNCTION: SHH 0x10136e10 ??1?$TArray@UTDialoguePlaying@@@@UAE@XZ
template TArray<TDialoguePlaying>::~TArray();
// FUNCTION: SHH 0x10136f20 ?Reset@?$TArray@UTDialoguePlaying@@@@QAEXXZ
template void TArray<TDialoguePlaying>::Reset();
// FUNCTION: SHH 0x10136ff0 ?OnHeapSwitch@?$TArray@UTDialoguePlaying@@@@UAEXXZ
template void TArray<TDialoguePlaying>::OnHeapSwitch();
// FUNCTION: SHH 0x10137030 ?OnHeapReset@?$TArray@UTDialoguePlaying@@@@UAEXXZ
template void TArray<TDialoguePlaying>::OnHeapReset();
// FUNCTION: SHH 0x10137110 ?Add@?$TArray@UTDialoguePlaying@@@@QAEHABUTDialoguePlaying@@@Z
template int TArray<TDialoguePlaying>::Add(TDialoguePlaying const&);
// FUNCTION: SHH 0x10137260 ?Remove@?$TArray@UTDialoguePlaying@@@@QAE_NH@Z
template bool TArray<TDialoguePlaying>::Remove(int);
// FUNCTION: SHH 0x101372d0 ??1?$TArray@UTDialogueQueued@@@@UAE@XZ
template TArray<TDialogueQueued>::~TArray();
// FUNCTION: SHH 0x101373e0 ?Reset@?$TArray@UTDialogueQueued@@@@QAEXXZ
template void TArray<TDialogueQueued>::Reset();
// FUNCTION: SHH 0x101374b0 ?OnHeapSwitch@?$TArray@UTDialogueQueued@@@@UAEXXZ
template void TArray<TDialogueQueued>::OnHeapSwitch();
// FUNCTION: SHH 0x101374f0 ?OnHeapReset@?$TArray@UTDialogueQueued@@@@UAEXXZ
template void TArray<TDialogueQueued>::OnHeapReset();
// FUNCTION: SHH 0x101375d0 ?Add@?$TArray@UTDialogueQueued@@@@QAEHABUTDialogueQueued@@@Z
template int TArray<TDialogueQueued>::Add(TDialogueQueued const&);
// FUNCTION: SHH 0x10137740 ?Remove@?$TArray@UTDialogueQueued@@@@QAE_NH@Z
template bool TArray<TDialogueQueued>::Remove(int);
// FUNCTION: SHH 0x101377b0 ??1?$TArray@UTDialogueStopped@@@@UAE@XZ
template TArray<TDialogueStopped>::~TArray();
// FUNCTION: SHH 0x101378c0 ?Reset@?$TArray@UTDialogueStopped@@@@QAEXXZ
template void TArray<TDialogueStopped>::Reset();
// FUNCTION: SHH 0x10137990 ?OnHeapSwitch@?$TArray@UTDialogueStopped@@@@UAEXXZ
template void TArray<TDialogueStopped>::OnHeapSwitch();
// FUNCTION: SHH 0x101379d0 ?OnHeapReset@?$TArray@UTDialogueStopped@@@@UAEXXZ
template void TArray<TDialogueStopped>::OnHeapReset();
// FUNCTION: SHH 0x10137ab0 ?Add@?$TArray@UTDialogueStopped@@@@QAEHABUTDialogueStopped@@@Z
template int TArray<TDialogueStopped>::Add(TDialogueStopped const&);
// FUNCTION: SHH 0x10137c30 ?Remove@?$TArray@UTDialogueStopped@@@@QAE_NH@Z
template bool TArray<TDialogueStopped>::Remove(int);
// FUNCTION: SHH 0x10137ca0 ??1?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@UAE@XZ
template TArray<TDialogueEngine::TAudioDeleteMonitor>::~TArray();
// FUNCTION: SHH 0x10137db0 ?Reset@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@QAEXXZ
template void TArray<TDialogueEngine::TAudioDeleteMonitor>::Reset();
// FUNCTION: SHH 0x10137e80 ?OnHeapSwitch@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@UAEXXZ
template void TArray<TDialogueEngine::TAudioDeleteMonitor>::OnHeapSwitch();
// FUNCTION: SHH 0x10137ec0 ?OnHeapReset@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@UAEXXZ
template void TArray<TDialogueEngine::TAudioDeleteMonitor>::OnHeapReset();
// FUNCTION: SHH 0x10137fa0 ?Add@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@QAEHABUTAudioDeleteMonitor@TDialogueEngine@@@Z
template int TArray<TDialogueEngine::TAudioDeleteMonitor>::Add(TDialogueEngine::TAudioDeleteMonitor const&);
// FUNCTION: SHH 0x10138100 ?Remove@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@QAE_NH@Z
template bool TArray<TDialogueEngine::TAudioDeleteMonitor>::Remove(int);
// FUNCTION: SHH 0x1013a340 ?Clear@?$TSList@UTDialogueEvent@@@@QAEXXZ
template void TSList<TDialogueEvent>::Clear();
// FUNCTION: SHH 0x1013af50 ?At@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@QAEAAUTFeedbackEntry@TFeedbackEngine@@H@Z
template TFeedbackEngine::TFeedbackEntry& TArray<TFeedbackEngine::TFeedbackEntry>::At(int);
// FUNCTION: SHH 0x1013b040 ?Erase@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@QAEXPAUTFeedbackEntry@TFeedbackEngine@@0@Z
template void TArray<TFeedbackEngine::TFeedbackEntry>::Erase(TFeedbackEngine::TFeedbackEntry*, TFeedbackEngine::TFeedbackEntry*);
// FUNCTION: SHH 0x1013b160 ?Expand@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@AAEXH@Z
template void TArray<TFeedbackEngine::TFeedbackEntry>::Expand(int);
// FUNCTION: SHH 0x1013b200 ?MoveToNewBuffer@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@AAEXXZ
template void TArray<TFeedbackEngine::TFeedbackEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x1013b280 ??$Destroy@PAUTFeedbackEntry@TFeedbackEngine@@@opt@@YAXPAUTFeedbackEntry@TFeedbackEngine@@0@Z
template void opt::Destroy<TFeedbackEngine::TFeedbackEntry*>(TFeedbackEngine::TFeedbackEntry*, TFeedbackEngine::TFeedbackEntry*);
// FUNCTION: SHH 0x1013b2f0 ?SetLength@?$TArray@UTCameraDirection@@@@QAEXHABUTCameraDirection@@@Z
template void TArray<TCameraDirection>::SetLength(int, TCameraDirection const&);
// FUNCTION: SHH 0x1013b430 ?SetLength@?$TArray@UTAnimationDirection@@@@QAEXHABUTAnimationDirection@@@Z
template void TArray<TAnimationDirection>::SetLength(int, TAnimationDirection const&);
// FUNCTION: SHH 0x1013b570 ??$Destroy@PAUTAnimationDirection@@@opt@@YAXPAUTAnimationDirection@@0@Z
template void opt::Destroy<TAnimationDirection*>(TAnimationDirection*, TAnimationDirection*);
// FUNCTION: SHH 0x1013b620 ?SetLength@?$TArray@UTEventDirection@@@@QAEXHABUTEventDirection@@@Z
template void TArray<TEventDirection>::SetLength(int, TEventDirection const&);
// FUNCTION: SHH 0x1013b780 ??$Destroy@PAUTEventDirection@@@opt@@YAXPAUTEventDirection@@0@Z
template void opt::Destroy<TEventDirection*>(TEventDirection*, TEventDirection*);
// FUNCTION: SHH 0x1013b7e0 ?SetLength@?$TArray@UTSoundDirection@@@@QAEXHABUTSoundDirection@@@Z
template void TArray<TSoundDirection>::SetLength(int, TSoundDirection const&);
// FUNCTION: SHH 0x1013bbf0 ?PushBack@?$TSList@UTDialogueEvent@@@@QAEXABUTDialogueEvent@@@Z
template void TSList<TDialogueEvent>::PushBack(TDialogueEvent const&);
// FUNCTION: SHH 0x1013bd00 ?SetLength@?$TArray@UTDialogueEventShortcut@@@@QAEXHABUTDialogueEventShortcut@@@Z
template void TArray<TDialogueEventShortcut>::SetLength(int, TDialogueEventShortcut const&);
// FUNCTION: SHH 0x1013be70 ??$Destroy@PAUTDialogueEventShortcut@@@opt@@YAXPAUTDialogueEventShortcut@@0@Z
template void opt::Destroy<TDialogueEventShortcut*>(TDialogueEventShortcut*, TDialogueEventShortcut*);
// FUNCTION: SHH 0x1013bf20 ?SetLength@?$TArray@UTDialogueName@@@@QAEXHABUTDialogueName@@@Z
template void TArray<TDialogueName>::SetLength(int, TDialogueName const&);
// FUNCTION: SHH 0x1013c090 ??$Destroy@PAUTDialogueName@@@opt@@YAXPAUTDialogueName@@0@Z
template void opt::Destroy<TDialogueName*>(TDialogueName*, TDialogueName*);
// FUNCTION: SHH 0x1013c100 ?SetLength@?$TArray@UTDialogueSpeaker@@@@QAEXHABUTDialogueSpeaker@@@Z
template void TArray<TDialogueSpeaker>::SetLength(int, TDialogueSpeaker const&);
// FUNCTION: SHH 0x1013c270 ?At@?$TArray@UTDialogueSpeaker@@@@QAEAAUTDialogueSpeaker@@H@Z
template TDialogueSpeaker& TArray<TDialogueSpeaker>::At(int);
// FUNCTION: SHH 0x1013c360 ??$Destroy@PAUTDialogueSpeaker@@@opt@@YAXPAUTDialogueSpeaker@@0@Z
template void opt::Destroy<TDialogueSpeaker*>(TDialogueSpeaker*, TDialogueSpeaker*);
// FUNCTION: SHH 0x1013c410 ?SetLength@?$TArray@UTDialogueExpression@@@@QAEXHABUTDialogueExpression@@@Z
template void TArray<TDialogueExpression>::SetLength(int, TDialogueExpression const&);
// FUNCTION: SHH 0x1013c510 ?At@?$TArray@UTDialogueExpression@@@@QAEAAUTDialogueExpression@@H@Z
template TDialogueExpression& TArray<TDialogueExpression>::At(int);
// FUNCTION: SHH 0x1013c600 ?SetLength@?$TArray@UTDialogueCondition@@@@QAEXHABUTDialogueCondition@@@Z
template void TArray<TDialogueCondition>::SetLength(int, TDialogueCondition const&);
// FUNCTION: SHH 0x1013c760 ?At@?$TArray@UTDialogueCondition@@@@QAEAAUTDialogueCondition@@H@Z
template TDialogueCondition& TArray<TDialogueCondition>::At(int);
// FUNCTION: SHH 0x1013c850 ??$Destroy@PAUTDialogueCondition@@@opt@@YAXPAUTDialogueCondition@@0@Z
template void opt::Destroy<TDialogueCondition*>(TDialogueCondition*, TDialogueCondition*);
// FUNCTION: SHH 0x1013c8b0 ?SetLength@?$TArray@UTDialogueType@@@@QAEXHABUTDialogueType@@@Z
template void TArray<TDialogueType>::SetLength(int, TDialogueType const&);
// FUNCTION: SHH 0x1013c9f0 ?At@?$TArray@UTDialogueType@@@@QAEAAUTDialogueType@@H@Z
template TDialogueType& TArray<TDialogueType>::At(int);
// FUNCTION: SHH 0x1013cae0 ??$Destroy@PAUTDialogueType@@@opt@@YAXPAUTDialogueType@@0@Z
template void opt::Destroy<TDialogueType*>(TDialogueType*, TDialogueType*);
// FUNCTION: SHH 0x1013cb40 ?SetLength@?$TArray@UTDialogueLine@@@@QAEXHABUTDialogueLine@@@Z
template void TArray<TDialogueLine>::SetLength(int, TDialogueLine const&);
// FUNCTION: SHH 0x1013ccc0 ??$Destroy@PAUTDialogueLine@@@opt@@YAXPAUTDialogueLine@@0@Z
template void opt::Destroy<TDialogueLine*>(TDialogueLine*, TDialogueLine*);
// FUNCTION: SHH 0x1013cd20 ?At@?$TArray@UTDialoguePlaying@@@@QBEABUTDialoguePlaying@@H@Z
template TDialoguePlaying const& TArray<TDialoguePlaying>::At(int)const ;
// FUNCTION: SHH 0x1013ce10 ?Erase@?$TArray@UTDialoguePlaying@@@@QAEXPAUTDialoguePlaying@@0@Z
template void TArray<TDialoguePlaying>::Erase(TDialoguePlaying*, TDialoguePlaying*);
// FUNCTION: SHH 0x1013cf20 ?Expand@?$TArray@UTDialoguePlaying@@@@AAEXH@Z
template void TArray<TDialoguePlaying>::Expand(int);
// FUNCTION: SHH 0x1013cfc0 ?MoveToNewBuffer@?$TArray@UTDialoguePlaying@@@@AAEXXZ
template void TArray<TDialoguePlaying>::MoveToNewBuffer();
// FUNCTION: SHH 0x1013d0a0 ?At@?$TArray@UTDialogueQueued@@@@QAEAAUTDialogueQueued@@H@Z
template TDialogueQueued& TArray<TDialogueQueued>::At(int);
// FUNCTION: SHH 0x1013d190 ?Erase@?$TArray@UTDialogueQueued@@@@QAEXPAUTDialogueQueued@@0@Z
template void TArray<TDialogueQueued>::Erase(TDialogueQueued*, TDialogueQueued*);
// FUNCTION: SHH 0x1013d2a0 ?Expand@?$TArray@UTDialogueQueued@@@@AAEXH@Z
template void TArray<TDialogueQueued>::Expand(int);
// FUNCTION: SHH 0x1013d340 ?MoveToNewBuffer@?$TArray@UTDialogueQueued@@@@AAEXXZ
template void TArray<TDialogueQueued>::MoveToNewBuffer();
// FUNCTION: SHH 0x1013d420 ?At@?$TArray@UTDialogueStopped@@@@QAEAAUTDialogueStopped@@H@Z
template TDialogueStopped& TArray<TDialogueStopped>::At(int);
// FUNCTION: SHH 0x1013d510 ?Erase@?$TArray@UTDialogueStopped@@@@QAEXPAUTDialogueStopped@@0@Z
template void TArray<TDialogueStopped>::Erase(TDialogueStopped*, TDialogueStopped*);
// FUNCTION: SHH 0x1013d620 ?Expand@?$TArray@UTDialogueStopped@@@@AAEXH@Z
template void TArray<TDialogueStopped>::Expand(int);
// FUNCTION: SHH 0x1013d6c0 ?MoveToNewBuffer@?$TArray@UTDialogueStopped@@@@AAEXXZ
template void TArray<TDialogueStopped>::MoveToNewBuffer();
// FUNCTION: SHH 0x1013d7b0 ?At@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@QAEAAUTAudioDeleteMonitor@TDialogueEngine@@H@Z
template TDialogueEngine::TAudioDeleteMonitor& TArray<TDialogueEngine::TAudioDeleteMonitor>::At(int);
// FUNCTION: SHH 0x1013d8a0 ?Erase@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@QAEXPAUTAudioDeleteMonitor@TDialogueEngine@@0@Z
template void TArray<TDialogueEngine::TAudioDeleteMonitor>::Erase(TDialogueEngine::TAudioDeleteMonitor*, TDialogueEngine::TAudioDeleteMonitor*);
// FUNCTION: SHH 0x1013d9a0 ?Expand@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@AAEXH@Z
template void TArray<TDialogueEngine::TAudioDeleteMonitor>::Expand(int);
// FUNCTION: SHH 0x1013da40 ?MoveToNewBuffer@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@AAEXXZ
template void TArray<TDialogueEngine::TAudioDeleteMonitor>::MoveToNewBuffer();
// FUNCTION: SHH 0x1013f280 ?SetAllocLength@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@QAEXH@Z
template void TArray<TFeedbackEngine::TFeedbackEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x1013f3f0 ?Allocate@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@CAPAUTFeedbackEntry@TFeedbackEngine@@H@Z
template TFeedbackEngine::TFeedbackEntry* TArray<TFeedbackEngine::TFeedbackEntry>::Allocate(int);
// FUNCTION: SHH 0x1013f510 ?Erase@?$TArray@UTCameraDirection@@@@QAEXPAUTCameraDirection@@0@Z
template void TArray<TCameraDirection>::Erase(TCameraDirection*, TCameraDirection*);
// FUNCTION: SHH 0x1013f620 ?Expand@?$TArray@UTCameraDirection@@@@AAEXH@Z
template void TArray<TCameraDirection>::Expand(int);
// FUNCTION: SHH 0x1013f6c0 ?Erase@?$TArray@UTAnimationDirection@@@@QAEXPAUTAnimationDirection@@0@Z
template void TArray<TAnimationDirection>::Erase(TAnimationDirection*, TAnimationDirection*);
// FUNCTION: SHH 0x1013f7b0 ?Expand@?$TArray@UTAnimationDirection@@@@AAEXH@Z
template void TArray<TAnimationDirection>::Expand(int);
// FUNCTION: SHH 0x1013f850 ?Erase@?$TArray@UTEventDirection@@@@QAEXPAUTEventDirection@@0@Z
template void TArray<TEventDirection>::Erase(TEventDirection*, TEventDirection*);
// FUNCTION: SHH 0x1013f940 ?Expand@?$TArray@UTEventDirection@@@@AAEXH@Z
template void TArray<TEventDirection>::Expand(int);
// FUNCTION: SHH 0x1013f9e0 ?Erase@?$TArray@UTSoundDirection@@@@QAEXPAUTSoundDirection@@0@Z
template void TArray<TSoundDirection>::Erase(TSoundDirection*, TSoundDirection*);
// FUNCTION: SHH 0x1013faf0 ?Expand@?$TArray@UTSoundDirection@@@@AAEXH@Z
template void TArray<TSoundDirection>::Expand(int);
// FUNCTION: SHH 0x1013fbf0 ?At@?$TArray@UTDialogueEventShortcut@@@@QAEAAUTDialogueEventShortcut@@H@Z
template TDialogueEventShortcut& TArray<TDialogueEventShortcut>::At(int);
// FUNCTION: SHH 0x1013fce0 ?Erase@?$TArray@UTDialogueEventShortcut@@@@QAEXPAUTDialogueEventShortcut@@0@Z
template void TArray<TDialogueEventShortcut>::Erase(TDialogueEventShortcut*, TDialogueEventShortcut*);
// FUNCTION: SHH 0x1013fde0 ?Expand@?$TArray@UTDialogueEventShortcut@@@@AAEXH@Z
template void TArray<TDialogueEventShortcut>::Expand(int);
// FUNCTION: SHH 0x1013fe80 ?Erase@?$TArray@UTDialogueName@@@@QAEXPAUTDialogueName@@0@Z
template void TArray<TDialogueName>::Erase(TDialogueName*, TDialogueName*);
// FUNCTION: SHH 0x1013ff80 ?Expand@?$TArray@UTDialogueName@@@@AAEXH@Z
template void TArray<TDialogueName>::Expand(int);
// FUNCTION: SHH 0x10140020 ?Erase@?$TArray@UTDialogueSpeaker@@@@QAEXPAUTDialogueSpeaker@@0@Z
template void TArray<TDialogueSpeaker>::Erase(TDialogueSpeaker*, TDialogueSpeaker*);
// FUNCTION: SHH 0x10140120 ?Expand@?$TArray@UTDialogueSpeaker@@@@AAEXH@Z
template void TArray<TDialogueSpeaker>::Expand(int);
// FUNCTION: SHH 0x101401c0 ?Erase@?$TArray@UTDialogueExpression@@@@QAEXPAUTDialogueExpression@@0@Z
template void TArray<TDialogueExpression>::Erase(TDialogueExpression*, TDialogueExpression*);
// FUNCTION: SHH 0x101402c0 ?Expand@?$TArray@UTDialogueExpression@@@@AAEXH@Z
template void TArray<TDialogueExpression>::Expand(int);
// FUNCTION: SHH 0x10140360 ?Erase@?$TArray@UTDialogueCondition@@@@QAEXPAUTDialogueCondition@@0@Z
template void TArray<TDialogueCondition>::Erase(TDialogueCondition*, TDialogueCondition*);
// FUNCTION: SHH 0x10140450 ?Expand@?$TArray@UTDialogueCondition@@@@AAEXH@Z
template void TArray<TDialogueCondition>::Expand(int);
// FUNCTION: SHH 0x101404f0 ?Erase@?$TArray@UTDialogueType@@@@QAEXPAUTDialogueType@@0@Z
template void TArray<TDialogueType>::Erase(TDialogueType*, TDialogueType*);
// FUNCTION: SHH 0x101405e0 ?Expand@?$TArray@UTDialogueType@@@@AAEXH@Z
template void TArray<TDialogueType>::Expand(int);
// FUNCTION: SHH 0x10140680 ?Erase@?$TArray@UTDialogueLine@@@@QAEXPAUTDialogueLine@@0@Z
template void TArray<TDialogueLine>::Erase(TDialogueLine*, TDialogueLine*);
// FUNCTION: SHH 0x10140770 ?Expand@?$TArray@UTDialogueLine@@@@AAEXH@Z
template void TArray<TDialogueLine>::Expand(int);
// FUNCTION: SHH 0x10140810 ?SetAllocLength@?$TArray@UTDialoguePlaying@@@@QAEXH@Z
template void TArray<TDialoguePlaying>::SetAllocLength(int);
// FUNCTION: SHH 0x10140a40 ?Allocate@?$TArray@UTDialoguePlaying@@@@CAPAUTDialoguePlaying@@H@Z
template TDialoguePlaying* TArray<TDialoguePlaying>::Allocate(int);
// FUNCTION: SHH 0x10140a90 ?SetAllocLength@?$TArray@UTDialogueQueued@@@@QAEXH@Z
template void TArray<TDialogueQueued>::SetAllocLength(int);
// FUNCTION: SHH 0x10140cd0 ?Allocate@?$TArray@UTDialogueQueued@@@@CAPAUTDialogueQueued@@H@Z
template TDialogueQueued* TArray<TDialogueQueued>::Allocate(int);
// FUNCTION: SHH 0x10140d20 ?SetAllocLength@?$TArray@UTDialogueStopped@@@@QAEXH@Z
template void TArray<TDialogueStopped>::SetAllocLength(int);
// FUNCTION: SHH 0x10140f70 ?Allocate@?$TArray@UTDialogueStopped@@@@CAPAUTDialogueStopped@@H@Z
template TDialogueStopped* TArray<TDialogueStopped>::Allocate(int);
// FUNCTION: SHH 0x10140fc0 ?SetAllocLength@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@QAEXH@Z
template void TArray<TDialogueEngine::TAudioDeleteMonitor>::SetAllocLength(int);
// FUNCTION: SHH 0x101411f0 ?Allocate@?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@CAPAUTAudioDeleteMonitor@TDialogueEngine@@H@Z
template TDialogueEngine::TAudioDeleteMonitor* TArray<TDialogueEngine::TAudioDeleteMonitor>::Allocate(int);
// FUNCTION: SHH 0x10141ff0 ?SetAllocLength@?$TArray@UTCameraDirection@@@@QAEXH@Z
template void TArray<TCameraDirection>::SetAllocLength(int);
// FUNCTION: SHH 0x10142150 ?SetAllocLength@?$TArray@UTAnimationDirection@@@@QAEXH@Z
template void TArray<TAnimationDirection>::SetAllocLength(int);
// FUNCTION: SHH 0x101422c0 ?SetAllocLength@?$TArray@UTEventDirection@@@@QAEXH@Z
template void TArray<TEventDirection>::SetAllocLength(int);
// FUNCTION: SHH 0x10142430 ?SetAllocLength@?$TArray@UTSoundDirection@@@@QAEXH@Z
template void TArray<TSoundDirection>::SetAllocLength(int);
// FUNCTION: SHH 0x101426d0 ?SetAllocLength@?$TArray@UTDialogueEventShortcut@@@@QAEXH@Z
template void TArray<TDialogueEventShortcut>::SetAllocLength(int);
// FUNCTION: SHH 0x10142840 ?SetAllocLength@?$TArray@UTDialogueName@@@@QAEXH@Z
template void TArray<TDialogueName>::SetAllocLength(int);
// FUNCTION: SHH 0x101429b0 ?SetAllocLength@?$TArray@UTDialogueSpeaker@@@@QAEXH@Z
template void TArray<TDialogueSpeaker>::SetAllocLength(int);
// FUNCTION: SHH 0x10142b20 ?SetAllocLength@?$TArray@UTDialogueExpression@@@@QAEXH@Z
template void TArray<TDialogueExpression>::SetAllocLength(int);
// FUNCTION: SHH 0x10142d40 ?SetAllocLength@?$TArray@UTDialogueCondition@@@@QAEXH@Z
template void TArray<TDialogueCondition>::SetAllocLength(int);
// FUNCTION: SHH 0x10142eb0 ?SetAllocLength@?$TArray@UTDialogueType@@@@QAEXH@Z
template void TArray<TDialogueType>::SetAllocLength(int);
// FUNCTION: SHH 0x10143020 ?SetAllocLength@?$TArray@UTDialogueLine@@@@QAEXH@Z
template void TArray<TDialogueLine>::SetAllocLength(int);
// FUNCTION: SHH 0x101436f0 ?Allocate@?$TArray@UTCameraDirection@@@@CAPAUTCameraDirection@@H@Z
template TCameraDirection* TArray<TCameraDirection>::Allocate(int);
// FUNCTION: SHH 0x101438c0 ?Allocate@?$TArray@UTAnimationDirection@@@@CAPAUTAnimationDirection@@H@Z
template TAnimationDirection* TArray<TAnimationDirection>::Allocate(int);
// FUNCTION: SHH 0x101439d0 ?Allocate@?$TArray@UTEventDirection@@@@CAPAUTEventDirection@@H@Z
template TEventDirection* TArray<TEventDirection>::Allocate(int);
// FUNCTION: SHH 0x10143af0 ?Allocate@?$TArray@UTSoundDirection@@@@CAPAUTSoundDirection@@H@Z
template TSoundDirection* TArray<TSoundDirection>::Allocate(int);
// FUNCTION: SHH 0x10143bd0 ?Allocate@?$TArray@UTDialogueEventShortcut@@@@CAPAUTDialogueEventShortcut@@H@Z
template TDialogueEventShortcut* TArray<TDialogueEventShortcut>::Allocate(int);
// FUNCTION: SHH 0x10143d00 ?Allocate@?$TArray@UTDialogueName@@@@CAPAUTDialogueName@@H@Z
template TDialogueName* TArray<TDialogueName>::Allocate(int);
// FUNCTION: SHH 0x10143e30 ?Allocate@?$TArray@UTDialogueSpeaker@@@@CAPAUTDialogueSpeaker@@H@Z
template TDialogueSpeaker* TArray<TDialogueSpeaker>::Allocate(int);
// FUNCTION: SHH 0x10143f60 ?Allocate@?$TArray@UTDialogueExpression@@@@CAPAUTDialogueExpression@@H@Z
template TDialogueExpression* TArray<TDialogueExpression>::Allocate(int);
// FUNCTION: SHH 0x10143fb0 ?Allocate@?$TArray@UTDialogueCondition@@@@CAPAUTDialogueCondition@@H@Z
template TDialogueCondition* TArray<TDialogueCondition>::Allocate(int);
// FUNCTION: SHH 0x101440d0 ?Allocate@?$TArray@UTDialogueType@@@@CAPAUTDialogueType@@H@Z
template TDialogueType* TArray<TDialogueType>::Allocate(int);
// FUNCTION: SHH 0x101441e0 ?Allocate@?$TArray@UTDialogueLine@@@@CAPAUTDialogueLine@@H@Z
template TDialogueLine* TArray<TDialogueLine>::Allocate(int);
// FUNCTION: SHH 0x10144f60 ??0?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@QAE@XZ
template TArray<TFeedbackEngine::TFeedbackEntry>::TArray();
// FUNCTION: SHH 0x10144fe0 ?OnHeapSwitch@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@UAEXXZ
template void TArray<TFeedbackEngine::TFeedbackEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10145020 ?OnHeapReset@?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@UAEXXZ
template void TArray<TFeedbackEngine::TFeedbackEntry>::OnHeapReset();
// FUNCTION: SHH 0x10145130 ??1?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@UAE@XZ
template TArray<TFeedbackEngine::TFeedbackEntry>::~TArray();
// FUNCTION: SHH 0x1013a620 ??_G?$TArray@UTCameraDirection@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a660 ??_E?$TArray@UTAnimationDirection@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a6a0 ??_G?$TArray@UTEventDirection@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a6e0 ??_G?$TArray@UTSoundDirection@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a7e0 ??_G?$TArray@UTDialogueEventShortcut@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a820 ??_E?$TArray@UTDialogueName@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a860 ??_G?$TArray@UTDialogueSpeaker@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a8a0 ??_G?$TArray@UTDialogueExpression@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a8e0 ??_E?$TArray@UTDialogueCondition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a920 ??_E?$TArray@UTDialogueType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a960 ??_E?$TArray@UTDialogueLine@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a9a0 ??_G?$TArray@UTDialoguePlaying@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013a9e0 ??_E?$TArray@UTDialogueQueued@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013aa20 ??_E?$TArray@UTDialogueStopped@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013aa60 ??_E?$TArray@UTAudioDeleteMonitor@TDialogueEngine@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101450f0 ??_E?$TArray@UTFeedbackEntry@TFeedbackEngine@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10139230 ??$?6UTDialogueEventShortcut@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTDialogueEventShortcut@@@@@Z
template TArchive& operator<< <TDialogueEventShortcut>(TArchive&, TArray<TDialogueEventShortcut>&);
// FUNCTION: SHH 0x10139410 ??$?6UTDialogueName@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTDialogueName@@@@@Z
template TArchive& operator<< <TDialogueName>(TArchive&, TArray<TDialogueName>&);
// FUNCTION: SHH 0x101395d0 ??$?6UTDialogueExpression@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTDialogueExpression@@@@@Z
template TArchive& operator<< <TDialogueExpression>(TArchive&, TArray<TDialogueExpression>&);
// FUNCTION: SHH 0x10139770 ??$?6UTDialogueCondition@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTDialogueCondition@@@@@Z
template TArchive& operator<< <TDialogueCondition>(TArchive&, TArray<TDialogueCondition>&);
// FUNCTION: SHH 0x10139930 ??$?6UTDialogueType@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTDialogueType@@@@@Z
template TArchive& operator<< <TDialogueType>(TArchive&, TArray<TDialogueType>&);
// FUNCTION: SHH 0x10139c90 ??$?6UTDialogueLine@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTDialogueLine@@@@@Z
template TArchive& operator<< <TDialogueLine>(TArchive&, TArray<TDialogueLine>&);
// FUNCTION: SHH 0x1013a400 ??$?6UTDialogueSpeaker@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTDialogueSpeaker@@@@@Z
template TArchive& operator<< <TDialogueSpeaker>(TArchive&, TArray<TDialogueSpeaker>&);

// FUNCTION: SHH 0x10133480 ??1TTagList@@QAE@XZ
// FUNCTION: SHH 0x10138a60
template TArray<TTagList>::~TArray();
// FUNCTION: SHH 0x10138b60
template void TArray<TTagList>::OnHeapSwitch();
// FUNCTION: SHH 0x10138ba0
template void TArray<TTagList>::OnHeapReset();
// FUNCTION: SHH 0x10138c70
template int TArray<TTagList>::Add(const TTagList&);
// FUNCTION: SHH 0x1013ab90 ??_E?$TArray@UTTagList@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013e210
template TTagList& TArray<TTagList>::At(int);
// FUNCTION: SHH 0x1013e300
template void TArray<TTagList>::Expand(int);
// FUNCTION: SHH 0x1013e3a0
template void TArray<TTagList>::MoveToNewBuffer();
// FUNCTION: SHH 0x1013e420
template void opt::Destroy<TTagList*>(TTagList*, TTagList*);
// FUNCTION: SHH 0x10141750
template void TArray<TTagList>::SetAllocLength(int);
// FUNCTION: SHH 0x101418c0
template TTagList* TArray<TTagList>::Allocate(int);
// FUNCTION: SHH 0x10141910 ??$UninitializedCopy@PAUTTagList@@PAU1@@opt@@YAXPAUTTagList@@00@Z
// FUNCTION: SHH 0x10143430
template void TArray<TTagList>::Erase(TTagList*, TTagList*);
// FUNCTION: SHH 0x101444c0 ??$MoveOpt@PAUTTagList@@PAU1@@detail@opt@@YAXPAUTTagList@@00U?$IsPODTag@$0A@@01@@Z



// FUNCTION: SHH 0x10134d50 ??$?6UTCameraDirection@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTCameraDirection@@@@@Z
template TArchive& operator<< <TCameraDirection>(TArchive&, TArray<TCameraDirection>&);
// FUNCTION: SHH 0x101350a0 ??$?6UTAnimationDirection@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTAnimationDirection@@@@@Z
template TArchive& operator<< <TAnimationDirection>(TArchive&, TArray<TAnimationDirection>&);
// FUNCTION: SHH 0x101354b0 ??$?6UTEventDirection@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTEventDirection@@@@@Z
template TArchive& operator<< <TEventDirection>(TArchive&, TArray<TEventDirection>&);
// FUNCTION: SHH 0x10135670 ??$?6UTSoundDirection@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTSoundDirection@@@@@Z
template TArchive& operator<< <TSoundDirection>(TArchive&, TArray<TSoundDirection>&);

// FUNCTION: SHH 0x1013b8f0 ??$WriteArrayHeader@UTCameraDirection@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTCameraDirection@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TCameraDirection>&);
// FUNCTION: SHH 0x1013b9b0 ??$WriteArrayHeader@UTAnimationDirection@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTAnimationDirection@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TAnimationDirection>&);
// FUNCTION: SHH 0x1013ba70 ??$WriteArrayHeader@UTEventDirection@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTEventDirection@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TEventDirection>&);
// FUNCTION: SHH 0x1013bb30 ??$WriteArrayHeader@UTSoundDirection@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTSoundDirection@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TSoundDirection>&);
// FUNCTION: SHH 0x1013e6d0 ??$WriteArrayHeader@UTDialogueEventShortcut@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTDialogueEventShortcut@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TDialogueEventShortcut>&);
// FUNCTION: SHH 0x1013e790 ??$WriteArrayHeader@UTDialogueName@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTDialogueName@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TDialogueName>&);
// FUNCTION: SHH 0x1013e850 ??$WriteArrayHeader@UTDialogueExpression@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTDialogueExpression@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TDialogueExpression>&);
// FUNCTION: SHH 0x1013e910 ??$WriteArrayHeader@UTDialogueCondition@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTDialogueCondition@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TDialogueCondition>&);
// FUNCTION: SHH 0x1013e9d0 ??$WriteArrayHeader@UTDialogueType@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTDialogueType@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TDialogueType>&);
// FUNCTION: SHH 0x1013ea90 ??$WriteArrayHeader@UTDialogueLine@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTDialogueLine@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TDialogueLine>&);
// FUNCTION: SHH 0x1013eb50 ??$WriteArrayHeader@UTDialogueSpeaker@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTDialogueSpeaker@@@@@Z
template void detail::WriteArrayHeader(TArchive&, const TArray<TDialogueSpeaker>&);

// Template instances and compiler-generated functions emitted by the recovered code.
// FUNCTION: SHH 0x10133530 ??0TDialogueDirection@@QAE@XZ
// FUNCTION: SHH 0x101335c0 ??1TDialogueDirection@@QAE@XZ
// FUNCTION: SHH 0x10133250 ??1TFeedbackEntry@TFeedbackEngine@@QAE@XZ
// FUNCTION: SHH 0x101393f0 ??1TDialogueEvent@@QAE@XZ
// FUNCTION: SHH 0x1013a720 ??1TAnimationDirection@@QAE@XZ
// FUNCTION: SHH 0x1013a780 ??1TEventDirection@@QAE@XZ
// FUNCTION: SHH 0x1013ac10 ??1TDialogueEventShortcut@@QAE@XZ
// FUNCTION: SHH 0x1013ac80 ??1TDialogueName@@QAE@XZ
// FUNCTION: SHH 0x1013aca0 ??1TDialogueCondition@@QAE@XZ
// FUNCTION: SHH 0x1013acc0 ??1TDialogueType@@QAE@XZ
// FUNCTION: SHH 0x1013ace0 ??1TDialogueLine@@QAE@XZ
// FUNCTION: SHH 0x1013adc0 ??1TDialogueSpeaker@@QAE@XZ
// FUNCTION: SHH 0x1013ec10 ??0TCameraDirection@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1013ed50 ??0TAnimationDirection@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1013ee40 ??4TDialogueEvent@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1013eee0 ??0TDialogueType@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1013f010 ??0TDialogueLine@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1013f1e0 ??0TDialogueEvent@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1013f440 ??$UninitializedCopy@PAUTFeedbackEntry@TFeedbackEngine@@PAU12@@opt@@YAXPAUTFeedbackEntry@TFeedbackEngine@@00@Z
// FUNCTION: SHH 0x10141bf0 ??4TAnimationDirection@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10141cf0 ??4TDialogueType@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10141e20 ??4TDialogueLine@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10143610 ??$MoveOpt@PAUTFeedbackEntry@TFeedbackEngine@@PAU12@@detail@opt@@YAXPAUTFeedbackEntry@TFeedbackEngine@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10143740 ??$UninitializedCopy@PAUTCameraDirection@@PAU1@@opt@@YAXPAUTCameraDirection@@00@Z
// FUNCTION: SHH 0x10143800 ??$Move@PAUTCameraDirection@@PAU1@@opt@@YAXPAUTCameraDirection@@00@Z
// FUNCTION: SHH 0x10143910 ??$UninitializedCopy@PAUTAnimationDirection@@PAU1@@opt@@YAXPAUTAnimationDirection@@00@Z
// FUNCTION: SHH 0x10143a20 ??$UninitializedCopy@PAUTEventDirection@@PAU1@@opt@@YAXPAUTEventDirection@@00@Z
// FUNCTION: SHH 0x10143c20 ??$UninitializedCopy@PAUTDialogueEventShortcut@@PAU1@@opt@@YAXPAUTDialogueEventShortcut@@00@Z
// FUNCTION: SHH 0x10143d50 ??$UninitializedCopy@PAUTDialogueName@@PAU1@@opt@@YAXPAUTDialogueName@@00@Z
// FUNCTION: SHH 0x10143e80 ??$UninitializedCopy@PAUTDialogueSpeaker@@PAU1@@opt@@YAXPAUTDialogueSpeaker@@00@Z
// FUNCTION: SHH 0x10144000 ??$UninitializedCopy@PAUTDialogueCondition@@PAU1@@opt@@YAXPAUTDialogueCondition@@00@Z
// FUNCTION: SHH 0x10144120 ??$UninitializedCopy@PAUTDialogueType@@PAU1@@opt@@YAXPAUTDialogueType@@00@Z
// FUNCTION: SHH 0x10144230 ??$UninitializedCopy@PAUTDialogueLine@@PAU1@@opt@@YAXPAUTDialogueLine@@00@Z
// FUNCTION: SHH 0x101445a0 ??$MoveOpt@PAUTAnimationDirection@@PAU1@@detail@opt@@YAXPAUTAnimationDirection@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10144690 ??$MoveOpt@PAUTEventDirection@@PAU1@@detail@opt@@YAXPAUTEventDirection@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10144940 ??$MoveOpt@PAUTDialogueEventShortcut@@PAU1@@detail@opt@@YAXPAUTDialogueEventShortcut@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10144a50 ??$MoveOpt@PAUTDialogueName@@PAU1@@detail@opt@@YAXPAUTDialogueName@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10144b40 ??$MoveOpt@PAUTDialogueSpeaker@@PAU1@@detail@opt@@YAXPAUTDialogueSpeaker@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10144c50 ??$MoveOpt@PAUTDialogueCondition@@PAU1@@detail@opt@@YAXPAUTDialogueCondition@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10144d30 ??$MoveOpt@PAUTDialogueType@@PAU1@@detail@opt@@YAXPAUTDialogueType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10144df0 ??$MoveOpt@PAUTDialogueLine@@PAU1@@detail@opt@@YAXPAUTDialogueLine@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1013fb90 ??0?$TSList@UTDialogueEvent@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10141fa0 ??4?$TSList@UTDialogueEvent@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10142670 ?Insert@?$TSList@UTDialogueEvent@@@@QAE?AUiterator@1@U21@ABU1@@Z
// FUNCTION: SHH 0x10143b40 ?Insert@?$TSList@UTDialogueEvent@@@@QAE?AUiterator@1@U21@00@Z
// FUNCTION: SHH 0x10144770 ?Insert@?$TSList@UTDialogueEvent@@@@QAE?AUiterator@1@U21@ABUTDialogueEvent@@@Z
// FUNCTION: SHH 0x1013a0c0 ?Serialize@?$TSList@UTDialogueEvent@@@@QAEXAAUTArchive@@@Z
template void TSList<TDialogueEvent>::Serialize(TArchive&);
