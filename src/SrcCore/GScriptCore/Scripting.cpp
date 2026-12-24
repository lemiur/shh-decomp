#include "Scripting.h"
#include "StdDynArray.hpp"
#include "StdMathTrig.h"
#include "Style.h"
#include "../GMesh/GMAnimMeshAHO.h"
#include <algorithm>
#include "SceneBoneAnimAPI.h"
#include "ScriptCharacter.h"
#include "ICharacter.h"
#include "CharEventManager.h"
#include "ICameraAnim.h"
#include "../GCore/GObjects/TPoseBlendViewMapper.h"
namespace scripting { TSequence* TSequence::m_sequenceList; }
// Adds a path that the animated camera may choose. Does nothing if the camera animation is not valid.
void TAnimatedCameraPotentialPathSet::AddPotentialPath(const TAnimatedCameraPotentialPath& potentialPath) // FUNCTION: SHH 0x111a50d0
{
	if (m_animCamHandle == -1)
	{
		Warning(WARNING_Scripting, "Attempting to use an invalid camera handle.");
		return;
	}


	ASSERTMSG(m_numPotentialPaths < MAX_POTENTIAL_PATHS-1, "Scripting Error: Too many potential paths for the anim cam to choose from.  Rethink what you are doing.");
	m_potentialPaths[m_numPotentialPaths] = potentialPath;
	m_potentialPaths[m_numPotentialPaths].m_origIndexInPotentialPathSet = m_numPotentialPaths;
	int numPaths = static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->GetNumPaths(m_animCamHandle);
	if (potentialPath.m_pathNdx >= numPaths)
	{
		Warning(WARNING_Scripting, TString("You are adding an out-of-range path to the pathset.  Your animation only contains %d paths.", numPaths));
	}
	++m_numPotentialPaths;
}
#include "ScriptTimer.h"
#include "../GCore/GObjects/GameCharState.h"


namespace scripting
{
// GLOBAL: SHH 0x11eb36a0
TSequence** TSequenceTable::m_table;
// GLOBAL: SHH 0x11eb36a4
int TSequenceTable::m_numSequences = 0;
// GLOBAL: SHH 0x11eb36a8
bool TSequenceTable::m_initted = false;

// Builds the table of all sequences, numbers them and initializes each one. Only the first call counts.
void TSequenceTable::Init() // FUNCTION: SHH 0x111a52e0
{
	if (m_initted)
		return;
	m_initted = true;
	int n = 0;

	for (TSequence* seq = TSequence::GetSequenceList(); seq; seq = seq->GetNext())
		++n;

	m_numSequences = n;
	m_table = new TSequence*[m_numSequences];

	n = 0;
	for (TSequence* seq = TSequence::GetSequenceList(); seq; seq = seq->GetNext())
	{
		seq->m_seqIndex = static_cast<short>(n);
		m_table[n] = seq;
		++n;
		seq->Init();
	}
}
void TSequenceTable::Cleanup() // FUNCTION: SHH 0x111a53d0
{
	for (TSequence* seq = TSequence::GetSequenceList(); seq; seq = seq->GetNext())
	{
		seq->Cleanup(false);
	}
}



// Stores the current frame, cut to a whole number, as the previous one. All callers set the new frame first, so
// the two never differ by a whole frame.
void TAnimFrameManager::UpdatePrevFrame() // FUNCTION: SHH 0x111a5400
{
	m_prevFrame = static_cast<int>(m_currentFrame);
}
// Starts playback at currentFrame and blends in over tweenLength seconds. The blend-out is in ticks.
void TAnimFrameManager::Enter(int endFrame, float duration, float tweenLength, int defaultTweenOutLength, int currentFrame, float tweenAnimSpeed, bool looping, float speed) // FUNCTION: SHH 0x111a5420 // Retail evaluates the tween-out division left operand first; every MathMax argument spelling tried evaluates m_tps first, and a named local takes the wrong slot.
{



	m_endFrame = endFrame;
	m_endTime = TTickTime::TicksToTime(m_endFrame);

	m_currentFrame = static_cast<float>(MMin(MMax(currentFrame, 0), endFrame));
	UpdatePrevFrame();
	m_duration = duration;
	m_currentTime = TTickTime::TicksToTime(static_cast<int>(m_currentFrame));

	m_tweenLength = tweenLength;
	m_tween = 0.0f;
	m_tweenAnimSpeed = tweenAnimSpeed;
	m_defaultTweenOutLength = MathMax(0.0001f, TTickTime::TicksToTime(defaultTweenOutLength));
	m_tweenOutLength = 0.0f;
	m_tweenOut = 0.0f;
	m_speed = speed;
	m_bLooping = looping;
	m_totalElapsed = 0.0f;
	m_lastFrameEvent = -1;
}

// Moves time on, up to the next event frame or the end. Returns true there and leaves the rest in elapsed.
bool TAnimFrameManager::Tick(float& elapsed, bool& looped, float speed, int nextEventFrame) // FUNCTION: SHH 0x111a55c0
{
	float scaledElapsed = elapsed * speed;
	float deltaTime = scaledElapsed;
	// The original keeps scaledElapsed alongside deltaTime and never reads it again (R36).
	ASSERT(m_currentTime >= 0.0f);







	float deltaTween = 0.0f;
	bool bEventReached = false;
	if (IsTweeningOut())
	{
		if (m_tweenOut + elapsed < m_tweenOutLength)
		{
			deltaTween = elapsed;
			deltaTime *= m_tweenAnimSpeed;
		}
		else
		{
			deltaTween = m_tweenOutLength - m_tweenOut;
			deltaTime -= deltaTween;
			deltaTime += m_tweenAnimSpeed * deltaTween;
		}

		ASSERT(deltaTween >= 0.0f);
	}
	else if (IsTweening())
	{






















		if (m_tween + elapsed < m_tweenLength)
		{
			deltaTween = elapsed;
			deltaTime *= m_tweenAnimSpeed;
		}
		else
		{
			deltaTween = m_tweenLength - m_tween;
			deltaTime -= deltaTween;
			deltaTime += m_tweenAnimSpeed * deltaTween;
		}

		ASSERT(deltaTween >= 0.0f);
	}

	float tweenLeft = (m_tweenLength - m_tween) * m_tweenAnimSpeed;
	float tweenOutLeft = (m_tweenOutLength - m_tweenOut) * m_tweenAnimSpeed;







	if (deltaTime <= 0.0f)
	{
		if (IsTweeningOut())
			m_tweenOut += elapsed;
		else if (IsTweening())
		{
			m_tween += elapsed;
			if (m_tween > m_tweenLength)
				m_tweenLength = 0.0f;
		}
		looped = false;
		elapsed = 0.0f;
		return false;
	}








	float nextTime = m_currentTime + deltaTime;






	float frameEventTime = MClamp(TTickTime::TicksToTime(nextEventFrame), 0.00001f, m_endTime - 0.00001f);

	float elapsedToEvent = -1.0f;

	looped = nextTime >= m_endTime;


	if (looped && !IsLooping())
		nextTime = m_endTime;




	while (nextTime > m_endTime)
		nextTime -= m_duration;


	if (!looped)
	{
		if (m_currentTime >= m_endTime)
			looped = false;

		if (frameEventTime > m_currentTime && frameEventTime <= nextTime)
			elapsedToEvent = frameEventTime - m_currentTime;
	}
	else
	{
		if (m_currentTime >= m_endTime)
			looped = false;

		if (frameEventTime > m_currentTime)
		{
			looped = false;
			elapsedToEvent = frameEventTime - m_currentTime;
		}
		else if (looped)
		{
			frameEventTime = m_endTime;
			elapsedToEvent = frameEventTime - m_currentTime;
		}
		else if (IsLooping() && frameEventTime >= 0.0f && frameEventTime <= nextTime)
		{
			elapsedToEvent = m_endTime - m_currentTime + frameEventTime;
		}
	}

	if (elapsedToEvent > 0.0f)
	{







		if (IsTweeningOut())
		{


			ASSERT(speed != 0.0f);
			if (elapsedToEvent / speed > tweenOutLeft)
			{
				elapsedToEvent -= tweenOutLeft;
				elapsedToEvent += deltaTween;
				m_tweenOut = m_tweenOutLength + 1.0f;
			}
			else
			{



				ASSERT(speed != 0.0f);
				ASSERT(m_tweenAnimSpeed != 0.0f);
				elapsedToEvent /= m_tweenAnimSpeed;
				m_tweenOut += elapsedToEvent / speed;

				ASSERT(m_tweenOut <= m_tweenOutLength);
			}
		}
		else if (IsTweening())
		{



			ASSERT(speed != 0.0f);
			if (elapsedToEvent / speed > tweenLeft)
			{
				elapsedToEvent -= tweenLeft;
				elapsedToEvent += deltaTween;
				m_tweenLength = 0.0f;
			}
			else
			{



				ASSERT(speed != 0.0f);
				ASSERT(m_tweenAnimSpeed != 0.0f);
				elapsedToEvent /= m_tweenAnimSpeed;
				m_tween += elapsedToEvent / speed;

				ASSERT(m_tween <= m_tweenLength);
			}
		}



		ASSERT(speed != 0.0f);
		float usedElapsed = elapsedToEvent / speed;
		m_totalElapsed += usedElapsed;
		elapsed -= usedElapsed;
		bEventReached = true;
		m_currentTime = frameEventTime;
	}
	else
	{
		m_currentTime = nextTime;
		if (IsTweeningOut())
			m_tweenOut += elapsed;
		else if (IsTweening())
		{
			m_tween += elapsed;
			if (m_tween >= m_tweenLength)
				m_tweenLength = 0.0f;
		}
		m_totalElapsed += elapsed;
		elapsed = 0.0f;
	}









	ASSERT(m_currentTime <= m_endTime);

	m_currentFrame = m_currentTime * static_cast<float>(TTickTime::m_tps);





























































































	ASSERT(m_currentTime >= 0.0f);

	UpdatePrevFrame();

	return bEventReached;
}
// Jumps to a time in seconds, without running any events in between.
void TAnimFrameManager::UpdateTime(float time) // FUNCTION: SHH 0x111a6200
{
	m_currentTime = time;
	m_currentFrame = m_currentTime * static_cast<float>(TTickTime::m_tps);
	UpdatePrevFrame();
}

// Copies the position, the blends and the speed of another sequence, but not its length or looping.
void TAnimFrameManager::CloneExecutionState(const TAnimFrameManager& fm) // FUNCTION: SHH 0x111a6250
{
	m_currentTime = fm.m_currentTime;
	m_currentFrame = fm.m_currentFrame;
	m_prevFrame = fm.m_prevFrame;
	m_tween = fm.m_tween;
	m_tweenLength = fm.m_tweenLength;
	m_tweenOut = fm.m_tweenOut;
	m_tweenOutLength = fm.m_tweenOutLength;
	m_tweenAnimSpeed = fm.m_tweenAnimSpeed;
	m_speed = fm.m_speed;
}




// Returns the index of the frame range that is playing at this time in seconds, or -1. A sequence plays its
// frame ranges one after the other, each with its own part of the animation, and short links in between.
int TSequence::GetEventBlockAtTime(float seqTime) const // FUNCTION: SHH 0x111a62d0
{
	int i = 0;
	for (const TSequenceEvent<TFrameRangeCondition>* e = m_frameEvents.Begin(); e != m_frameEvents.End(); ++e, ++i)
	{
		if (seqTime >= e->m_condition.m_seqStart && seqTime <= e->m_condition.m_seqEnd)
		{
			return i;
			break; // Retail retains this break after the return.
		}
	}
	return -1;
}
// Same as above, for a frame of the sequence. On the last frame of a range, returns that range.
int TSequence::GetEventBlockAtFrame(int seqFrame) const // FUNCTION: SHH 0x111a6360
{
	int i = 0;
	for (const TSequenceEvent<TFrameRangeCondition>* e = m_frameEvents.Begin(); e != m_frameEvents.End(); ++e, ++i)
	{
		if (seqFrame >= e->m_condition.m_seqStartFrame && seqFrame <= e->m_condition.m_seqEndFrame)
		{
			return i;
			break; // Retail retains this break after the return.
		}
	}
	return -1;
}
// Converts a time in the sequence to a time in the animation. Returns -1 outside all frame ranges.
float TSequence::GetRemappedAnimationTime(float seqTime) const // FUNCTION: SHH 0x111a63e0 // Verify the frame-range accessor expansions.
{

	int eventBlock = GetEventBlockAtTime(seqTime);

	if (eventBlock == -1)
		return -1.0f;


	if (m_frameEvents[eventBlock].m_condition.IsMiniTween())
	{
		return m_frameEvents[eventBlock].m_condition.m_animEnd;
	}


	float timeElapsed = seqTime - m_frameEvents[eventBlock].m_condition.m_seqStart;
	return m_frameEvents[eventBlock].m_condition.m_animStart + m_frameEvents[eventBlock].m_condition.m_animSpeed * timeElapsed;

}

// Converts a frame of the sequence to a frame of the animation. Returns -1 outside all frame ranges.
float TSequence::GetRemappedAnimationFrame(float seqFrame) const // FUNCTION: SHH 0x111a64c0 // Verify the frame-range accessor expansions.
{


	int eventBlock = GetEventBlockAtFrame(static_cast<int>(seqFrame));

	if (eventBlock == -1)
		return -1.0f;


	if (m_frameEvents[eventBlock].m_condition.IsMiniTween())
	{
		return m_frameEvents[eventBlock].m_condition.m_animEndFrame;
	}


	float frameElapsed = seqFrame - m_frameEvents[eventBlock].m_condition.m_seqStartFrame;
	return m_frameEvents[eventBlock].m_condition.m_animStartFrame + m_frameEvents[eventBlock].m_condition.m_animSpeed * frameElapsed;

}

// Returns how far a link has blended to the next frame range, from 0 to 1, or -1 outside such a link.
float TSequence::GetMiniTweenWeight(float seqFrame) const // FUNCTION: SHH 0x111a65b0 // Verify the frame accessor expansions and floating-point temporaries.
{

	int eventBlock = GetEventBlockAtFrame(static_cast<int>(seqFrame));

	if (eventBlock == -1)
		return -1.0f;


	if (m_frameEvents[eventBlock].m_condition.IsMiniTween())
	{
		float elapsed = seqFrame - m_frameEvents[eventBlock].m_condition.m_seqStartFrame;
		return elapsed / m_frameEvents[eventBlock].m_condition.m_durationFrame;
	}

	return -1.0f;

}

// Adds the sequence to the list of all sequences. The constructor of a script sequence then sets the name, and
// its Init() the animation. seqIndex is the script's own variable, which later receives the index of the
// sequence.
TSequence::TSequence(short& seqIndex, const TTypeInfoPrim& ownerType) // FUNCTION: SHH 0x111a6670
	: m_bExcluded(false), m_pPoseViewMap(0), m_bGeneratePoseMap(false), m_pPoseViewSightBoneName(0),
	m_name(0), m_animName(0), m_speed(1.0f), m_startFrame(0), m_endFrame(-1), m_boneGroup(0),
	m_minFrame(-1), m_maxFrame(0), m_style(0), m_styleData(0), m_eventsInitialized(false),
	m_animDuration(0.0f), m_seqIndex(seqIndex), m_ownerType(ownerType), m_nextJumpDur(1),
	m_lengthModBegin(-999), m_lengthModEnd(-999), m_lengthModMin(-999), m_slot(0)
{
	m_stylePoseCounts[0] = 2;
	m_stylePoseCounts[1] = 2;
	m_stylePoseCounts[2] = 2;
	m_stylePoseCounts[3] = 2;

	m_next = m_sequenceList;
	m_sequenceList = this;
}
// Sets up a frame manager to play this sequence from tick skipTicks, blending in over tweenTicks.
void TSequence::Trans(TAnimFrameManager& frameManager, int tweenTicks, int skipTicks, int defaultTweenOutLength, float tweenAnimSpeed) // FUNCTION: SHH 0x111a6880
{
	ASSERT(m_frameEvents.Length() > 0);

	int ticks = m_sequenceTicks;
	float duration = TTickTime::TicksToTime(ticks);

	frameManager.Enter(ticks, duration, TTickTime::TicksToTime(tweenTicks), defaultTweenOutLength, skipTicks, tweenAnimSpeed, IsLoopingByDefault(), GetDefaultSpeed());
}
template <class T> struct TSortEvents {
	bool operator()(const T& a, const T& b) const { return a.m_condition.m_animStartFrame < b.m_condition.m_animStartFrame; }
};
void TSequence::SortEvents() { // FUNCTION: SHH 0x111a6970 // Verify the VC8 sort and frame-range comparator.
	std::sort(m_frameEvents.Begin(), m_frameEvents.End(), TSortEvents<TSequenceEvent<TFrameRangeCondition> >());
}

// Asserts that the sequence has a frame list and is longer than 0.
void TSequence::Validate() // FUNCTION: SHH 0x111a6a20
{



	ASSERTMSG(m_frameEvents.Length() > 0, TString("Sequence %s has no frame list!  Sequences must contain a frame list.", m_name));


	ASSERTMSG(GetSequenceDuration() > 0.0f, TString("Sequence %s is of length 0.  This assertion is here to see if this is ever necessary.", m_name));



}


















































































// Finds the frame range that is playing at the given time and puts the next whole frame after it in nextFrame.
// Returns the index of the range, or -1. Exactly at the end of the sequence, both are 0, because it starts
// again there. bLooping is ignored.
template <class T>
inline int FindNextEventTime(int& nextFrame, const TArray<T>& events, float time, bool bLooping)
{
	ASSERT(events.Length() > 0);
	if (time == events[events.Length() - 1].m_condition.m_seqEnd)
	{
		nextFrame = 0;
		return 0;
	}
	int foundIndex = -1;
	for (int i = 0; i < events.Length(); ++i)
	{
		if (time >= events[i].m_condition.m_seqStart && time < events[i].m_condition.m_seqEnd)
		{
			foundIndex = i;
			break;
		}
	}
	if (foundIndex < 0)
		return foundIndex;
	for (int f = events.At(foundIndex).m_condition.m_seqEndFrame; f >= events[foundIndex].m_condition.m_seqStartFrame; --f)
	{
		if (TTickTime::TicksToTime(f) > time)
			nextFrame = f;
		else
			break;
	}
	return foundIndex;
}


























































































































































// Gives a sequence without a frame list a single range that covers the whole animation.
void TSequence::InitDefaultEvents() // FUNCTION: SHH 0x111a6be0 // Verify the default frame range construction and argument copy.
{
	if (m_frameEvents.Length() == 0)
	{
		int currentframe = 0;
		TFrameRangeCondition cond(0, -1, -1);

		AddEvent(currentframe, cond, 0);
	}
}

// Frees the style data, unless it is on the global heap, and allows the events to be set up again. With Force,
// all locks on its animations are removed, not only one.
void TSequence::Cleanup(bool Force) // FUNCTION: SHH 0x111a6c50 // Verify the style teardown against the retail heap guard.
{
	m_eventsInitialized = false;
	if (!Mem_DataIsInGlobalHeap(m_styleData))
	{
		if (Force)
			m_styleData->FreeAnimations(Force);
		delete m_styleData;
		m_styleData = 0;
	}
}
// Does nothing.
void TSequence::InitFrameList() // FUNCTION: SHH 0x111a6ce0
{
}



// Lets the character's event managers run the events of every frame from startFrame to endFrame, in the slot
// that is being updated.
void TSequence::RunCharEventManagers(TScriptCharacter* c, int startFrame, int endFrame) // FUNCTION: SHH 0x111a6cf0
{
	ASSERT(c->GetCurrentlyEvaluatingSlot() >= 0 && c->GetCurrentlyEvaluatingSlot() < TScriptCharacter::MaxSequences);

	for (int frame = startFrame; frame <= endFrame; ++frame)
	{
		for (int i = 0; i < c->GetOwner()->m_eventManagers.Length(); ++i)
			c->GetOwner()->m_eventManagers[i]->ExecuteFrame(frame, c->GetCurrentlyEvaluatingSlot());
	}

}

// Plays the sequence and runs the events it passes. Stops as soon as another sequence starts in the slot.
void TSequence::Tick(TScriptCharacter* c, int sequenceSlot, TAnimFrameManager& frameManager, float& elapsed) // FUNCTION: SHH 0x111a6dc0
{
	if (GetSequenceDuration() <= 0.0)
		elapsed = 0.0f;

	if (elapsed <= 0.0)
		return;

	const float deltaTime = elapsed;

	TScriptCharacter::ClearTransed();

	float tickStartFrame = frameManager.GetFrame();

	while (elapsed > 0.0)
	{
		if (TScriptCharacter::HasTransed(sequenceSlot))
		{



			return;
		}






		float speed = frameManager.GetSpeed();
		ASSERTMSG(speed >= 0.f, TString("Negative speed unsupported in sequences."));

		int nextFrameEvent = -1;



		int nextFrameEventIndex = -1;
		int nextEventBlock = -1;







		if (nextFrameEventIndex < 0)
			nextFrameEventIndex = FindNextEventTime(nextFrameEvent, m_frameEvents, frameManager.GetTime(), false);

		bool looped = false;

		float preStepElapsed = elapsed;
		bool eventExecuted = frameManager.Tick(elapsed, looped, speed, nextFrameEvent);


		ScriptTimer::UpdateElapsed(TTickTime::m_tickTime / frameManager.GetSpeed());

		if (looped)
		{
			ASSERT(eventExecuted);

			c->GetOwner()->InformLoopedSequence(this);
			OnEvent(c, TAnimEventCondition::AnimEnd);

			if (TScriptCharacter::HasTransed(sequenceSlot))
			{



				return;
			}

			if (sequenceSlot > 0 && !IsDefaultSequenceCategory(_sqcat_looped))
			{
				ASSERT(frameManager.GetDefaultTweenOutLength() > 0.0f);

				OnEvent(c, TAnimEventCondition::Exit);
				frameManager.SetTweenOutLength(frameManager.GetDefaultTweenOutLength());
			}
		}
		else if (eventExecuted)
		{
			if (nextFrameEventIndex >= 0 && frameManager.GetLastFrameEvent() != nextFrameEvent)
			{
				RunFrameEvents(nextFrameEvent, nextFrameEventIndex, sequenceSlot, c);
				TSequence* pNewSeq = c->GetOwner()->pState->GetCurrentSequence();
				if (pNewSeq != this)
				{
					nextFrameEventIndex = FindNextEventTime(nextFrameEvent, pNewSeq->m_frameEvents, 0.0f, false);
					pNewSeq->RunFrameEvents(nextFrameEvent, nextFrameEventIndex, sequenceSlot, c);
				}



				RunSpecialEvents(nextFrameEvent, nextFrameEventIndex, sequenceSlot, c);

				frameManager.SetLastFrameEvent(nextFrameEvent);
			}
		}

		if (!eventExecuted || frameManager.IsDoneTweeningOut())
			break;
	}

	ScriptTimer::UpdateElapsed(deltaTime - elapsed);

	RunCharEventManagers(c, static_cast<int>(tickStartFrame), static_cast<int>(frameManager.GetFrame()));
	InternalTick(c, deltaTime);
}

// Like Tick(), but for the sequence editor: the script code of the sequence itself is not run.
void TSequence::SequenceEditorTick(TScriptCharacter* c, int sequenceSlot, TAnimFrameManager& frameManager, float& elapsed) // FUNCTION: SHH 0x111a7340
{
	if (GetSequenceDuration() <= 0.0)
		elapsed = 0.0f;

	frameManager.SetLooping(m_bLooping);

	const float deltaTime = elapsed;

	TScriptCharacter::ClearTransed();

	float tickStartFrame = frameManager.GetFrame();

	float continuationCondiditon = elapsed;
	while (continuationCondiditon * elapsed > 0.0)
	{
		if (TScriptCharacter::HasTransed(sequenceSlot))
		{
			return;
		}


		float speed = frameManager.GetSpeed();
		ASSERTMSG(speed >= 0.f, TString("Negative speed unsupported in sequences."));

		bool looped = false;

		int nextFrameEvent = -1;
		float preStepElapsed = elapsed;
		bool eventExecuted = frameManager.Tick(elapsed, looped, speed, nextFrameEvent);


		ScriptTimer::UpdateElapsed(TTickTime::m_tickTime / frameManager.GetSpeed());

		if (looped)
		{
			ASSERT(eventExecuted);

			c->GetOwner()->InformLoopedSequence(this);

			if (TScriptCharacter::HasTransed(sequenceSlot))
			{
				return;
			}

			if (sequenceSlot > 0 && !IsDefaultSequenceCategory(_sqcat_looped))
			{
				ASSERT(frameManager.GetDefaultTweenOutLength() > 0.0f);
				frameManager.SetTweenOutLength(frameManager.GetDefaultTweenOutLength());
			}
		}


		if (!eventExecuted || frameManager.IsDoneTweeningOut())
			break;
	}

	ScriptTimer::UpdateElapsed(deltaTime - elapsed);

	RunCharEventManagers(c, static_cast<int>(tickStartFrame), static_cast<int>(frameManager.GetFrame()));
}

// Returns the first frame range that shows this animation frame, also when it plays backwards, or -1.
int TSequence::GetEventBlockAtAnimFrame(int animFrame) const // FUNCTION: SHH 0x111a7710
{
	int i = 0;
	for (const TSequenceEvent<TFrameRangeCondition>* e = m_frameEvents.Begin(); e != m_frameEvents.End(); ++e, ++i)
	{
		if (e->m_condition.m_animStartFrame <= e->m_condition.m_animEndFrame)
		{
			if (animFrame >= e->m_condition.m_animStartFrame && animFrame <= e->m_condition.m_animEndFrame)
			{
				return i;
				break; // Retail retains this break after the return.
			}
		}
		else
		{
			if (animFrame <= e->m_condition.m_animStartFrame && animFrame >= e->m_condition.m_animEndFrame)
			{
				return i;
				break; // Retail retains this break after the return.
			}
		}
	}

	return -1;
}
// Same as above, for a time in the animation in seconds.
int TSequence::GetEventBlockAtAnimTime(float animTime) const // FUNCTION: SHH 0x111a77c0
{
	int i = 0;
	for (const TSequenceEvent<TFrameRangeCondition>* e = m_frameEvents.Begin(); e != m_frameEvents.End(); ++e, ++i)
	{
		if (e->m_condition.m_animStart <= e->m_condition.m_animEnd)
		{
			if (animTime >= e->m_condition.m_animStart && animTime <= e->m_condition.m_animEnd)
			{
				return i;
				break; // Retail retains this break after the return.
			}
		}
		else
		{
			if (animTime <= e->m_condition.m_animStart && animTime >= e->m_condition.m_animEnd)
			{
				return i;
				break; // Retail retains this break after the return.
			}
		}
	}

	return -1;
}

// Starts the blend if this frame begins a link to another part of the animation. Also changes the speed at the
// start of the section with a variable length, and back at its end.
void TSequence::RunSpecialEvents(int frame, int frameEventIndex, int sequenceSlot, TScriptCharacter* c) // FUNCTION: SHH 0x111a78a0
{
	if (frame >= 0 && m_slot == sequenceSlot)
	{
		if (frameEventIndex + 1 < m_frameEvents.Length() && m_frameEvents[frameEventIndex + 1].m_condition.IsMiniTween() && frame == m_frameEvents[frameEventIndex + 1].m_condition.m_seqStartFrame)
		{



			PrepareMesh(c->GetOwner()->m_pMesh, sequenceSlot, m_frameEvents[frameEventIndex + 1].m_condition.m_durationFrame, m_frameEvents[frameEventIndex + 1].m_condition.m_animStartFrame, GetMinAnimFrame(), GetMaxAnimFrame(), IsLoopingByDefault(), c->GetRemappedSequence(GetSeqIndex()));
		}












		if (frame >= GetLengthModBegin() && frame < GetLengthModEnd())
			c->Anim_SetSpeed(c->GetLengthModSpeed(), sequenceSlot);
		else if (frame == GetLengthModEnd())
			c->Anim_SetSpeed(m_speed, sequenceSlot);
	}

}







// Runs the script code of a frame range and of all ranges that start on this frame. Links have no code.
// frameEventIndex then points to the last of these ranges. Does nothing if the sequence was last started in
// another slot.
void TSequence::RunFrameEvents(int frame, int& frameEventIndex, int sequenceSlot, TScriptCharacter* c) // FUNCTION: SHH 0x111a7a90
{
	if (frame >= 0 && m_slot == sequenceSlot)
	{



		if (!m_frameEvents[frameEventIndex].m_condition.IsLinker())
			m_frameEvents[frameEventIndex].Execute(this, c);



		for (int i = frameEventIndex + 1; i < m_frameEvents.Length() && frame == m_frameEvents[i].m_condition.m_seqStartFrame; ++i)
		{
			if (!m_frameEvents[i].m_condition.IsLinker())
				m_frameEvents[i].Execute(this, c);
			frameEventIndex = i;
		}
	}




}


// Same as above, but looks up the frame range itself. Does nothing if the frame is outside all ranges.
void TSequence::RunFrameEvent(int frame, TScriptCharacter* c, int sequenceSlot) // FUNCTION: SHH 0x111a7be0
{
	if (m_slot == sequenceSlot)
	{



		int found = -1;
		for (int i = 0; i < m_frameEvents.Length(); ++i)
		{
			if (frame >= m_frameEvents[i].m_condition.m_seqStartFrame && frame <= m_frameEvents[i].m_condition.m_seqEndFrame)
			{
				found = i;
				break;
			}
		}


		if (found < 0)
			return;



		if (!m_frameEvents[found].m_condition.IsLinker())
			m_frameEvents[found].Execute(this, c);



		for (int j = found + 1; j < m_frameEvents.Length() && frame == m_frameEvents[j].m_condition.m_seqStartFrame; ++j)
		{
			if (!m_frameEvents[j].m_condition.IsLinker())
				m_frameEvents[j].Execute(this, c);
			found = j;
		}
	}
}
// Runs the script code for entering the sequence, leaving it, or reaching its end.
void TSequence::OnEvent(TScriptCharacter* c, TAnimEventCondition::Type e) // FUNCTION: SHH 0x111a7d90
{
	for (int i = 0; i < m_animEvents.Length(); ++i)
		if (m_animEvents[i].m_condition.m_event == e)
			m_animEvents[i].Execute(this, c);
}
// Runs at the end of each update. Does nothing here; the tick block of a script sequence overrides it.
void TSequence::InternalTick(TScriptCharacter* c, float elapsed) // FUNCTION: SHH 0x111a7e20
{
}

// Sets the main animation and takes the sequence's last frame and duration from it.
void TSequence::SetAnim(TResource<HavokAnimationAPI::THavokAnimData> anim) // FUNCTION: SHH 0x111a7e30
{

	m_animRef = anim;
	m_animDuration = TAnimationAPI::Anim_GetLength(anim);

	m_startFrame = 0;
	m_endFrame = TTickTime::TimeToTicks(m_animDuration);
}
// Creates the style data and loads its animations, unless that has already been done.
void TSequence::SetupStyle() // FUNCTION: SHH 0x111a7e90
{
	if (!m_styleData)
	{
		m_styleData = new TStyle;

		m_styleData->SetType(m_style);

		if (m_style == SEQ_STYLE_N_ANIM)
			m_styleData->SetNumberOfPoseFrames(m_stylePoseCounts[0], m_stylePoseCounts[1], m_stylePoseCounts[2], m_stylePoseCounts[3]);

		m_styleData->LoadAnimations(m_animName);


		m_styleData->InitializeStyle();
	}
}
// Records the sight bone's pose for a grid of pose blends. Never runs: no sequence sets m_bGeneratePoseMap.
void TSequence::GeneratePoseMap(ICharacter* pChar) // FUNCTION: SHH 0x111a7fb0
{
	int nCountX = m_stylePoseCounts[0] * 4;
	int numPosesY = m_stylePoseCounts[1] * 4;
	if (m_pPoseViewMap)
		delete m_pPoseViewMap;

	int boneId = -1;
	boneId = TAnimationAPI::Skel_GetBoneIndex(pChar->Mesh()->GetSkelInst(), m_pPoseViewSightBoneName);
	m_pPoseViewMap = new TPoseBlendViewMapper(pChar, boneId, nCountX, numPosesY);

	float xStep = 2.0 / (float)(nCountX - 1);
	float yStep = 2.0 / (float)(numPosesY - 1);
	float tolX = xStep * 0.2f;
	float fTolY = yStep * 0.2f;

	int y = 0; float blendY;
	for (blendY = -1.0f; fTolY + 1.0 >= blendY; blendY += yStep, ++y)
	{
		int x = 0;
		for (float fx = -1.0f; tolX + 1.0 >= fx; fx += xStep, ++x)
		{
			TStyle::SetParams5Anim(fx, blendY);
			TAnimPlayState* pPlayState = &pChar->m_pMesh->GetSlotState(0).GetPlayState();
			GetStyleData()->UpdateWeight(pPlayState, 1.0f);
			pChar->m_pMesh->Update_Base(pChar->Mtx_GetWorld(), 0.01f, 1.0f, TVector::ZERO);
			m_pPoseViewMap->SampleBonePosition(x, y);
		}
	}
}










// Returns how far the whole animation moves the character, relative to where it started.
void TSequence::GetAnimTranslationDelta(TVector& translation) const // FUNCTION: SHH 0x111a82b0 // Verify the aligned matrix temporary and animation range.
{
	TMatrix4 delta;

	TGMMesh::AnimMatrixDelta(delta, 0.0f, GetAnimDuration(), GetAnim(), false);

	translation = delta.rl;
}




// Starts the sequence's animations in a slot of the mesh. All frames are in ticks, and firstFrame must lie
// between minFrame and maxFrame. If overriddenanim is set, its animations are used instead of the sequence's
// own.
void TSequence::PrepareMesh(TGMAnimMeshAHO* mesh, int slot, float tweenTicks, float firstFrame, float minFrame, float maxFrame, bool looping, TStyle* overriddenanim) // FUNCTION: SHH 0x111a8320
{
	ASSERTMSG((firstFrame >= minFrame) && (firstFrame <= maxFrame), "The skiptick specified is out of bounds of the animation.");




	float firstTime = firstFrame * TTickTime::m_tickTime;
	float minTime = minFrame * TTickTime::m_tickTime;
	float maxTime = maxFrame * TTickTime::m_tickTime;



	mesh->TweenToAnimation(slot, NULL, tweenTicks, firstFrame, minTime, maxTime, looping, 1.0f);


	TAnimPlayState& playstate = mesh->GetSlotState(slot).GetPlayState();


	if (overriddenanim)
		overriddenanim->InitializeMesh(&playstate, tweenTicks, firstFrame, minTime, maxTime, looping);
	else
		m_styleData->InitializeMesh(&playstate, tweenTicks, firstFrame, minTime, maxTime, looping);


	mesh->UpdatePlayState(playstate, 0.0f, 0.0f);

	if (slot == 0)
		mesh->RefreshAHOTransformMtx();

}

// Attaches script code to entering the sequence, leaving it, or reaching its end.
void TSequence::AddEvent(int& curSeqFrame, TAnimEventCondition condition, void (*code)(TSequence*, TScriptCharacter*)) // FUNCTION: SHH 0x111a8510 // Verify the inline event construction and array insertion referent.
{
	m_animEvents.Add(TSequenceEvent<TAnimEventCondition>(condition, code));
}

// Sets the length in ticks of the link to the next frame range. Without it, a link lasts one tick.
void TSequence::AddEvent(int& curSeqFrame, TJumpCondition condition, void (*code)(TSequence*, TScriptCharacter*)) // FUNCTION: SHH 0x111a8540 // The original-unit byte and referent check is pending.
{


	m_nextJumpDur = condition.m_length;

}

// Marks the section with a variable length. A length above 0 begins it, and 0 or less ends it.
void TSequence::AddEvent(int& curSeqFrame, TLengthModCondition condition, void (*code)(TSequence*, TScriptCharacter*)) // FUNCTION: SHH 0x111a8560 // The original-unit byte and referent check is pending.
{

	if (condition.m_minLength <= 0)
	{
		const int endFrame = curSeqFrame;
		m_lengthModEnd = endFrame;
	}
	else
	{
		m_lengthModBegin = -998;
		m_lengthModMin = condition.m_minLength;
	}
}
// Appends a frame range, with a link to it from the range before. Negative frames count from the end.
void TSequence::AddEvent(int& curSeqFrame, TFrameRangeCondition condition, void (*code)(TSequence*, TScriptCharacter*)) // FUNCTION: SHH 0x111a85b0
{





	if (condition.m_animStartFrame < 0)
		condition.m_animStartFrame = m_endFrame + condition.m_animStartFrame + 1;
	if (condition.m_animEndFrame < 0)
		condition.m_animEndFrame = m_endFrame + condition.m_animEndFrame + 1;

	condition.SetupBounds();

	if (m_minFrame < 0)
		m_minFrame = condition.m_animStartFrame;

	m_minFrame = MMin(m_minFrame, condition.m_animStartFrame);
	m_minFrame = MMin(m_minFrame, condition.m_animEndFrame);
	m_maxFrame = MMax(m_maxFrame, condition.m_animStartFrame);
	m_maxFrame = MMax(m_maxFrame, condition.m_animEndFrame);






	if (m_frameEvents.Length() > 0)
	{

		TFrameRangeCondition tempCond(m_frameEvents[m_frameEvents.Length() - 1].m_condition.m_animEndFrame,
			condition.m_animStartFrame, GetNextJumpDur());


		tempCond.m_seqStartFrame = curSeqFrame;


		tempCond.m_seqEndFrame = curSeqFrame + GetNextJumpDur();
		tempCond.m_seqStart = TTickTime::TicksToTime(tempCond.m_seqStartFrame);
		tempCond.m_seqEnd = TTickTime::TicksToTime(tempCond.m_seqEndFrame);
		tempCond.SetupBounds();


		tempCond.m_miniTween = MAbs(tempCond.m_animStartFrame - tempCond.m_animEndFrame) > 1 ? true : false;
		tempCond.m_linker = true;
		m_frameEvents.Add(TSequenceEvent<TFrameRangeCondition>(tempCond, 0));



		curSeqFrame += GetNextJumpDur();
		if (GetLengthModBegin() == -998)
			SetLengthModBegin(tempCond.m_seqEndFrame);
	}





	condition.m_seqStartFrame = curSeqFrame;
	condition.m_seqEndFrame = condition.m_seqStartFrame + condition.m_durationFrame;
	condition.m_seqStart = TTickTime::TicksToTime(condition.m_seqStartFrame);
	condition.m_seqEnd = TTickTime::TicksToTime(condition.m_seqEndFrame);
	m_frameEvents.Add(TSequenceEvent<TFrameRangeCondition>(condition, code));
	curSeqFrame += condition.m_durationFrame;
	m_sequenceTicks = curSeqFrame;









	ASSERT(m_sequenceTicks <= 10000.0f && m_sequenceTicks >= 0.0f);

	m_nextJumpDur = 1;

}

// Does nothing. A dummy condition stands for no event at all.
void TSequence::AddEvent(int& curSeqFrame, TDummyCondition, void (*)(TSequence*, TScriptCharacter*)) // FUNCTION: SHH 0x111a8a50
{
}


// Frees the style data of all sequences, except those on the global heap, when a map is unloaded.
void OnMapUnload() // FUNCTION: SHH 0x111a8a60
{
	TSequenceTable::Cleanup();
}

}



// FUNCTION: SHH 0x111a9b30 ??0?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x111a9bb0 ?Add@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAEHABU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@Z
// FUNCTION: SHH 0x111a9d00 ??0?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x111a9d80 ?Add@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAEHABU?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@Z
// FUNCTION: SHH 0x111a9ee0 ??0?$TArray@UTLinkedSequence@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x111aa140 ?At@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAEAAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aa230 ?At@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QBEABU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aa320 ?Expand@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x111aa3c0 ?MoveToNewBuffer@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@AAEXXZ
// FUNCTION: SHH 0x111aa4a0 ?At@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAEAAU?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aa590 ?Expand@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x111aa630 ?MoveToNewBuffer@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@AAEXXZ
// FUNCTION: SHH 0x111aa710 ?SetAllocLength@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x111aa940 ?Allocate@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@CAPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aa990 ?SetAllocLength@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x111aabc0 ?Allocate@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@CAPAU?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@H@Z
// FUNCTION: SHH 0x111aada0 ?Erase@?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@QAEXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@0@Z
// FUNCTION: SHH 0x111aaeb0 ?Erase@?$TArray@U?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@@@QAEXPAU?$TSequenceEvent@UTAnimEventCondition@scripting@@@scripting@@0@Z




















// FUNCTION: SHH 0x111aac10 ??$_Sort@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@HU?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@std@@YAXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@0HU?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@Z // Verify the VC8 sort instantiation against retail.
// FUNCTION: SHH 0x111aafb0 ??$_Unguarded_partition@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@std@@YA?AU?$pair@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@PAU12@@0@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@0U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@3@@Z // Verify the VC8 sort instantiation against retail.
// FUNCTION: SHH 0x111ab4d0 ??$make_heap@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@std@@YAXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@0U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@Z // Verify the VC8 sort instantiation against retail.
// FUNCTION: SHH 0x111ab5a0 ??$_Insertion_sort@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@std@@YAXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@0U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@Z // Verify the VC8 sort instantiation against retail.
// FUNCTION: SHH 0x111ab7c0 ??$_Median@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@std@@YAXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@00U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@Z // Verify the VC8 sort instantiation against retail.
// FUNCTION: SHH 0x111abeb0 ??$_Sort_heap@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@std@@YAXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@0U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@Z // Verify the VC8 sort instantiation against retail.
// FUNCTION: SHH 0x111abfc0 ??$_Adjust_heap@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@HU12@U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@std@@YAXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@HHU12@U?$TSortEvents@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@2@@Z // Verify the VC8 sort instantiation against retail.
// FUNCTION: SHH 0x111ac160 ??$_Rotate@PAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@HU12@@std@@YAXPAU?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@00PAH0@Z // Verify the VC8 sort instantiation against retail.
// FUNCTION: SHH 0x111a9f60 ??$FindNextEventTime@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@scripting@@YAHAAHABU?$TArray@U?$TSequenceEvent@UTFrameRangeCondition@scripting@@@scripting@@@@M_N@Z

