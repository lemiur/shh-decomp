#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "GO.h"
#include "../GSound.h"
#include "DialogueEngine.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
























// STUB: SHH 0x105cfac0 ?PlayDialogLine@TScriptCharacter@scripting@@QAEHPBD0_N10@Z // The PC ICharacter vtable declaration is needed for PlayDialogLine.




void scripting::TScriptCharacter::StopDialogLine(int Thread, bool bImmediatelyStopAudio) // FUNCTION: SHH 0x105cfb00
{
	TGO::Interface_DialogueEngine()->StopDialogLine(Thread, bImmediatelyStopAudio);
}

// STUB: SHH 0x105cfb30 ?IsPlayingDieDialog@TScriptCharacter@scripting@@QAE_NXZ // The PC ICharacter vtable declaration is needed for IsPlayingDieDialog.




// STUB: SHH 0x105cfb60 ?DisableDialogue@TScriptCharacter@scripting@@QAEX_N@Z // The dialogue flag belongs to the unrecovered PC ICharacter layout.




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




// STUB: SHH 0x105cfbe0 ?SoundCache@TScriptCharacter@scripting@@QAEPAUGSound@@PBDH@Z // Retail body remains to be reconstructed.






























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

// STUB: SHH 0x105cfe00 ?SetFootstepState@TScriptCharacter@scripting@@QAEXPBD@Z // The body depends on the sequence editor and ICharacter footstep state.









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
// STUB: SHH 0x105cff10 ?HackFunctionToStopCharEventSound@TScriptCharacter@scripting@@QAE_NPBD@Z // The character event manager sound lookup needs reconstruction.
