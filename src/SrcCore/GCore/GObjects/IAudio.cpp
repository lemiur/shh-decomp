#include "IAudio.h"

#include "InstanceManager.h"
#include "../IAudioManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"































INSTANCE_IMPLEMENT(IAudio, IEntity) // FUNCTION: SHH 0x104b2fa0 // FUNCTION: SHH 0x104b2fb0 // FUNCTION: SHH 0x104b2fc0 // FUNCTION: SHH 0x104b2fd0 // FUNCTION: SHH 0x104b2fe0












IAudio::IAudio() // FUNCTION: SHH 0x104b3020
	: m_triggerType(ATT_EVENT_TRIGGERED), m_bLastTriggerState(false), m_bDisabled(false), m_bSelected(false), m_bIsTriggered(false), m_fFadeInTime(0.0f), m_FadeInType(TSoundFadeCtrl::FT_EQUALPOWER), m_fFadeOutTime(0.0f), m_FadeOutType(TSoundFadeCtrl::FT_EQUALPOWER), m_fVolume(1.0f)
{
}

IAudio::~IAudio() // FUNCTION: SHH 0x104b3160
{
	if (IAudioManager::GetSingleton()->IsRegistered(this))
	{
		IAudioManager::GetSingleton()->UnRegister(this);
	}
}

// STUB: SHH 0x104b3230 // Resolve the bound instances and initialize the sound category and trigger state.




































// STUB: SHH 0x104b33e0 // Recover the PC sound category lookup through the GSound name accessors.









// STUB: SHH 0x104b3420 // Recover the audio, trigger, and fade property descriptors.




















// STUB: SHH 0x104b3590 // Recover sound playback and fade-in control.

































// STUB: SHH 0x104b3680 // Recover sound shutdown and fade-out control.



















void IAudio::Ghost() // FUNCTION: SHH 0x104b3710
{
	IObject::Ghost();
	m_bDisabled = true;
}



void IAudio::UnGhost() // FUNCTION: SHH 0x104b3730
{
	IObject::UnGhost();
	m_bDisabled = false;
}



// STUB: SHH 0x104b3750 // Recover editor drawing and audio-bound traversal.
























// STUB: SHH 0x104b39f0 // Recover the bound-trigger state changes and sound updates.










































// STUB: SHH 0x104b3b40 // Recover the formatted audio state display.























// STUB: SHH 0x104b3c20 // Recover the editor link and bound instance insertion.













void IAudio::SetVolume(float fVolume) // FUNCTION: SHH 0x104b3d20
{
	if (mSound.IsValid())
	{
		mSound.SetVolume(fVolume);
	}
}



// FUNCTION: SHH 0x104b4210 ??_EIAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x104b4df0 ?CreateInstance@?$TScriptDefTemplate@UIAudio@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104b4f70 ?GetTypeInfo@?$TScriptDefTemplate@UIAudio@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104b4fa0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAudio@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104b5140 ??_E?$TScriptDefTemplate@UIAudio@@@@UAEPAXI@Z

struct IAudioBound;


// FUNCTION: SHH 0x104b4250 ??0?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAE@XZ
template TArray<IInstancePtr<IAudioBound> >::TArray();
// FUNCTION: SHH 0x104b42d0 ??1?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@UAE@XZ
template TArray<IInstancePtr<IAudioBound> >::~TArray();
// FUNCTION: SHH 0x104b4400 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAudioBound> >::OnHeapSwitch();
// FUNCTION: SHH 0x104b4440 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAudioBound> >::OnHeapReset();
// FUNCTION: SHH 0x104b46e0 ??1?$IInstancePtr@UIAudioBound@@@@QAE@XZ
template IInstancePtr<IAudioBound>::~IInstancePtr();
// FUNCTION: SHH 0x104b47a0 ?At@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAEAAU?$IInstancePtr@UIAudioBound@@@@H@Z
template IInstancePtr<IAudioBound>& TArray<IInstancePtr<IAudioBound> >::At(int);
// FUNCTION: SHH 0x104b4890 ?Expand@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IAudioBound> >::Expand(int);
// FUNCTION: SHH 0x104b4be0 ?Allocate@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@CAPAU?$IInstancePtr@UIAudioBound@@@@H@Z
template IInstancePtr<IAudioBound>* TArray<IInstancePtr<IAudioBound> >::Allocate(int);
// FUNCTION: SHH 0x104b4c30 ?Erase@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAEXPAU?$IInstancePtr@UIAudioBound@@@@0@Z
template void TArray<IInstancePtr<IAudioBound> >::Erase(IInstancePtr<IAudioBound>*, IInstancePtr<IAudioBound>*);
// FUNCTION: SHH 0x104b4760 ??_E?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104b4540 ?Add@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAEHABU?$IInstancePtr@UIAudioBound@@@@@Z
template int TArray<IInstancePtr<IAudioBound> >::Add(IInstancePtr<IAudioBound> const&);
// FUNCTION: SHH 0x104b4930 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@AAEXXZ
template void TArray<IInstancePtr<IAudioBound> >::MoveToNewBuffer();
// FUNCTION: SHH 0x104b4a10 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIAudioBound@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IAudioBound> >::SetAllocLength(int);
// FUNCTION: SHH 0x104b4d50 ??$Move@PAU?$IInstancePtr@UIAudioBound@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIAudioBound@@@@00@Z
template void opt::Move<IInstancePtr<IAudioBound>*, IInstancePtr<IAudioBound>*>(IInstancePtr<IAudioBound>*, IInstancePtr<IAudioBound>*, IInstancePtr<IAudioBound>*);
