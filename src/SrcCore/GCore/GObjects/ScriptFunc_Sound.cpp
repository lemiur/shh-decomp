#include "ScriptCharacter.h"
#include "ICharacter.h"
#include "GO.h"
#include "../GSound.h"
#include "DialogueEngine.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"

#include "CharEventManager.h"
#include "ScriptSequenceEditor.h"
#include "VariableOperationNames.h"
#include "CharTickEventTypeNames.h"
#include "CharLoadEventTypeNames.h"















// Has the character speak a line of the given dialogue type and tag, and returns the line's thread. Returns 0
// if its dialogue is disabled. During a cutscene, it also returns 0 unless bPlayDuringCine is set or the type
// is "DIE". bForce ignores the waiting time between lines of the type.
int scripting::TScriptCharacter::PlayDialogLine(const char* pType, const char* pTag, bool bForce, bool bPlayDuringCine, const char* pConditionOverride) // FUNCTION: SHH 0x105cfac0
{
	return m_owner->PlayDialogLine(pType, pTag, bForce, bPlayDuringCine, pConditionOverride);
}
// Ends the dialogue line with this thread number. The flag also cuts off the sound that is playing.
void scripting::TScriptCharacter::StopDialogLine(int Thread, bool bImmediatelyStopAudio) // FUNCTION: SHH 0x105cfb00
{
	TGO::Interface_DialogueEngine()->StopDialogLine(Thread, bImmediatelyStopAudio);
}
// Returns whether the character's death line is still playing.
bool scripting::TScriptCharacter::IsPlayingDieDialog() // FUNCTION: SHH 0x105cfb30
{
	return m_owner->IsPlayingDieDialog();
}
// Keeps the character from starting new dialogue lines, or allows them again.
void scripting::TScriptCharacter::DisableDialogue(bool bDisable) // FUNCTION: SHH 0x105cfb60
{
	m_owner->DLG.m_bDisabled = bDisable;
}
// Plays a cue once at the character's position. Returns false if it cannot be prepared or played.
bool scripting::TScriptCharacter::SoundPlayOnce(const char* name) // FUNCTION: SHH 0x105cfb80
{
	GSound* pSound = SoundCache(name, -1);
	if (!pSound)
		return false;
	if (!SoundPlay(pSound, 1.0f))
		return false;
	SoundRelease(pSound);
	return true;
}


// Prepares a sound cue at the object with optionalID, or at this character if there is none. Returns NULL if
// the cue cannot be prepared. The character keeps the sound in its list and deletes it later.
GSound* scripting::TScriptCharacter::SoundCache(const char* name, int optionalID) // FUNCTION: SHH 0x105cfbe0
{
	if (!name)
		return NULL;

	GSound* pSound = new GSound;
	if (!pSound)
		return NULL;

	if (optionalID >= 0 && TGO::GetObject(optionalID, false))
		pSound->LinkToObject(optionalID);
	else
		pSound->LinkToObject(m_owner->GetID());

	if (!pSound->Init(m_owner->GetScriptDef(), name))
	{
		delete pSound;
		return NULL;
	}

	m_dCachedSounds.Add(pSound);
	return pSound;
}







// Does nothing.
void scripting::TScriptCharacter::SoundPreCache(const char* name) // FUNCTION: SHH 0x105cfd30
{
}
// Plays a prepared sound at the given volume. Returns false if there is no sound.
bool scripting::TScriptCharacter::SoundPlay(GSound* pSound, float volume) // FUNCTION: SHH 0x105cfd40
{
	if (!pSound)
		return false;
	return pSound->Play(volume);
}
// Returns whether the sound is playing, or false if there is no sound.
bool scripting::TScriptCharacter::SoundIsPlaying(GSound* pSound) // FUNCTION: SHH 0x105cfd70
{
	if (!pSound)
		return false;
	return pSound->IsPlaying();
}
// Stops the sound, if there is one.
void scripting::TScriptCharacter::SoundStop(GSound* pSound) // FUNCTION: SHH 0x105cfd90
{
	if (!pSound)
		return;
	else
		pSound->Stop();
}
// Deletes the sound but leaves its pointer in the character's list of cached sounds.
void scripting::TScriptCharacter::SoundRelease(GSound* pSound) // FUNCTION: SHH 0x105cfdb0
{
	if (!pSound)
		return;
	delete pSound;
}
// Sets which footstep sounds are used, unless the character is selected in the sequence editor.
void scripting::TScriptCharacter::SetFootstepState(const char* state) // FUNCTION: SHH 0x105cfe00
{


	if (!TInGameSequenceEditor::Instance()->CharacterSelected() || TInGameSequenceEditor::Instance()->GetSelectedCharacterScriptCharacter() != this)


		m_owner->m_footstepState.Set(state);

}
void scripting::TScriptCharacter::EnableFootstepsHACK() // FUNCTION: SHH 0x105cfe60
{
	m_owner->EnableFootstepsHACK();
}
// Turns footsteps on, exactly like EnableFootstepsHACK(). The name is wrong.
void scripting::TScriptCharacter::DisableFootstepsHACK() // FUNCTION: SHH 0x105cfe80
{
	// Both script entry points enable footsteps in the PC build.
	m_owner->EnableFootstepsHACK();
}
void scripting::TScriptCharacter::SetGlobalPitch(float factor) // FUNCTION: SHH 0x105cfea0
{
	TString rpcName("GlobalPitch");
	TSoundAPI::GetSingleton()->SetGlobalRPC(rpcName, factor);
}
bool scripting::TScriptCharacter::HackFunctionToStopCharEventSound(const char* soundName) // FUNCTION: SHH 0x105cff10
{
	for (int i = 0, numEventManagers = m_owner->m_eventManagers.Length(); i < numEventManagers; i++)
	{
		GSound* pSound = m_owner->m_eventManagers[i]->GetSound(soundName);
		if (pSound)
		{
			pSound->Stop();
			return true;
		}
	}
	return false;
}
