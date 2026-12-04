#include "DialogueEngine.h"
#include "TTargetConditionBase.h"
#include "../GScriptCore/Scripting.h"
#include "StdDynArray.hpp"
#include "Slayer/standard/StdBitField.h"
#include "StdMem_Helper.h"
// include: c:\slayer\PC
#include "GO.h"





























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



bool TDialogueEvent::IsEventMoreRecent(const TDialogueEvent* newEvent, const TDialogueEvent* oldEvent, float currentTime) // FUNCTION: SHH 0x1011e280
{
	if (!newEvent)
		return false;
	if (!oldEvent)
		return true;
	float elapsed = currentTime - oldEvent->m_lastTimeTriggered;
	return elapsed > 0.0 || (elapsed == 0.0 && newEvent->m_count > oldEvent->m_count);
}


// void TDialogueEvent::QueryEvent(int index, float startTime, float currentTime, float delta, TDialogueEngine& engine) // STUB: SHH 0x1011e300 // Needs the event dispatch and activation logic.
// {





// 	// statement


// 	// statement
// 	// statement


// 	// statement

// 	// statement
// 	// statement
// 	// statement

// 	// statement

// 	// statement
// 	// statement
// 	// statement



// 	// statement





// 	// statement



// 	// statement
// 	// statement
// 	// statement
// 	// statement
// 	// statement
// 	// statement

// 	// statement
// 	// statement

// 	// statement

// 	// statement
// 	// statement





// 	// statement


// 	// statement



// 	// statement

// 	// statement


// 	// statement


// 	// statement
// 	// statement
// 	// statement



// 	// statement

// 	// statement






// 	// statement

// 	// statement


// 	// statement

// 	// statement
// 	// statement



// 	// statement



// 	// statement





// 	// statement

// 	// statement
// 	// statement




// 	// statement

// 	// statement


// 	// statement
// 	// statement



// 	// statement







// }



void TDialogueLine::TickDialogueLine(int index, float startTime, float currentTime, float delta, TDialogueEngine& engine) // FUNCTION: SHH 0x1011ecb0
{
	for (TSList<TDialogueEvent>::iterator iter = DialogueEvents.begin(); iter != DialogueEvents.end(); ++iter)
		iter.pNode->item.QueryEvent(index, startTime, currentTime, delta, engine);
}




// void TAnimationDirection::Activate(TString& tag, TDialogueEngine& engine, float duration) const // STUB: SHH 0x1011ed30 // Needs to recover actor lookup and animation blending.
// {


// 	// statement
// 	// statement


// 	// statement
// 	// statement
// 	// statement
// 	// statement

// 	// statement

// 	// statement


// 	// statement
















// 	// statement
// 	// statement





// 	// statement
// 	// statement

// 	// statement

// 	// statement








// 	// statement
// 	// statement







// 	// statement




// 	// statement

// 	// statement
// 	// statement
// 	// statement

// 	// statement
// 	// statement




// 	// statement


// 	// statement
// 	// statement


// 	// statement
// 	// statement
























// }



void TCameraDirection::Activate(TString& tag, TDialogueEngine& engine) const // FUNCTION: SHH 0x1011f120
{
	engine.CurrentCameraDirection = const_cast<TCameraDirection*>(this);


}



void TSoundDirection::Activate(TString& tag, TDialogueEngine& engine) const // FUNCTION: SHH 0x1011f140
{
	engine.CurrentSoundDirection = const_cast<TSoundDirection*>(this);


}

float GetFloatValueFromDOFArg(const TString& DOF_args, int& i) // FUNCTION: SHH 0x1011f160
{
	++i; int startIndex = i;
	int nLength = DOF_args.Length();
	for (; i < nLength && (DOF_args[i] == '.' || IsDigit(DOF_args[i])); ++i) {}
	ASSERTMSG(i>startIndex, TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
	return DOF_args.Mid(startIndex, i - startIndex).ToFloat();
}

int GetSlongValueFromDOFArg(const TString& DOF_args, int& i) // FUNCTION: SHH 0x1011f2d0
{
	++i; int startIndex = i;
	int nLength = DOF_args.Length();
	for (; i < nLength && IsDigit(DOF_args[i]); ++i) {}
	ASSERTMSG(i>startIndex, TErrorString("Malformed D.O.F. trigger command in dialogue engine"));
	return DOF_args.Mid(startIndex, i - startIndex).ToInt();
}



// void TEventDirection::Activate(TString& tag, TDialogueEngine& engine) const // STUB: SHH 0x1011f420 // Needs event command dispatch.
// {
// 	// statement





// 	// statement

// 	// statement
// 	// statement






// 	// statement

// 	// statement

// 	// statement



// 	// statement

// 	// statement
// 	// statement
// 	// statement










// 	// statement
// 	// statement



// 	// statement
// 	// statement



// 	// statement
// 	// statement



// 	// statement
// 	// statement



// 	// statement
// 	// statement



// 	// statement




// 	// statement
// 	// statement
// 	// statement

// 	// statement
// 	// statement

// 	// statement

// 	// statement



// 	// statement
// 	// statement

// 	// statement



// 	// statement
// 	// statement

// 	// statement


// 	// statement
// 	// statement

// 	// statement
// 	// statement

// 	// statement

// 	// statement



// 	// statement
// 	// statement

// 	// statement




// 	// statement


// 	// statement
// 	// statement
// 	// statement

// 	// statement



// 	// statement
// 	// statement

// 	// statement
// 	// statement

// 	// statement

// 	// statement



// 	// statement
// 	// statement



// 	// statement

// 	// statement
// 	// statement

// 	// statement




// 	// statement
// 	// statement
// 	// statement

// 	// statement
// 	// statement




// 	// statement


// 	// statement




// 	// statement

// 	// statement




// }



TString TEventDirection::Desc() // FUNCTION: SHH 0x101202c0
{
	return TString("Event Direction: %s", *m_event);
}



TString TSoundDirection::Desc() // FUNCTION: SHH 0x10120300
{
	return TString("Sound Direction:  volume:%.2f  range:%.2f  centered:%d", m_volume, m_range, m_bCentered);
}



TString TCameraDirection::Desc() // FUNCTION: SHH 0x10120360
{
	enum { kCameraDirectionValid = 0x10 };
	return TString("Camera Direction: %4X V:%d P:(%.2f,%.2f,%.2f) R:(%.2f,%.2f,%.2f,%.2f) F:%.2f Z:%.2f D:%.2f T:(%.2f,%.2f,%.2f)", Flags, Flags & kCameraDirectionValid, Pos.x, Pos.y, Pos.z, Rot.x, Rot.y, Rot.z, Rot.w, FOV, Zoom, Dolly, TiltPanRoll.x, TiltPanRoll.y, TiltPanRoll.z);
}


TString TAnimationDirection::Desc() // FUNCTION: SHH 0x10120480
{
	return TString("Animation Direction: B:%s E:%d A:%d 1:%d 2:%d 3:%d 4:%d H:%s:%.2f", *m_animName, m_expression, m_action, m_morphs[0].m_frame, m_morphs[1].m_frame, m_morphs[2].m_frame, m_morphs[3].m_frame, *m_headTrackTag, m_headTrackTime);
}


// STUB: SHH 0x10120e70 ??1TText@localization@@UAE@XZ // Needs the retail caller that emits the inline destructor.
// STUB: SHH 0x10120ea0 ??_ETText@localization@@UAEPAXI@Z // Needs the retail caller that emits the TText vtable.

// FUNCTION: SHH 0x10120ef0 ?IsSet@?$TBitField@$0GA@@@QBE_NI@Z
template bool TBitField<96>::IsSet(unsigned int)const ;
// FUNCTION: SHH 0x10120f70 ??$rtti_cast@UTTC_DialogDirectorControl@@@@YAPAUTTC_DialogDirectorControl@@PAUTRTTI@@@Z
template TTC_DialogDirectorControl* rtti_cast<TTC_DialogDirectorControl>(TRTTI*);
// FUNCTION: SHH 0x10120fe0 ?At@?$TArray@UTCameraDirection@@@@QAEAAUTCameraDirection@@H@Z
template TCameraDirection& TArray<TCameraDirection>::At(int);
// FUNCTION: SHH 0x101210d0 ?At@?$TArray@UTAnimationDirection@@@@QAEAAUTAnimationDirection@@H@Z
template TAnimationDirection& TArray<TAnimationDirection>::At(int);
// FUNCTION: SHH 0x101211c0 ?At@?$TArray@UTEventDirection@@@@QAEAAUTEventDirection@@H@Z
template TEventDirection& TArray<TEventDirection>::At(int);
// FUNCTION: SHH 0x101212b0 ?At@?$TArray@UTSoundDirection@@@@QAEAAUTSoundDirection@@H@Z
template TSoundDirection& TArray<TSoundDirection>::At(int);
// FUNCTION: SHH 0x101213a0 ?At@?$TArray@UTDialogueName@@@@QAEAAUTDialogueName@@H@Z
template TDialogueName& TArray<TDialogueName>::At(int);
// FUNCTION: SHH 0x10121490 ?At@?$TArray@UTDialogueLine@@@@QAEAAUTDialogueLine@@H@Z
template TDialogueLine& TArray<TDialogueLine>::At(int);
// FUNCTION: SHH 0x10121580 ?At@?$TArray@UTDialoguePlaying@@@@QAEAAUTDialoguePlaying@@H@Z
template TDialoguePlaying& TArray<TDialoguePlaying>::At(int);
