#include "IAudioManager.h"
#include "IAudioBound.h"
#include "GObjects/IAudio.h"
#include "GObjects/GO.h"
#include "GObjects/IObject.h"
#include "GSound.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include "StdDynArray.hpp"
#include <exception>












// Starts with the player as the one who triggers sounds that are bound to an area.
IAudioManager::IAudioManager() : mTriggeringItem(PLAYER) // FUNCTION: SHH 0x104b6850
{

}

// Adds a sound object to those that are updated. Warns if it is already registered.
void IAudioManager::Register(IAudio* pSound) // FUNCTION: SHH 0x104b68b0
{
	int index;

	if (maSounds.FindItem(pSound, index))
	{
		Warning(WARNING_Audio, "ERROR IAudio was already registered\n");
	}
	else
		maSounds.Add(pSound);
}

// Takes a sound object off the list. Warns if it was not registered.
void IAudioManager::UnRegister(IAudio* pSound) // FUNCTION: SHH 0x104b6960
{
	int index;

	if (!maSounds.FindItem(pSound, index))
	{
		Warning(WARNING_Audio, "Trying to unregister a IAudio not registered\n");
		return;
	}
	else

		maSounds.Remove(index);

}

// Returns true if this sound object is on the list.
bool IAudioManager::IsRegistered(IAudio* pSound) // FUNCTION: SHH 0x104b6a10
{
	int index;
	return maSounds.FindItem(pSound, index);
}

// Adds a sound cue to those that are updated. Warns if it is already registered.
void IAudioManager::Register(GSound* pSound) // FUNCTION: SHH 0x104b6a30
{
	int index;

	if (maGSounds.FindItem(pSound, index))
	{
		Warning(WARNING_Audio, *TString("ERROR GSound: %s was already registered\n", *pSound->GetCueName()));
	}
	else
		maGSounds.Add(pSound);
}

// Takes a sound cue off the list. Warns if it was not registered.
void IAudioManager::UnRegister(GSound* pSound) // FUNCTION: SHH 0x104b6b30
{
	int index;

	if (!maGSounds.FindItem(pSound, index))
	{
		Warning(WARNING_Audio, "Trying to unregister a GSound not registered\n");
		return;
	}
	else

		maGSounds.Remove(index);

}

// Returns true if this sound cue is on the list.
bool IAudioManager::IsRegistered(GSound* pSound) // FUNCTION: SHH 0x104b6bf0
{
	int index;
	return maGSounds.FindItem(pSound, index);
}

// Starts and stops the sounds with audio bounds, advances fades and moves 3D cues along with their objects.
void IAudioManager::Update(float fElapsed) // FUNCTION: SHH 0x104b6c20
{
	for (unsigned int i = 0; i < maSounds.Length(); i++)
		maSounds[i]->UpdateTriggers(fElapsed);
	for (unsigned int i = 0; i < maGSounds.Length(); i++)
		maGSounds[i]->Update(fElapsed);
}

// After a map load, makes every registered sound cue forget the sound it started last, which is gone.
void IAudioManager::OnMapLoad() // FUNCTION: SHH 0x104b6cd0
{
	for (unsigned int i = 0; i < maGSounds.Length(); i++)
		maGSounds[i]->InvalidateHandle();
}

// Does nothing.
void IAudioManager::OnHeapReset() // FUNCTION: SHH 0x104b6d20
{
}

// Drops all sounds that do not live in the global heap when a map is unloaded.
void IAudioManager::OnMapUnload() // FUNCTION: SHH 0x104b6d30
{



	for (int i = maSounds.Length() - 1; i >= 0; i--)
	{
		if (maSounds[i] && !Mem_DataIsInGlobalHeap(maSounds[i]))
		{
			maSounds.Remove(i);
		}
	}

	for (int i = maGSounds.Length() - 1; i >= 0; i--)
	{
		if (maGSounds[i] && !Mem_DataIsInGlobalHeap(maGSounds[i]))
		{
			maGSounds.Remove(i);
		}
	}
}

// Returns the audio manager, which is created on first use.
IAudioManager* IAudioManager::GetSingleton() // FUNCTION: SHH 0x104b6e20
{
	static IAudioManager* gpIAudioManager = new IAudioManager;
	return gpIAudioManager;
}
// Returns true if the position of the matrix is inside the bound.
bool IAudioManager::IsInBound(const TMatrix4& mat, TCollisionBound& bound) const // FUNCTION: SHH 0x104b6ec0
{
	return bound.ContainsWorldPoint(mat.GetTranslation());
}

// Returns true if the player, or the camera if so chosen, is inside the bound. Always false for NONE.
bool IAudioManager::IsBoundTriggered(IAudioBound* pAudioBound) // FUNCTION: SHH 0x104b6ee0
{
	ASSERT(pAudioBound);
	if (mTriggeringItem == NONE)
		return false;
	if (mTriggeringItem == PLAYER)
		return IsInBound(TGO::GetPlayer()->Mtx_GetWorld(), pAudioBound->GetBound());
	else
		return IsInBound(TGO::GetCamera()->Mtx_GetWorld(), pAudioBound->GetBound());
}

// Chooses who triggers the audio bounds: the player, the camera or nobody.
void IAudioManager::SetTriggeringItem(IAudioManager::TRIGGERINGITEM item) // FUNCTION: SHH 0x104b6f80
{
	mTriggeringItem = item;
}
























































































// Draws the debug display of every registered sound object.
void IAudioManager::DisplayDebugInfo() // FUNCTION: SHH 0x104b6fa0
{
	for (unsigned int i = 0; i < maSounds.Length(); i++)

		maSounds[i]->DisplayDebugInfo();

}

#include "StdDynArray.hpp"

struct IAudio;
struct GSound;

// FUNCTION: SHH 0x104b71f0 ??0?$TArray@PAUIAudio@@@@QAE@XZ
// FUNCTION: SHH 0x104b7270 ??1?$TArray@PAUIAudio@@@@UAE@XZ
// FUNCTION: SHH 0x104b7360 ?OnHeapSwitch@?$TArray@PAUIAudio@@@@UAEXXZ
// FUNCTION: SHH 0x104b73a0 ?OnHeapReset@?$TArray@PAUIAudio@@@@UAEXXZ
// FUNCTION: SHH 0x104b7460 ?Add@?$TArray@PAUIAudio@@@@QAEHABQAUIAudio@@@Z
// FUNCTION: SHH 0x104b75c0 ?Remove@?$TArray@PAUIAudio@@@@QAE_NH@Z
// FUNCTION: SHH 0x104b7630 ?FindItem@?$TArray@PAUIAudio@@@@QBE_NABQAUIAudio@@AAH@Z
// FUNCTION: SHH 0x104b76a0 ??0?$TArray@PAUGSound@@@@QAE@XZ
// FUNCTION: SHH 0x104b7720 ?OnHeapSwitch@?$TArray@PAUGSound@@@@UAEXXZ
// FUNCTION: SHH 0x104b7760 ?OnHeapReset@?$TArray@PAUGSound@@@@UAEXXZ
// FUNCTION: SHH 0x104b7820 ?Add@?$TArray@PAUGSound@@@@QAEHABQAUGSound@@@Z
// FUNCTION: SHH 0x104b7980 ?Remove@?$TArray@PAUGSound@@@@QAE_NH@Z
// FUNCTION: SHH 0x104b79f0 ?FindItem@?$TArray@PAUGSound@@@@QBE_NABQAUGSound@@AAH@Z
// FUNCTION: SHH 0x104b7a60 ??_E?$TArray@PAUIAudio@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104b7aa0 ??_G?$TArray@PAUGSound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104b7ae0 ??1?$TArray@PAUGSound@@@@UAE@XZ
// FUNCTION: SHH 0x104b7bd0 ?At@?$TArray@PAUIAudio@@@@QAEAAPAUIAudio@@H@Z
// FUNCTION: SHH 0x104b7cc0 ?Erase@?$TArray@PAUIAudio@@@@QAEXPAPAUIAudio@@0@Z
// FUNCTION: SHH 0x104b7da0 ?Expand@?$TArray@PAUIAudio@@@@AAEXH@Z
// FUNCTION: SHH 0x104b7e40 ?MoveToNewBuffer@?$TArray@PAUIAudio@@@@AAEXXZ
// FUNCTION: SHH 0x104b7ef0 ?At@?$TArray@PAUGSound@@@@QAEAAPAUGSound@@H@Z
// FUNCTION: SHH 0x104b7fe0 ?Erase@?$TArray@PAUGSound@@@@QAEXPAPAUGSound@@0@Z
// FUNCTION: SHH 0x104b80c0 ?Expand@?$TArray@PAUGSound@@@@AAEXH@Z
// FUNCTION: SHH 0x104b8160 ?MoveToNewBuffer@?$TArray@PAUGSound@@@@AAEXXZ
// FUNCTION: SHH 0x104b8210 ?SetAllocLength@?$TArray@PAUIAudio@@@@QAEXH@Z
// FUNCTION: SHH 0x104b83c0 ?Allocate@?$TArray@PAUIAudio@@@@CAPAPAUIAudio@@H@Z
// FUNCTION: SHH 0x104b8410 ?SetAllocLength@?$TArray@PAUGSound@@@@QAEXH@Z
// FUNCTION: SHH 0x104b85c0 ?Allocate@?$TArray@PAUGSound@@@@CAPAPAUGSound@@H@Z



























