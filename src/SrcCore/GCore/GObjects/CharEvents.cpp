#include "RenderAPI.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "CharEvents.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../GSound.h"
#include <string.h>
#include "IFXHandleManager.h"
#include "ICharacter.h"
#include "ScriptCharacter.h"
#include <limits.h>
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "../../../Slayer/Standard/StdTime.h"
enum { TICK_EVENT_ENTER = 1, TICK_EVENT_EXIT = 2, TICK_EVENT_ALWAYS = 4 };
#include "ScriptSequenceEditor.h"
#include "../AITools.h"
#include "AIDatabase.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "IFXGroup.h"
#include "CharScriptImplement.h"
#include "GO.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "../../GScriptCore/ScriptMoveConditions.h"
#define CHAR_EVENT_POOL(type) template <> type* TCharEventPool<type>::m_pCurrentPool = 0; template <> int TCharEventPool<type>::m_numAllocated = 0; template <> int TCharEventPool<type>::m_totalNumAllocated = 0
CHAR_EVENT_POOL(TCharEvent_LoadSound); CHAR_EVENT_POOL(TCharEvent_LoadFX); CHAR_EVENT_POOL(TCharEvent_Sequence); CHAR_EVENT_POOL(TCharEvent_PlaySound); CHAR_EVENT_POOL(TCharEvent_AINotifySound);
CHAR_EVENT_POOL(TCharEvent_StopSound); CHAR_EVENT_POOL(TCharEvent_Footstep); CHAR_EVENT_POOL(TCharEvent_StopFootstep); CHAR_EVENT_POOL(TCharEvent_TriggerFX); CHAR_EVENT_POOL(TCharEvent_ExecuteScript);
CHAR_EVENT_POOL(TCharEvent_ItemCollision); CHAR_EVENT_POOL(TCharEvent_ChangeVelocity); CHAR_EVENT_POOL(TCharEvent_ChangeHealth); CHAR_EVENT_POOL(TCharEvent_SetAnimSpeed); CHAR_EVENT_POOL(TCharEvent_AICounterOffer);



















// Creates the sound for the cue name and registers it with the character's event manager. The pointer stays
// null without a cue name or script definition. An unknown cue is not noticed here.
void TCharEvent_LoadSound::Init(TCharEventManager* pParent) // FUNCTION: SHH 0x10723140
{
	if (!m_soundCueName.IsEmpty())
	{
		GSound* pSound = new GSound();

		if (pSound->Init(pParent->GetCharacter()->GetScriptDef(), m_soundCueName))
		{
			pParent->AddSound(pSound);
		}
		else
		{
			delete pSound;
			pSound = 0;
		}

		m_pSound = pSound;
	}
}


// Reads or writes the cue name of the sound.
void TCharEvent_LoadSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723280
{
	f.XML_Attr("CueName", m_soundCueName);
}


// Checks that a cue name was entered, and shows an error in the editor when it is missing.
bool TCharEvent_LoadSound::InGameSequenceEditorValidateEventData(TInGameSequenceEditorBaseGroup* pDisplay) // FUNCTION: SHH 0x107232b0
{
	if (m_soundCueName.IsEmpty())
	{
		pDisplay->ErrorMessage(TString("Load Sound Events must reference a cue name"), 180);
		return false;
	}

	return true;
}



// Preloads the particle effect.
void TCharEvent_LoadFX::PreCache() // FUNCTION: SHH 0x10723360
{
	IFXHandleManager::PreCacheEffect(m_fxID);
}


// Spawns the effect for the character and registers it under its reference name. Needs both names.
void TCharEvent_LoadFX::Init(TCharEventManager* pParent) // FUNCTION: SHH 0x10723380
{
	if (!m_refID.IsEmpty() && !m_fxID.IsEmpty())
	{
		TFXHandle* pHandle = IFXHandleManager::SpawnHandle(m_fxID, pParent->GetCharacter());
		if (pHandle)
			pParent->AddFX(*m_refID, pHandle);
	}


}

// Attaches the effect to the character: to an attachment if one is named, otherwise to a bone. Then applies the
// offset; the rotation only counts when the offset is not zero.
void TCharEvent_LoadFX::InitInLevel(TCharEventManager* pParent) // FUNCTION: SHH 0x10723440
{
	TFXHandle* pHandle = pParent->GetFX(*m_refID);
	if (pHandle)
	{

		unsigned int id = pHandle->GetID();

		if (!m_attachmentName.IsEmpty())
		{
			pHandle->GetFXGroup()->Attach_Attachment(pParent->GetCharacter()->GetID(), m_attachmentName);
		}
		else if (!m_boneName.IsEmpty())
		{

			pParent->GetCharacter()->m_script->FX_AttachBone(id, m_boneName, true, 0);
		}
		if (m_offset.IsNonZero())
		{
			pParent->GetCharacter()->m_script->FX_SetOffset(id, m_offset.x, m_offset.y, m_offset.z, m_rotation.x, m_rotation.y, m_rotation.z, 1);
		}
	}
}


// Reads or writes the effect id, its reference name, where it is attached, and its offset and rotation.
void TCharEvent_LoadFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723610
{
	f.XML_Attr("ID", m_fxID);
	f.XML_Attr("RefID", m_refID);
	f.XML_Attr("AttachmentName", m_attachmentName);
	f.XML_Attr("BoneName", m_boneName);
	f.XML_Element("vector3", m_offset, "offset", "id");
	f.XML_Element("vector3", m_rotation, "rotation", "id");
}










// Orders events by frame, for the sort that FrameTick relies on.
inline int TCharEvent_Sequence::TickSort(TCharEvent_TickEvent* const* p1, TCharEvent_TickEvent* const* p2) // FUNCTION: SHH 0x10725f60
{
	if ((*p1)->GetTick() < (*p2)->GetTick()) return -1;
	if ((*p1)->GetTick() > (*p2)->GetTick()) return 1;
	return 0;
}







// Starts without events, as the entry of a sequence rather than of an animation.
TCharEvent_Sequence::TCharEvent_Sequence() : m_isAnim(false), m_pParent(0) // FUNCTION: SHH 0x107236b0
{
}


// Deletes the events that belong to the sequence.
TCharEvent_Sequence::~TCharEvent_Sequence() // FUNCTION: SHH 0x10723740
{
	for (int i = 0; i < m_events.Length(); ++i)
		delete m_events[i];
	m_events.Clear();
}

// Registers the entry under its sequence or animation name, and sorts its events by frame. The Init call to the
// events does nothing, as no timed event has an Init of its own.
void TCharEvent_Sequence::Init(TCharEventManager* pParent) // FUNCTION: SHH 0x10723820
{

	if (m_isAnim)
		pParent->AddAnimLink(*m_seqName, this);
	else
		pParent->AddSequenceLink(*m_seqName, this);
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->Init(pParent);

	m_events.Sort(TickSort);
}


// Passes the call on to the timed events. Has no effect, as none of them has a setup step for the level.
void TCharEvent_Sequence::InitInLevel(TCharEventManager* pParent) // FUNCTION: SHH 0x107238d0
{
	for (int i = 0; i < m_events.Length(); ++i)
		m_events[i]->InitInLevel(pParent);
}

// Fires the events of this frame, and the "always" events that are not sorted behind a later one. An event is
// missed if its frame is skipped. Does nothing while the sequence editor suppresses events.
void TCharEvent_Sequence::FrameTick(int tick, TCharEventManager* pParent) // FUNCTION: SHH 0x10723930
{






	if (TInGameSequenceEditor::Instance()->ShouldIgnoreEvent())
		return;




	for (int i = 0; i < m_events.Length(); ++i)
	{
		if (m_events[i]->GetFlags() & TICK_EVENT_ALWAYS)
		{
			m_events[i]->Event_Trigger(pParent);
			continue;
		}

		if (m_events[i]->GetFlags())
			continue;

		int eventTick = m_events[i]->GetTick();
		if (eventTick == tick)
			m_events[i]->Event_Trigger(pParent);
		else if (eventTick > tick)
			break;
	}
}


// Fires the events that are marked to run when the sequence starts.
void TCharEvent_Sequence::OnEnter(TCharEventManager* pParent) // FUNCTION: SHH 0x10723a70
{
	for (int i = 0; i < m_events.Length(); ++i)
		if (m_events[i]->GetFlags() & TICK_EVENT_ENTER)
			m_events[i]->Event_Trigger(pParent);
}


// Fires the events that are marked to run when the sequence ends.
void TCharEvent_Sequence::OnExit(TCharEventManager* pParent) // FUNCTION: SHH 0x10723b00
{
	for (int i = 0; i < m_events.Length(); ++i)
		if (m_events[i]->GetFlags() & TICK_EVENT_EXIT)
			m_events[i]->Event_Trigger(pParent);
}

// Creates a timed event, such as a sound, footstep or script call, from its XML element. Returns null for an
// unknown name.
inline TCharEvent_TickEvent* TCharTickEventController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10727830
{
	if (StrICmp(name, "CharEvent_AINotifySound") == 0) { TCharEvent_AINotifySound* p = new TCharEvent_AINotifySound; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_PlaySound") == 0) { TCharEvent_PlaySound* p = new TCharEvent_PlaySound; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_StopSound") == 0) { TCharEvent_StopSound* p = new TCharEvent_StopSound; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_Footstep") == 0) { TCharEvent_Footstep* p = new TCharEvent_Footstep; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_StopFootstep") == 0) { TCharEvent_StopFootstep* p = new TCharEvent_StopFootstep; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_TriggerFX") == 0) { TCharEvent_TriggerFX* p = new TCharEvent_TriggerFX; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_ExecuteScript") == 0) { TCharEvent_ExecuteScript* p = new TCharEvent_ExecuteScript; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_ItemCollision") == 0) { TCharEvent_ItemCollision* p = new TCharEvent_ItemCollision; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_ChangeVelocity") == 0) { TCharEvent_ChangeVelocity* p = new TCharEvent_ChangeVelocity; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_ChangeHealth") == 0) { TCharEvent_ChangeHealth* p = new TCharEvent_ChangeHealth; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_SetAnimSpeed") == 0) { TCharEvent_SetAnimSpeed* p = new TCharEvent_SetAnimSpeed; p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CharEvent_AICounterOffer") == 0) { TCharEvent_AICounterOffer* p = new TCharEvent_AICounterOffer; p->XML_Serialize(f); return p; }
	return 0;
}


// Deletes an event from the sequence and marks the event file as changed, for the sequence editor.
void TCharEvent_Sequence::InGameSequenceEditorDeleteEvent(TCharEvent_TickEvent* pOldEvent) // FUNCTION: SHH 0x10723b90
{
	if (m_events.RemoveItem(pOldEvent))
	{


		delete pOldEvent;
	}
	InGameSequenceEditorRequestReSort();
	m_pParent->SetUpdated();
}
// Sorts the events by frame again after the editor changed one.
void TCharEvent_Sequence::InGameSequenceEditorRequestReSort() // FUNCTION: SHH 0x10723c10
{
	m_events.Sort(TickSort);
}
// Adds an event from the sequence editor at its place in frame order, and marks the event file as changed.
void TCharEvent_Sequence::InGameSequenceEditorAddEvent(TCharEvent_TickEvent* pNewEvent) // FUNCTION: SHH 0x10723c30
{
	m_events.Add(pNewEvent);
	InGameSequenceEditorRequestReSort();
	m_pParent->SetUpdated();
}


// Reads or writes the name, the animation flag and the list of timed events.
void TCharEvent_Sequence::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723c70
{

	f.XML_Attr("Name", m_seqName);
	f.XML_Attr("IsAnim", m_isAnim);
	f.XML_ElementInstanceList(TCharTickEventController(), m_events, INT_MAX);
	// statement
}


// Reads or writes when the event fires: on a frame, when the sequence starts or ends, or on every frame.
void TCharEvent_TickEvent::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723ce0
{






	bool enter = (m_flags & TICK_EVENT_ENTER) > 0;
	bool exit = (m_flags & TICK_EVENT_EXIT) > 0;
	bool always = (m_flags & TICK_EVENT_ALWAYS) > 0;
	f.XML_Attr("Frame", reinterpret_cast<short&>(m_tick));
	f.XML_Attr("Enter", enter);
	f.XML_Attr("Exit", exit);
	f.XML_Attr("Always", always);
	m_flags = enter ? m_flags | TICK_EVENT_ENTER : m_flags & ~TICK_EVENT_ENTER;
	m_flags = exit ? m_flags | TICK_EVENT_EXIT : m_flags & ~TICK_EVENT_EXIT;
	m_flags = always ? m_flags | TICK_EVENT_ALWAYS : m_flags & ~TICK_EVENT_ALWAYS;

}

// Plays a sound on the character at the given percentage of volume; the editor reports a missing one.
void TCharEvent_PlaySound::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10723e00
{
	GSound* pSound = pParent->GetSound(*m_cueName);

	if (pSound && m_volume != 0.0f)
	{

		if (!pSound->IsValid())
		{
			pSound->Init();
		}
		pSound->LinkToObject(pParent->GetCharacter()->GetID());
		pSound->Play(m_volume / 100.0);
	}
	else if (TInGameSequenceEditor::Instance()->GetVisible() && !m_cueName.IsEmpty())
	{
		TInGameSequenceEditor::Instance()->ErrorMessage(TString("Unable to find sound %s", m_cueName), 180);
	}


}


// Reads or writes the cue name and playback settings. Playback uses only the cue name and the volume.
void TCharEvent_PlaySound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10723f70
{
	TCharEvent_TickEvent::XML_Serialize(f);

	f.XML_Attr("CueName", m_cueName);
	f.XML_Attr("LoopCount", m_loopCount);
	f.XML_Attr("PitchVariation", m_pitchVariation);
	f.XML_Attr("Volume", m_volume);
	f.XML_Attr("Range", m_range);
}


// Makes a noise at the character's position that AI characters can notice, if all move conditions are met. It
// then stays quiet for the interval of the stimulus. All characters with the same event file share this
// interval.
void TCharEvent_AINotifySound::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10723ff0
{


	if (TAITools::GetElapsedTime() < m_fNextTriggerTime)
		return;





	for (unsigned int i = 0; i < m_dMoveConditions.Length(); ++i)
	{
		TXMLMoveCondition& cond = m_dMoveConditions.At(i);
		if (cond.m_moveCondition != 0)
		{

			bool bMet = pParent->GetCharacter()->m_script->IsMoveConditionMet(cond.m_moveCondition, 0.0f, 0, 0);
			if (bMet != cond.m_bValue)
				return;
		}
	}








	TGO::MakeNoise(pParent->GetCharacter(), pParent->GetCharacter()->Mtx_GetPosition(), m_fVolume, (EAIStimulusType)m_eStimType, 0);

	m_fNextTriggerTime = TAITools::GetElapsedTime() + m_fInterval;
}

// Reads or writes the stimulus, the volume and the move conditions. When reading, the stimulus defaults to a
// disturbance sound, and the interval between noises comes from the AI database.
void TCharEvent_AINotifySound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724100
{
	TCharEvent_TickEvent::XML_Serialize(f);




	f.XML_Attr("Stimulus", stimTypeName);
	if (f.XML_IsReading())
	{
		if (!stimTypeName.IsEmpty())
		{
			m_eStimType = TAITools::StimulusNameToEnum(*stimTypeName);
		}
		else
		{
			m_eStimType = STIMTYPE_DisturbanceSound;
		}
		TAIDB_StimulusRecord* pStimDB = TAIDatabaseMgr::GetInstance()->GetStimulusRecord((EAIStimulusType)m_eStimType);
		ASSERTMSG(pStimDB, TString("Unable to locate database record for stimulus \"%s\".", *stimTypeName).GetBufPtr());
		m_fInterval = pStimDB->fDuration;
	}


	f.XML_Attr("Volume", m_fVolume);
	f.XML_ElementList("MoveCondition", m_dMoveConditions, INT_MAX);
}
// Reads or writes one move condition by name, and the value (true or false) that it must have.
void TCharEvent_AINotifySound::TXMLMoveCondition::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724320
{





	f.XML_Attr("Name", moveConditionName);
	if (f.XML_IsReading())
		m_moveCondition = MoveCondition_Get(*moveConditionName);

	f.XML_Attr("Value", conditionValue);
	if (f.XML_IsReading())
	{

		if (StrICmp(*conditionValue, "true") == 0 || StrICmp(*conditionValue, "1") == 0)
		{
			m_bValue = true;
		}
		else
		{
			m_bValue = false;
		}
	}
}



// Stops the sound with this cue name, if the character has loaded it.
void TCharEvent_StopSound::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724410
{
	GSound* pSound = pParent->GetSound(*m_refID);
	if (pSound)
		pSound->Stop();
}

// Reads or writes the name of the sound to stop.
void TCharEvent_StopSound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724450
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("RefID", m_refID);
}




// Defaults to a volume of 100 and a range of 500. The footstep manager ignores both.
TCharEvent_Footstep::TCharEvent_Footstep() : m_volume(100.0f), m_range(500.0f) // FUNCTION: SHH 0x10724490
{
}

// Plays a footstep's sound, and its effect at a bone. With a loop id only the effect runs, once; nothing loops.
// The random pitch has no effect, as the footstep manager ignores it. Warns when the bone name is missing.
void TCharEvent_Footstep::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724560
{


	if (m_boneName.IsEmpty())
	{
		Warning(WARNING_Scripting, TString("Footstep event for character %s missing bonename!", pParent->GetCharacter()->Cine_GetScriptName()));
		return;
	}



	if (!m_loopID.IsEmpty())
	{
		pParent->GetCharacter()->PlayLoopingFootstep(*m_loopID, *m_type, *m_option, m_boneName, m_volume, m_range);
		return;
	}

	float pitch = 1.0f;


	if (m_pitchVariation != 0.0f)
	{
		float var = m_pitchVariation;
		var *= 0.01f; pitch += var * 0.5; var = TGO::Rand(var); pitch -= var;
	}

	pParent->GetCharacter()->PlayFootstep(*m_type, *m_option, m_boneName, m_volume, m_range, pitch);

}


// Reads or writes the footstep's type, option, loop id, bone and sound settings.
void TCharEvent_Footstep::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724800
{
	TCharEvent_TickEvent::XML_Serialize(f);

	f.XML_Attr("Type", m_type);
	f.XML_Attr("Option", m_option);
	f.XML_Attr("LoopID", m_loopID);
	f.XML_Attr("BoneName", m_boneName);
	f.XML_Attr("Volume", m_volume);
	f.XML_Attr("PitchVariation", m_pitchVariation);
	f.XML_Attr("Range", m_range);
}



// Meant to stop the footstep loop with this id. Has no effect, as footsteps never loop.
void TCharEvent_StopFootstep::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x107248b0
{
	if (!m_loopID.IsEmpty())
		pParent->GetCharacter()->StopLoopingFootstep(*m_loopID);
}


// Reads or writes the id of the footstep loop to stop.
void TCharEvent_StopFootstep::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724920
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("LoopID", m_loopID);
}



// Sends an event, such as "Trigger" or "Destruction", to one of the character's effects.
void TCharEvent_TriggerFX::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724960
{
	if (m_event == 1)
		return;
	TFXHandle* pHandle = pParent->GetFX(*m_refID);
	if (pHandle)
		pHandle->ProcEvent(TFXEvent((EParticleEventMsg)m_event));
}



// Reads or writes the effect's reference name and the event to send. The event is stored by name and looked up
// when reading; an unknown name leaves it unchanged.
void TCharEvent_TriggerFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107249d0
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("RefID", m_refID);




	f.XML_Attr("Event", eventName);
	if (f.XML_IsReading())
	{
		for (int i = 0; PARTICLE_EVENT_NAMES[i]; ++i)
		{
			if (StrICmp(PARTICLE_EVENT_NAMES[i], *eventName) == 0)
			{
				m_event = i;
				break;
			}
		}
	}
}



// Runs a script on the character, after a delay in ticks when one is set.
void TCharEvent_ExecuteScript::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724a90
{
	if (!m_script.IsEmpty())
	{
		pParent->GetCharacter()->ExecuteScript(m_script, TTickTime::TicksToTime(m_delayTicks), 0);
	}
}
// Reads or writes the script name and the delay in ticks.
void TCharEvent_ExecuteScript::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724b20
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("DelayTicks", m_delayTicks);
	f.XML_Attr("Script", m_script);
}



// Defaults to enabling a swing with normal size. The event has no effect until Toggle is set; Scale alone
// changes nothing, because IPickup::CapsuleScale is empty.
TCharEvent_ItemCollision::TCharEvent_ItemCollision() : m_swing(true), m_toggle(false), m_enable(true), m_scale(false), m_allowSelfDamage(false), m_scaleRadius(1.0f), m_scaleLength(1.0f) // FUNCTION: SHH 0x10724b70
{
}

// Turns the collision of the held item on or off for an attack, with the swing effects. The capsule scale has
// no effect, because IPickup::CapsuleScale is empty.
void TCharEvent_ItemCollision::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724c00
{
	ICharacter* pChar = pParent->GetCharacter();
	IPickup* pPickup = pChar->Inventory()->HeldItem();
	if (pPickup)
	{
		if (m_scale)
			pPickup->CapsuleScale(m_scaleRadius, m_scaleLength);

		if (m_toggle)
		{
			if (m_enable)
			{
				pPickup->SetAttackerSequence(pChar);
				if (m_swing)
					pPickup->Event_Swing();
			}
			else
			{
				if (m_swing)
					pPickup->UnFire(0, TVector::ZERO);
				pPickup->CapsuleScale(1.0f, 1.0f);
			}
			pPickup->SetCollision(m_enable, false, m_allowSelfDamage, false);
		}
	}
}


// Reads or writes the swing, toggle, enable and self-damage flags and the scale values.
void TCharEvent_ItemCollision::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10724d20
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Swing", m_swing);
	f.XML_Attr("Toggle", m_toggle);
	f.XML_Attr("Enable", m_enable);
	f.XML_Attr("Scale", m_scale);
	f.XML_Attr("AllowSelfDamage", m_allowSelfDamage);
	f.XML_Attr("RadiusScale", m_scaleRadius);
	f.XML_Attr("LengthScale", m_scaleLength);
}




// Defaults to adding a velocity along the character's up axis, with a strength of 0.
TCharEvent_ChangeVelocity::TCharEvent_ChangeVelocity() : m_add(true), m_localSpace(true), m_magnitude(0.0f), m_dir(0.0f, 1.0f, 0.0f) // FUNCTION: SHH 0x10724dd0
{
}

// Adds to or replaces the character's velocity, unless the character blocks it. Does nothing when LocalSpace is
// off, as only character space is supported.
void TCharEvent_ChangeVelocity::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10724e70
{
	ICharacter* pCharacter = pParent->GetCharacter();
	if (pCharacter->BlockVelocityChanges())
		return;

	if (m_localSpace)
	{
		TVector globSpace;
		pCharacter->pScriptData->ConvertCharToGlob(m_dir, globSpace);
		globSpace *= m_magnitude;
		if (m_add)
			pCharacter->AddVelocity(globSpace);
		else
			pCharacter->SetVelocity(globSpace);
	}
	ASSERTMSG((pCharacter->GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pCharacter->GetVelocity().x, pCharacter->GetVelocity().y, pCharacter->GetVelocity().z, __LINE__, __FILE__));
}


// Reads or writes the velocity's mode, strength and direction. The direction is normalized after reading.
void TCharEvent_ChangeVelocity::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10725050
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Add", m_add);
	f.XML_Attr("LocalSpace", m_localSpace);
	f.XML_Attr("Magnitude", m_magnitude);
	f.XML_Attr("X", m_dir.x);
	f.XML_Attr("Y", m_dir.y);
	f.XML_Attr("Z", m_dir.z);
	if (f.XML_IsReading())
	m_dir.Normalize();
}



// Heals (positive delta) or hurts (negative delta) the character, with no attacker.
void TCharEvent_ChangeHealth::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10725120
{
	pParent->GetCharacter()->Health_Change(m_delta, false, 0);
}


// Reads or writes the change in hit points.
void TCharEvent_ChangeHealth::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10725160
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Delta", m_delta);
}




// Defaults to normal speed.
TCharEvent_SetAnimSpeed::TCharEvent_SetAnimSpeed() : m_speed(1.0f) // FUNCTION: SHH 0x107251a0
{
}


// Changes the playback speed of the character's animation.
void TCharEvent_SetAnimSpeed::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10725200
{
	pParent->GetCharacter()->m_script->Anim_SetSpeed(m_speed, 0);
}


// Reads or writes the animation speed.
void TCharEvent_SetAnimSpeed::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10725240
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Speed", m_speed);
}




// Defaults to offering the counter rather than withdrawing it.
TCharEvent_AICounterOffer::TCharEvent_AICounterOffer() : m_activate(true) // FUNCTION: SHH 0x10725280
{
}

// Offers the character's current target the chance to counter the attack, or withdraws the offer. The key
// selects the counter rules of the target's AI; an empty key does nothing.
void TCharEvent_AICounterOffer::Event_Trigger(TCharEventManager* pParent) // FUNCTION: SHH 0x10725310
{
	if (!m_key.IsEmpty())
		pParent->GetCharacter()->OfferCounterToTarget(m_key.GetBufPtr(), m_activate, -1.0f, false);
}


// Reads or writes the key of the counter, and whether it is offered or withdrawn.
void TCharEvent_AICounterOffer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10725390
{
	TCharEvent_TickEvent::XML_Serialize(f);
	f.XML_Attr("Key", m_key);
	f.XML_Attr("Activate", m_activate);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10725f20 ??_ETCharEvent_Sequence@@UAEPAXI@Z
// FUNCTION: SHH 0x107260e0 ??_ETCharEvent_TickEvent@@UAEPAXI@Z
// FUNCTION: SHH 0x10726120 ??1TCharEvent_TickEvent@@UAE@XZ
// FUNCTION: SHH 0x10726260 ??_ETCharEvent_Footstep@@UAEPAXI@Z
// FUNCTION: SHH 0x107262a0 ??1TCharEvent_Footstep@@UAE@XZ
// FUNCTION: SHH 0x10726460 ??_ETCharEvent_ItemCollision@@UAEPAXI@Z
// FUNCTION: SHH 0x107265c0 ??_ETCharEvent_ChangeVelocity@@UAEPAXI@Z
// FUNCTION: SHH 0x10726720 ??_GTCharEvent_SetAnimSpeed@@UAEPAXI@Z
// FUNCTION: SHH 0x10726880 ??_GTCharEvent_AICounterOffer@@UAEPAXI@Z
// FUNCTION: SHH 0x107271d0 ??_E?$TArray@PAUTCharEvent_TickEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10728310 ??_GTCharEvent_PlaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x107285c0 ??_ETCharEvent_AINotifySound@@UAEPAXI@Z
// FUNCTION: SHH 0x10728600 ??1TCharEvent_AINotifySound@@UAE@XZ
// FUNCTION: SHH 0x10728850 ??_GTCharEvent_StopSound@@UAEPAXI@Z
// FUNCTION: SHH 0x10728a90 ??_GTCharEvent_StopFootstep@@UAEPAXI@Z
TCharEvent_StopSound::TCharEvent_StopSound() {} // FUNCTION: SHH 0x10728690
TCharEvent_StopFootstep::TCharEvent_StopFootstep() {} // FUNCTION: SHH 0x107288d0
// FUNCTION: SHH 0x10728cf0 ??_ETCharEvent_TriggerFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10728eb0 ??_ETCharEvent_ExecuteScript@@UAEPAXI@Z
// FUNCTION: SHH 0x10729050 ??_GTCharEvent_ChangeHealth@@UAEPAXI@Z
// FUNCTION: SHH 0x10729320 ??_E?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10729f40 ??1TXMLMoveCondition@TCharEvent_AINotifySound@@QAE@XZ
// FUNCTION: SHH 0x1072a570 ??0TXMLMoveCondition@TCharEvent_AINotifySound@@QAE@ABU01@@Z
// FUNCTION: SHH 0x1072ab00 ??4TXMLMoveCondition@TCharEvent_AINotifySound@@QAEAAU01@ABU01@@Z


// FUNCTION: SHH 0x10727630 ?At@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEAAUTXMLMoveCondition@TCharEvent_AINotifySound@@H@Z

// FUNCTION: SHH 0x10729090 ??0?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAE@XZ

// FUNCTION: SHH 0x10729110 ??1?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAE@XZ

// FUNCTION: SHH 0x10729210 ?OnHeapSwitch@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEXXZ

// FUNCTION: SHH 0x10729250 ?OnHeapReset@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEXXZ

// FUNCTION: SHH 0x10729360 ??$Destroy@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@0@Z

// FUNCTION: SHH 0x107299b0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z

// FUNCTION: SHH 0x10729b80 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z

// FUNCTION: SHH 0x10729ce0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z

// FUNCTION: SHH 0x10729eb0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z

// FUNCTION: SHH 0x1072a290 ?SetLength@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXHABUTXMLMoveCondition@TCharEvent_AINotifySound@@@Z

// FUNCTION: SHH 0x1072a620 ?Add@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEHABUTXMLMoveCondition@TCharEvent_AINotifySound@@@Z

// FUNCTION: SHH 0x1072a800 ?Erase@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@0@Z

// FUNCTION: SHH 0x1072a8f0 ?SetAllocLength@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXH@Z

// FUNCTION: SHH 0x1072aa60 ?Expand@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@AAEXH@Z

// FUNCTION: SHH 0x1072ab60 ?Allocate@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@CAPAUTXMLMoveCondition@TCharEvent_AINotifySound@@H@Z

// FUNCTION: SHH 0x1072abb0 ?MoveToNewBuffer@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@AAEXXZ


// FUNCTION: SHH 0x10726900 ??0?$TArray@PAUTCharEvent_TickEvent@@@@QAE@XZ

// FUNCTION: SHH 0x10726980 ??1?$TArray@PAUTCharEvent_TickEvent@@@@UAE@XZ

// FUNCTION: SHH 0x10726a70 ?Clear@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXXZ

// FUNCTION: SHH 0x10726af0 ?OnHeapSwitch@?$TArray@PAUTCharEvent_TickEvent@@@@UAEXXZ

// FUNCTION: SHH 0x10726b30 ?OnHeapReset@?$TArray@PAUTCharEvent_TickEvent@@@@UAEXXZ

// FUNCTION: SHH 0x10726bf0 ?Add@?$TArray@PAUTCharEvent_TickEvent@@@@QAEHABQAUTCharEvent_TickEvent@@@Z

// FUNCTION: SHH 0x10726d50 ?Sort@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXP6AHPBQAUTCharEvent_TickEvent@@0@Z@Z

// FUNCTION: SHH 0x10727210 ?At@?$TArray@PAUTCharEvent_TickEvent@@@@QAEAAPAUTCharEvent_TickEvent@@H@Z

// FUNCTION: SHH 0x10727300 ?Remove@?$TArray@PAUTCharEvent_TickEvent@@@@QAE_NH@Z

// FUNCTION: SHH 0x10727370 ?Idx@?$TArray@PAUTCharEvent_TickEvent@@@@QBEHABQAUTCharEvent_TickEvent@@@Z

// FUNCTION: SHH 0x107273d0 ?Sort@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXHHP6AHPBQAUTCharEvent_TickEvent@@0@Z@Z

// FUNCTION: SHH 0x107274e0 ?Expand@?$TArray@PAUTCharEvent_TickEvent@@@@AAEXH@Z

// FUNCTION: SHH 0x10727580 ?MoveToNewBuffer@?$TArray@PAUTCharEvent_TickEvent@@@@AAEXXZ

// FUNCTION: SHH 0x10729fb0 ?Erase@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXPAPAUTCharEvent_TickEvent@@0@Z

// FUNCTION: SHH 0x1072a090 ?SetAllocLength@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXH@Z

// FUNCTION: SHH 0x1072a240 ?Allocate@?$TArray@PAUTCharEvent_TickEvent@@@@CAPAPAUTCharEvent_TickEvent@@H@Z


// FUNCTION: SHH 0x10726ee0 ??$XML_Attr@F@TXMLPropertyFormatter@@QAE_NPBDAAF@Z

// FUNCTION: SHH 0x10729870 ??$XML_Attr@F@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAF@Z


// FUNCTION: SHH 0x10726d80 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyFormatter@@QAEXABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z
// FUNCTION: SHH 0x10727720 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z
// FUNCTION: SHH 0x10729410 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z
// FUNCTION: SHH 0x10729540 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z
// FUNCTION: SHH 0x10729740 ??$XML_ElementInstanceList@UTCharEvent_TickEvent@@UTCharTickEventController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCharTickEventController@@AAU?$TArray@PAUTCharEvent_TickEvent@@@@H@Z
// FUNCTION: SHH 0x10729920 ??$GetIntValue@F@@YAXAAFABUTString@@@Z
// FUNCTION: SHH 0x1072a3d0 ??$SerializeAttribute@F@TXMLPropNodeLink@@QAEXPBDABF@Z
// FUNCTION: SHH 0x1072ac30 ??$UninitializedCopy@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@PAU12@@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@00@Z
// FUNCTION: SHH 0x1072acf0 ??$MoveOpt@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@PAU12@@detail@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10727060 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z
#include "XMLDataLoader.hpp"

