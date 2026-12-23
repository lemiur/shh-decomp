#include "RenderAPI.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "XMLSpecialFXObjects.h"















#include "DialogueEngine.h"
#include "TTargetConditionBase.h"
#include "Slayer\standard\StdBitField.h"
// include: c:\slayer\PC
#include "GO.h"
#include "ICharacter.h"
#include "TGameFacialAnimation.h"
#include "../GMesh/GMMesh.h"
#include "../../Slayer/Standard/StdPhoneme.h"
#include "GObjects/XMLSpecialFXManager.h"
// flags: /D RND_EXTERNAL




// Describes the event's timing and the direction it plays, for debug output.
TString TDialogueEvent::Desc() // FUNCTION: SHH 0x1011df90
{
	TDialogueEngine* engine = TGO::Interface_DialogueEngine();


	TString head("Event - [%s] [time: %.2f  dur: %.2f  word: %d  index: %d  tag: %s] ", "---", m_startTime, m_duration, m_startAfterWord, m_index, *m_tag);
	switch (m_type)
	{
	case DD_Camera:
	{
		TCameraDirection& direction = engine->DialogueDirections.m_cameraDirections[m_index];
		return head + direction.Desc();
	}
	case DD_Animation:
	{
		TAnimationDirection& direction = engine->DialogueDirections.m_animationDirections[m_index];
		return head + direction.Desc();
	}
	case DD_Event:
	{
		TEventDirection& direction = engine->DialogueDirections.m_eventDirections[m_index];
		return head + direction.Desc();
	}
	case DD_Sound:
	{
		TSoundDirection& direction = engine->DialogueDirections.m_soundDirections[m_index];
		return head + direction.Desc();
	}
	default:
		return head + TString("UNRECOGNIZED");
	}
}

// Returns true if newEvent should replace oldEvent: the old one was triggered before currentTime, or at the
// same time with a lower count.
bool TDialogueEvent::IsEventMoreRecent(const TDialogueEvent* newEvent, const TDialogueEvent* oldEvent, float currentTime) // FUNCTION: SHH 0x1011e280
{
	if (!newEvent)
		return false;
	if (!oldEvent)
		return true;
	float elapsed = currentTime - oldEvent->m_lastTimeTriggered;
	return elapsed > 0.0 || (elapsed == 0.0 && newEvent->m_count > oldEvent->m_count);
}

// Limits a word number to the last word of the line.
static inline int ClampStartWord(unsigned short startAfterWord, int lastWord)
{
	return startAfterWord <= lastWord ? startAfterWord : lastWord;
}
// Starts the event's camera, animation, trigger or sound direction once its time in the line has come.
void TDialogueEvent::QueryEvent(int index, float startTime, float currentTime, float delta, TDialogueEngine& engine) // FUNCTION: SHH 0x1011e300
{
	float elapsed = currentTime - startTime;




	if (m_startTime == 0.0f && m_startAfterWord != 0)
	{
		int i = engine.FindPlayingIndex(index);
		if (i >= 0)
		{
			TPhonemeData* pPhonemeData = engine.Playing[i].Phonemes;
			if (!pPhonemeData)
				pPhonemeData = engine.GetPhonemeData(*engine.Lines[index].SoundName);

			if (pPhonemeData && pPhonemeData->GetWordCount() > 0)
			{
				unsigned short startAfterWord = ClampStartWord(static_cast<unsigned short>(m_startAfterWord), pPhonemeData->GetWordCount() - 1);
				TPhonemeWord* word = pPhonemeData->GetWord(startAfterWord);
				m_startTime = MMin(static_cast<float>(word->GetStartTime() + 1.0), word->GetFinishTime());
			}

			if (m_startTime == 0.0f)
			{
				TString string = engine.Lines[index].GetLocalizedText().ASCIIString();
				const char* text = *string;
				int wordCount = 1;
				while (*text++)
				{
					if (*text == ' ')
						wordCount++;
				}
				float duration = engine.Playing[i].StopTime - engine.Playing[i].StartTime;
				m_startTime = static_cast<float>((duration / static_cast<float>(wordCount)) * static_cast<float>(MMin(wordCount, m_startAfterWord)));

				if (!engine.m_bSkipping)
				{
					const char* szRef = engine.Lines[index].GetLocalizedText().ASCIIString().GetBufPtr();
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"Unable to find word index '%d' in phoneme data (text reference '%s'), estimating event start time at %.2f seconds.", m_startAfterWord, szRef ? szRef : "Unknown", m_startTime));
				}
			}
		}
		else
		{
			m_startTime = 1.0f;
		}
	}

	if (m_startTime <= elapsed && ((m_duration <= 0.0f && m_startTime > elapsed - delta) || (m_duration > 0.0f && elapsed < m_startTime + m_duration)))
	{
		switch (m_type)
		{
		case DD_Camera:
			if (engine.m_bSkipping)
				break;
			if (!IsEventMoreRecent(this, engine.CurrentCameraEvent, currentTime))
				break;
			if (index == engine.CurrentLineIndex)
			{








				ASSERTMSG(m_index >= 0 && m_index < engine.DialogueDirections.m_cameraDirections.Length(), TErrorString("Camera direction index %d out of bounds!", m_index));
				const TCameraDirection& CD = engine.DialogueDirections.m_cameraDirections[m_index];
				if (&CD != engine.CurrentCameraDirection)
				{
					engine.CurrentCameraEvent = this;
					m_lastTimeTriggered = currentTime;
					CD.Activate(m_tag, engine);
				}
				engine.CurrentCameraFocusTag = m_tag;
				break;
			}
			break;

		case DD_Animation:
			if (engine.m_bSkipping && !engine.m_bTriggerSkipEvents)
				break;
			if (!IsEventMoreRecent(this, engine.CurrentAnimationEvent, currentTime))
				break;
			if (m_index < engine.DialogueDirections.m_animationDirections.Length())
			{
				const TAnimationDirection& AD = engine.DialogueDirections.m_animationDirections[m_index];
				if (&AD != engine.CurrentAnimationDirection)
				{
					engine.CurrentAnimationEvent = this;
					m_lastTimeTriggered = currentTime;
					AD.Activate(m_tag, engine, m_duration);
				}
			}
			else
			{
				Warning(WARNING_Design, TString((char*)"Animation direction index %d out of bounds (%d entries)!", m_index, engine.DialogueDirections.m_animationDirections.Length()));
			}
			break;

		case DD_Event:
		{
			const TEventDirection& ED = engine.DialogueDirections.m_eventDirections[m_index];
			m_lastTimeTriggered = currentTime;
			ED.Activate(m_tag, engine);
			engine.CurrentEvent = ED.m_event;
		}
		break;

		case DD_Sound:
			if (engine.m_bSkipping)
				break;
			if (!IsEventMoreRecent(this, engine.CurrentSoundEvent, currentTime))
				break;
			{
				const TSoundDirection& SD = engine.DialogueDirections.m_soundDirections[m_index];
				if (&SD != engine.CurrentSoundDirection)
				{
					engine.CurrentSoundEvent = this;
					m_lastTimeTriggered = currentTime;
					SD.Activate(m_tag, engine);
				}
			}
			break;
		}
	}
}





// Checks every event of the line and starts the ones that are due.
void TDialogueLine::TickDialogueLine(int index, float startTime, float currentTime, float delta, TDialogueEngine& engine) // FUNCTION: SHH 0x1011ecb0
{
	for (TSList<TDialogueEvent>::iterator iter = DialogueEvents.begin(); iter != DialogueEvents.end(); ++iter)
		iter.pNode->item.QueryEvent(index, startTime, currentTime, delta, engine);
}


// Plays the animation, face morphs and expression on the actor with the given tag. Unless the actor may track
// with its head during gestures, head tracking pauses meanwhile.
void TAnimationDirection::Activate(TString& tag, TDialogueEngine& engine, float duration) const // FUNCTION: SHH 0x1011ed30
{
	float boneAnimDuration = 0.0f;

	engine.CurrentAnimationDirection = const_cast<TAnimationDirection*>(this);
	engine.CurrentAnimationDirectionTag = tag;

	IObject* pObject = engine.GetActorFromTag(tag);
	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	TGMMesh* pMesh = pObject->Mesh();
	float tweenTime = (m_tweenIn > 0.0f) ? m_tweenIn : 0.2f;

	if (pMesh && pMesh->GetSkelInst() && m_animName.Length() && pCharacter)
	{
		scripting::TSequence* pSequence = pCharacter->FindSequence(*m_animName);
		if (pSequence)
		{
			boneAnimDuration = tweenTime + pSequence->GetAnimDuration();
			if (!engine.m_bSkipping || !pSequence->GetDefaultSequenceCategory().IsSet(_sqcat_idle, _sqcat_idletrans))
			{
				pCharacter->TriggerToSequence(pSequence, tweenTime, 0, false, 1.0f);
			}
		}
		else
		{
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"Animation '%s' does not exist on character '%s' [%s]", *m_animName, pCharacter->m_instanceName.ToCharPtr(), *pCharacter->m_SpeakerTag));
		}
	}

	if (duration == 0.0f)
		duration = (boneAnimDuration != 0.0f) ? boneAnimDuration : 1.0f;

	if (pCharacter)
	{
		if (!pCharacter->GetFA().ShouldHeadTrackDuringGestures())
		{
			TTargetConditionBase* pTCB = pCharacter->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
			TTC_DialogDirectorControl* pDDC = rtti_cast<TTC_DialogDirectorControl>(pTCB);
			if (pDDC)
			{
				float fBlocktime = (duration > 2.0) ? (duration - 2.0) : duration;
				pDDC->DisableForExpressiveHeadMovement(true, fBlocktime);
			}
		}

		for (int i = 0; i < 4; ++i)
		{
			const TMorphDirection& MD = m_morphs[i];
			if (MD.m_weight != 0.0f)
			{
				pCharacter->GetFA().Set(i, MD.m_frame, MD.m_tweenIn, duration, false);
			}
		}

		if (m_expression > 0)
			pCharacter->GetFA().SetExpression(*engine.Expressions[m_expression - 1].Name, duration, tweenTime);
	}
}





























































// Makes this the current camera direction. The dialogue engine moves the camera itself.
void TCameraDirection::Activate(TString& tag, TDialogueEngine& engine) const // FUNCTION: SHH 0x1011f120
{
	engine.CurrentCameraDirection = const_cast<TCameraDirection*>(this);

}


// Only records this as the current sound direction. Nothing plays it, so the direction makes no sound.
void TSoundDirection::Activate(TString& tag, TDialogueEngine& engine) const // FUNCTION: SHH 0x1011f140
{
	engine.CurrentSoundDirection = const_cast<TSoundDirection*>(this);


}
// Reads the decimal number that follows the letter at position i, and moves i past it.
float GetFloatValueFromDOFArg(const TString& DOF_args, int& i) // FUNCTION: SHH 0x1011f160
{
	++i; int startIndex = i;
	int nLength = DOF_args.Length();
	for (; i < nLength && (DOF_args[i] == '.' || IsDigit(DOF_args[i])); ++i) {}
	ASSERTMSG(i>startIndex, TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
	return DOF_args.Mid(startIndex, i - startIndex).ToFloat();
}
// Reads the whole number that follows the letter at position i, and moves i past it.
int GetSlongValueFromDOFArg(const TString& DOF_args, int& i) // FUNCTION: SHH 0x1011f2d0
{
	++i; int startIndex = i;
	int nLength = DOF_args.Length();
	for (; i < nLength && IsDigit(DOF_args[i]); ++i) {}
	ASSERTMSG(i>startIndex, TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
	return DOF_args.Mid(startIndex, i - startIndex).ToInt();
}

// Runs an event: depth of field (SHV_DOF), expression (EMO), head tracking (HEADTRACK, TRACKTARGET), or a
// trigger for the object of that name. If a value is set, it sets a dialogue condition instead.
void TEventDirection::Activate(TString& tag, TDialogueEngine& engine) const // FUNCTION: SHH 0x1011f420
{
	if (m_value == -1)
	{




		if (m_event.Left(7) == TString("SHV_DOF"))
		{
			TString DOF_args(&(*m_event)[7]);
			DOF_args.ToUpper();
			float Near = -1.0f;
			float FocusPoint = -1.0f;
			float Far = -1.0f;
			float Power = -1.0f;
			float rampTime = -1.0f;
			bool bEnabled = true;
			for (int i = 0, strLen = DOF_args.Length() - 1; i < strLen; )
			{
				ASSERTMSG(DOF_args[i] == '_', TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
				i++;
				switch (DOF_args[i])
				{
				case 'E':
				{
					ASSERTMSG(i < strLen, TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
					i++;
					bEnabled = (DOF_args[i] == 'T');
					i++;
					break;
				}
				case 'N':
				{
					Near = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				case 'F':
				{
					Far = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				case 'P':
				{
					Power = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				case 'R':
				{
					rampTime = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				case 'Z':
				{
					FocusPoint = GetFloatValueFromDOFArg(DOF_args, i);
					break;
				}
				default:
				{







					ASSERTMSG(FALSE, TString("Malformed D.O.F. trigger command in dialogue engine"));
					break;
				}
				}
			}
			static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SHVDOFHackFunction(Near, FocusPoint, Far, Power, bEnabled, rampTime, 6);
		}
		else if (m_event.Left(3) == TString("EMO"))
		{
			TArray<TString> args;
			m_event.GetDelimited(args, '_', false);
			if (args.Length() < 3)
			{
				g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid EMO event parameters: \"%s\": should be EMO_TAG_Emotion, no spaces.", *m_event));
			}
			else
			{
				ICharacter* pActorObj = rtti_cast<ICharacter>(engine.GetActorFromTag(args[1]));
				if (!pActorObj)
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid EMO event parameters: \"%s\": couldn't find an actor with that speaker tag.", *m_event));
				}
				else
				{
					float duration = (args.Length() >= 4) ? AToF(*args[3]) : 0.0f;
					float interpTime = (args.Length() >= 5) ? AToF(*args[4]) : 0.2f;
					pActorObj->GetFA().SetExpression(*args[2], duration, interpTime);
				}
			}
		}
		else if (m_event.Left(9) == TString("HEADTRACK"))
		{
			TArray<TString> args;
			m_event.GetDelimited(args, '_', false);
			if (args.Length() < 3)
			{
				g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid HEADTRACK event parameters: \"%s\": should be HEADTRACK_TAG_1 or HEADTRACK_TAG_0, no spaces.", *m_event));
			}
			else
			{
				ICharacter* pActorObj = rtti_cast<ICharacter>(engine.GetActorFromTag(args[1]));
				if (!pActorObj)
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid HEADTRACK event parameters: \"%s\": couldn't find an actor with that speaker tag.", *m_event));
				}
				else
				{
					bool bDisableHeadTrack = (AToI(*args[2]) == 0);
					TTargetConditionBase* pTCB = pActorObj->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
					TTC_DialogDirectorControl* pDDC = rtti_cast<TTC_DialogDirectorControl>(pTCB);
					if (pDDC)
						pDDC->DisableForExpressiveHeadMovement(bDisableHeadTrack, 1.0e38f);
				}
			}
		}
		else if (m_event.Left(11) == TString("TRACKTARGET"))
		{
			TArray<TString> args;
			m_event.GetDelimited(args, '_', false);
			if (args.Length() < 3)
			{
				g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid HEADTRACK event parameters: \"%s\": should be HEADTRACK_TAG_1 or HEADTRACK_TAG_0, no spaces.", *m_event));
			}
			else
			{
				ICharacter* pTalkerObj = rtti_cast<ICharacter>(engine.GetActorFromTag(args[1]));
				if (!pTalkerObj)
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid TRACKTARGET event parameters: \"%s\": couldn't find an actor with that speaker tag.", *m_event));
				}
				else
				{
					ICharacter* pTargetObj = rtti_cast<ICharacter>(engine.GetActorFromTag(args[2]));
					if (!pTargetObj)
					{
						g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"invalid TRACKTARGET event parameters: \"%s\": couldn't find an actor with that speaker tag.", *m_event));
					}
					else
					{
						TTargetConditionBase* pTCB = pTalkerObj->m_headtrackmgr.GetTargetSelector().GetConditionWithName("TTC_DialogDirectorControl");
						TTC_DialogDirectorControl* pDDC = rtti_cast<TTC_DialogDirectorControl>(pTCB);
						if (pDDC)
						{
							pDDC->TurnOn(pTargetObj);
							pDDC->DisableForExpressiveHeadMovement(false, 1.0e38f);
						}
					}
				}
			}
		}
		else
		{
			engine.ProcessEvent(*m_event);
		}
	}
	else
	{
		if (!engine.SetConditionValue(*m_event, m_value != 0))
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_ERROR, "  ", TString((char*)"Could not set condition '%s'", *m_event));
	}
}












// Describes the event direction by the name of its event, for debug output.
TString TEventDirection::Desc() // FUNCTION: SHH 0x101202c0
{
	return TString("Event Direction: %s", *m_event);
}


// Describes the sound direction by its volume, range and centering, for debug output.
TString TSoundDirection::Desc() // FUNCTION: SHH 0x10120300
{
	return TString("Sound Direction:  volume:%.2f  range:%.2f  centered:%d", m_volume, m_range, m_bCentered);
}


// Describes the camera direction by its flags, placement and lens settings, for debug output.
TString TCameraDirection::Desc() // FUNCTION: SHH 0x10120360
{
	enum { kCameraDirectionValid = 0x10 };
	return TString("Camera Direction: %4X V:%d P:(%.2f,%.2f,%.2f) R:(%.2f,%.2f,%.2f,%.2f) F:%.2f Z:%.2f D:%.2f T:(%.2f,%.2f,%.2f)", Flags, Flags & kCameraDirectionValid, Pos.x, Pos.y, Pos.z, Rot.x, Rot.y, Rot.z, Rot.w, FOV, Zoom, Dolly, TiltPanRoll.x, TiltPanRoll.y, TiltPanRoll.z);
}

// Describes the animation direction by its animation, expression, morphs and head tracking, for debug output.
TString TAnimationDirection::Desc() // FUNCTION: SHH 0x10120480
{
	return TString("Animation Direction: B:%s E:%d A:%d 1:%d 2:%d 3:%d 4:%d H:%s:%.2f", *m_animName, m_expression, m_action, m_morphs[0].m_frame, m_morphs[1].m_frame, m_morphs[2].m_frame, m_morphs[3].m_frame, *m_headTrackTag, m_headTrackTime);
}


// FUNCTION: SHH 0x10120e70 ??1TText@localization@@UAE@XZ
// FUNCTION: SHH 0x10120ea0 ??_ETText@localization@@UAEPAXI@Z

// FUNCTION: SHH 0x10120ef0 ?IsSet@?$TBitField@$0GA@@@QBE_NI@Z

// FUNCTION: SHH 0x10120f70 ??$rtti_cast@UTTC_DialogDirectorControl@@@@YAPAUTTC_DialogDirectorControl@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10120fe0 ?At@?$TArray@UTCameraDirection@@@@QAEAAUTCameraDirection@@H@Z

// FUNCTION: SHH 0x101210d0 ?At@?$TArray@UTAnimationDirection@@@@QAEAAUTAnimationDirection@@H@Z

// FUNCTION: SHH 0x101211c0 ?At@?$TArray@UTEventDirection@@@@QAEAAUTEventDirection@@H@Z

// FUNCTION: SHH 0x101212b0 ?At@?$TArray@UTSoundDirection@@@@QAEAAUTSoundDirection@@H@Z

// FUNCTION: SHH 0x101213a0 ?At@?$TArray@UTDialogueName@@@@QAEAAUTDialogueName@@H@Z

// FUNCTION: SHH 0x10121490 ?At@?$TArray@UTDialogueLine@@@@QAEAAUTDialogueLine@@H@Z

// FUNCTION: SHH 0x10121580 ?At@?$TArray@UTDialoguePlaying@@@@QAEAAUTDialoguePlaying@@H@Z

