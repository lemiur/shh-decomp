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


















int scripting::TScriptCharacter::PlayDialogLine(const char* pType, const char* pTag, bool bForce, bool bPlayDuringCine, const char* pConditionOverride) // FUNCTION: SHH 0x105cfac0
{
	return m_owner->PlayDialogLine(pType, pTag, bForce, bPlayDuringCine, pConditionOverride);
}

void scripting::TScriptCharacter::StopDialogLine(int Thread, bool bImmediatelyStopAudio) // FUNCTION: SHH 0x105cfb00
{
	TGO::Interface_DialogueEngine()->StopDialogLine(Thread, bImmediatelyStopAudio);
}

bool scripting::TScriptCharacter::IsPlayingDieDialog() // FUNCTION: SHH 0x105cfb30
{
	return m_owner->IsPlayingDieDialog();
}

void scripting::TScriptCharacter::DisableDialogue(bool bDisable) // FUNCTION: SHH 0x105cfb60
{
	m_owner->DLG.m_bDisabled = bDisable;
}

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








void scripting::TScriptCharacter::SoundPreCache(const char* name) // FUNCTION: SHH 0x105cfd30
{
}

bool scripting::TScriptCharacter::SoundPlay(GSound* pSound, float volume) // FUNCTION: SHH 0x105cfd40
{
	if (!pSound)
		return false;
	return pSound->Play(volume);
}

bool scripting::TScriptCharacter::SoundIsPlaying(GSound* pSound) // FUNCTION: SHH 0x105cfd70
{
	if (!pSound)
		return false;
	return pSound->IsPlaying();
}

void scripting::TScriptCharacter::SoundStop(GSound* pSound) // FUNCTION: SHH 0x105cfd90
{
	if (!pSound)
		return;
	else
		pSound->Stop();
}

void scripting::TScriptCharacter::SoundRelease(GSound* pSound) // FUNCTION: SHH 0x105cfdb0
{
	if (!pSound)
		return;
	delete pSound;
}

void scripting::TScriptCharacter::SetFootstepState(const char* state) // FUNCTION: SHH 0x105cfe00
{


	if (!TInGameSequenceEditor::Instance()->CharacterSelected() || TInGameSequenceEditor::Instance()->GetSelectedCharacterScriptCharacter() != this)


		m_owner->m_footstepState.Set(state);

}
void scripting::TScriptCharacter::EnableFootstepsHACK() // FUNCTION: SHH 0x105cfe60
{
	m_owner->EnableFootstepsHACK();
}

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
