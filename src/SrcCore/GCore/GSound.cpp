#include "GSound.h"
#include "IAudioManager.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "StdAssert.h"
#include <math.h>
#include "StdSimple.h"
#define FADE_HALF_PI 1.57079632679489661923f
#include "GObjects/GO.h"
#include "GObjects/IObject.h"
#include "StdMathTrig.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"


















// Starts without a sound, as a 3D sound that would follow its object. Init() must be called before Play().
GSound::GSound() // FUNCTION: SHH 0x104b1130
	: mObjectId(0), mHandle(0), mszCueAndSoundBankName(""), mszSoundBankName(""), mszCueName(""),
	  mbSoundMoves(true), mbIs3D(true), mbPositionInitialised(false), m_pFadeCtrl(0)
{
}
GSound::~GSound() // FUNCTION: SHH 0x104b11f0
{
	if (IAudioManager::GetSingleton()->IsRegistered(this))
		IAudioManager::GetSingleton()->UnRegister(this);
	TSoundAPI::GetSingleton()->ReleaseHandleWhenDone(mHandle);

}

// Chooses the sound by bank and cue name and prepares it for playing.
bool GSound::Init(const char* szSoundBankName, const char* szCueName) // FUNCTION: SHH 0x104b12a0
{
	mszSoundBankName.Set(szSoundBankName);
	mszCueName.Set(szCueName);
	return Init();
}

// Prepares a cue without naming a sound bank. Returns false if the script definition is null.
bool GSound::Init(TScriptDef* pObjectScriptDef, const char* szCueName) // FUNCTION: SHH 0x104b12e0
{
	TString cueName(szCueName);
	return Init(pObjectScriptDef, cueName);
}

// Prepares a cue without a sound bank. The script definition is only tested for null and not used.
bool GSound::Init(TScriptDef* pObjectScriptDef, const TString& szCueName) // FUNCTION: SHH 0x104b1350
{
	if (!pObjectScriptDef || szCueName.IsEmpty())
		return false;
	TString szSoundBankName;
	return Init(*szSoundBankName, *szCueName);

}

// Prepares a cue without naming a sound bank. Returns false for an empty name.
bool GSound::Init(const TString& szCueName) // FUNCTION: SHH 0x104b1400
{
	if (szCueName.IsEmpty())
		return false;
	TString szSoundBankName;
	return Init(*szSoundBankName, *szCueName);

}

// Prepares the chosen sound, given by its names or as "bank@cue". Does not check that the cue exists.
bool GSound::Init() // FUNCTION: SHH 0x104b14b0
{
	if (mszCueName.IsEmpty() && mszSoundBankName.IsEmpty())
	{
		if (mszCueAndSoundBankName.IsEmpty())
			return false;

		if (!mszCueAndSoundBankName.Contains('@'))
		{
			Warning(WARNING_Audio, TString("ERROR Trying to initialize GSound with bad resource name %s", *mszCueAndSoundBankName));
			mszCueAndSoundBankName.Empty();
			return false;
		}
		else
		{
			if (mszCueAndSoundBankName.Length() == 1)
				return false;

			TArray<TString> exploded;
			mszCueAndSoundBankName.GetDelimited(exploded, '@', false);
			if (exploded.Length() != 2)
			{
				Warning(WARNING_Audio, TString("Trying to initialize GSound with bad resource name %s", *mszCueAndSoundBankName));
				mszCueAndSoundBankName.Empty();
				return false;
			}
			mszSoundBankName = exploded[0];
			mszCueName = exploded[1];
		}
	}

	if (mszCueName.IsEmpty())
	{
		Warning(WARNING_Audio, TString("ERROR Trying to initialize GSound with bad resource name SB:%s - CUE:%s", *mszSoundBankName, *mszCueName));
		return false;
	}

	mHandle = TSoundAPI::GetSingleton()->PrepareSound(mszSoundBankName, mszCueName, mbIs3D);
	if (TSoundAPI::GetSingleton()->IsValidSoundHandle(mHandle))
	{
		IAudioManager::GetSingleton()->Register(this);
		return true;
	}
	return false;
}














// Makes the sound come from an object, and turns it into a 3D sound. 0 removes the link.
void GSound::LinkToObject(int objectID) // FUNCTION: SHH 0x104b1a30
{
	mObjectId = objectID;
	Set3D(true);
}

// Adds the sound's name, 3D switches and emitter settings to the editor. The emitter settings do nothing.
void GSound::Prop_Serialize(TScriptDef* pScriptDef, unsigned short flags) // FUNCTION: SHH 0x104b1a50
{
	pScriptDef->Prop_AddSnd("Sound", "", "", mszCueAndSoundBankName, flags)->nSlayEdPropType |= 2;
	pScriptDef->Prop_AddBool("3D ?", mbIs3D, 0)->SetHelpText("Whether the sound is 3D positioned and spatializes to the objects position, or whether it just plays 2D.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddBool("Sound Moves ?", mbSoundMoves, 0)->SetHelpText("If the sound is 3D positioned whether it will move or not.")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddIGrp_("3D Audio Parameters", m_EmitterParams, 0, __FILE__, __LINE__);
}

// Does nothing; a sound draws nothing in the editor.
void GSound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& __formal) // FUNCTION: SHH 0x104b1b30
{
}

// Moves a running fade on, stopping the sound after a fade-out, and lets a 3D sound follow its object.
void GSound::Update(float fElapsed) // FUNCTION: SHH 0x104b1b40
{

	if (m_pFadeCtrl &&

		m_pFadeCtrl->GetState() != TSoundFadeCtrl::FCS_READY &&

		IsPlaying())
	{
		if (m_pFadeCtrl->Update(fElapsed) == TSoundFadeCtrl::FCS_FADED_OUT)
		{
			Stop();
			m_pFadeCtrl->Reset();
		}
		else
		{







			SetVolume(m_pFadeCtrl->GetVolume());
		}
	}
	if (mbIs3D && mbSoundMoves && IsPlaying() && mObjectId)
	{
		IObject* pObject = TGO::GetObject(mObjectId, false);
		if (pObject)
		{
			TSoundAPI::GetSingleton()->SetSoundEmitterPosition(mHandle, pObject->GetSoundPosition(TSoundAPI::GetSingleton()->GetListenerMatrix(), this));
		}
	}

}

// Adds the name of the linked object to the text while the sound is playing. No volume is added.
void GSound::GetDebugVolumeString(TString& str) // FUNCTION: SHH 0x104b1c50
{
	if (IsPlaying() || IsPaused())
	{
		IObject* pObject = TGO::GetObject(mObjectId, false);
		if (pObject)
		{
			TString objectName(pObject->m_instanceName.ToCharPtr());
			str.Append(objectName);
		}
	}






}

// Starts the sound. For a 3D sound without object or position, warns and returns false, but it still plays.
bool GSound::Play() // FUNCTION: SHH 0x104b1cf0
{
	if (IsValid() &&

		TSoundAPI::GetSingleton()->Play(mHandle, mszSoundBankName, mszCueName, 0, true))
	{
		if (Is3D())
		{

			if (mObjectId)
			{
				IObject* pObject = TGO::GetObject(mObjectId, false);
				if (pObject)
				{
					TSoundAPI::GetSingleton()->SetSoundEmitterPosition(mHandle, pObject->GetSoundPosition(TSoundAPI::GetSingleton()->GetListenerMatrix(), this));
					TSoundAPI::GetSingleton()->SetSoundEmitterParams(mHandle, m_EmitterParams);
				}
			}




			else if (!mbPositionInitialised)
			{
				Warning(WARNING_Audio, TString("<SOUND> ERROR trying to play 3d sound with no position"));
				return false;
			}
		}



		if (m_pFadeCtrl)
			SetVolume(m_pFadeCtrl->GetVolume());

		return true;
	}


	return false;
}


// Starts the sound at the given volume, from 0 to 1. A fade control, if one is set, replaces that volume with
// its own at once. Returns true if the sound was prepared, even if the cue can't be created or the linked
// object is gone; in the last case nothing is played.
bool GSound::Play(float fVolume) // FUNCTION: SHH 0x104b1ed0
{
	if (IsValid())
	{
		if (Is3D())
		{
			if (mObjectId)
			{
				IObject* pObject = TGO::GetObject(mObjectId, false);
				if (pObject)
				{
					TSoundAPI::GetSingleton()->Play(mHandle, mszCueName, &pObject->GetSoundPosition(TSoundAPI::GetSingleton()->GetListenerMatrix(), this), fVolume);
				}
			}
			else TSoundAPI::GetSingleton()->Play(mHandle, mszCueName, fVolume);



		}
		else
		{
			TSoundAPI::GetSingleton()->Play(mHandle, mszCueName, fVolume);
		}

		if (m_pFadeCtrl && TSoundAPI::GetSingleton()->IsValidSoundHandle(mHandle))
			SetVolume(m_pFadeCtrl->GetVolume());

		return true;
	}

	return false;
}

// Plays the sound from its start, playing or not. A fade control, if set, replaces fVolume (0 to 1).
bool GSound::Restart(float fVolume) // FUNCTION: SHH 0x104b2010
{
	if (TSoundAPI::GetSingleton()->Restart(mHandle, mszCueName, fVolume))
	{
		if (Is3D())
		{

			if (mObjectId)
			{
				IObject* pObject = TGO::GetObject(mObjectId, false);
				if (pObject)
				{
					TSoundAPI::GetSingleton()->SetSoundEmitterPosition(mHandle, pObject->GetSoundPosition(TSoundAPI::GetSingleton()->GetListenerMatrix(), this));
					TSoundAPI::GetSingleton()->SetSoundEmitterParams(mHandle, m_EmitterParams);
				}
			}




			else if (!mbPositionInitialised)
			{
				Warning(WARNING_Audio, TString("<SOUND> ERROR trying to play 3d sound with no position"));
				return false;
			}
		}



		if (m_pFadeCtrl)
			SetVolume(m_pFadeCtrl->GetVolume());

		return true;
	}

	return false;
}
// Sets whether the sound has a place in the world. Switching it off leaves a playing sound where it is.
void GSound::Set3D(const bool bIs3D) // FUNCTION: SHH 0x104b21d0
{
	mbIs3D = bIs3D;
	if (IsValid())
		TSoundAPI::GetSingleton()->Set3D(mHandle, bIs3D);



}

// Moves a started sound to a place, which the next start forgets. Only warns if it has a linked object.
void GSound::Set3DPosition(const TMatrix4& position) // FUNCTION: SHH 0x104b2210 // The warning expression emits a different set of temporaries.
{
	if (TSoundAPI::GetSingleton()->IsValidSoundHandle(mHandle))
	{
		if (mObjectId)
		{
			Warning(WARNING_Audio, TString("<SOUND> WARNING Trying to set the 3d position of a GSound object linked to an IObject"));
		}
		else
		{
			mbPositionInitialised = true;
			TSoundAPI::GetSingleton()->SetSoundEmitterPosition(mHandle, position);
		}
	}
}

// Forgets the sound that was started last, without stopping it, so that Play() works again.
void GSound::InvalidateHandle() // FUNCTION: SHH 0x104b2320
{
	mHandle = TSoundAPI::GetSingleton()->PrepareSound(mszSoundBankName, mszCueName, mbIs3D);
}

// Returns how many seconds of the sound have been heard. Can be slightly negative at the start.
float GSound::GetElapsedTimeSincePlay() // FUNCTION: SHH 0x104b2360
{
	return TSoundAPI::GetSingleton()->GetPlayOffset(mHandle);
}

// Returns true once the sound is prepared or started. It may have finished playing since.
bool GSound::IsValid() const // FUNCTION: SHH 0x104b2380
{
	return TSoundAPI::GetSingleton()->IsValidSoundHandle(mHandle);
}

// Stops the sound and ends its fade. The next start still uses the last volume of the fade.
void GSound::Stop() // FUNCTION: SHH 0x104b23a0
{
	TSoundAPI::GetSingleton()->StopSound(mHandle, 0);
	if (m_pFadeCtrl)
		m_pFadeCtrl->Reset();
}

// Returns true while the sound is playing.
bool GSound::IsPlaying() // FUNCTION: SHH 0x104b23e0
{
	return TSoundAPI::GetSingleton()->IsSoundPlaying(mHandle);
}

// Returns true if the sound was started but has no data to play yet.
bool GSound::IsPreparing() // FUNCTION: SHH 0x104b2400
{
	return TSoundAPI::GetSingleton()->IsSoundPreparing(mHandle);
}

// Always returns false, because a single sound can't be paused.
bool GSound::IsPaused() // FUNCTION: SHH 0x104b2420
{
	return TSoundAPI::GetSingleton()->IsSoundPaused(mHandle);
}

// Returns true if the sound still exists and is stopped. False for a sound that was never started.
bool GSound::IsStopped() // FUNCTION: SHH 0x104b2440
{
	return TSoundAPI::GetSingleton()->IsSoundStopped(mHandle);
}

// Sets the volume of the sound that was started last, from 0 to 1.
void GSound::SetVolume(float fVolume) // FUNCTION: SHH 0x104b2460
{
	if (IsValid())
		TSoundAPI::GetSingleton()->SetSoundVolume(mHandle, fVolume);


}

// Sets the object that fades the sound, or null for none. The sound does not delete it.
void GSound::SetFadeControl(TSoundFadeCtrl* pFadeCtrl) // FUNCTION: SHH 0x104b24a0
{
	m_pFadeCtrl = pFadeCtrl;
}


// Sets the sound as "bank@cue" for the next Init(), which ignores it if other names are already set.
void GSound::SetCueAndSoundBankName(const char* szCueAndSoundBankName) // FUNCTION: SHH 0x104b24c0
{
	mszCueAndSoundBankName.Set(szCueAndSoundBankName);
}


// Starts ready for a fade, with full volume and the equal power curve.
TSoundFadeCtrl::TSoundFadeCtrl() // FUNCTION: SHH 0x104b24e0
{
	m_Type = FT_EQUALPOWER;
	m_fDuration = 0.0f;
	m_fVolume = 1.0f;
	m_fMultiplier = 1.0f;
	Reset();
}

// Ends any fade and gets ready for a new one. Keeps the last volume, which is 0 after a fade-out.
void TSoundFadeCtrl::Reset() // FUNCTION: SHH 0x104b2530
{
	m_State = FCS_READY;
	m_fElapsed = 0.0f;
	m_fMultiplier = 1.0f;
}

// Starts a fade over fDuration seconds. If one is running already, goes on from its current volume.
void TSoundFadeCtrl::BeginFade(float fDuration, TSoundFadeCtrl::FadeType Type, bool bFadeOut) // FUNCTION: SHH 0x104b2570
{
	ASSERT(fDuration > 0.0f);
	if (fDuration > 0.0f)
	{
		m_Type = Type;
		m_fDuration = fDuration;

		if (bFadeOut)
		{
			if ((m_State == FCS_FADING_IN || m_State == FCS_FADING_OUT) && m_fElapsed > 0.0f)
				CalcFadeOutTimeOffset();
			else
			{
				m_fElapsed = 0.0f;
				m_fVolume = 0.0f;
			}
			m_State = FCS_FADING_OUT;
		}
		else
		{
			if ((m_State == FCS_FADING_IN || m_State == FCS_FADING_OUT) && m_fElapsed > 0.0f)
				CalcFadeInTimeOffset();
			else
			{
				m_fElapsed = 0.0f;
				m_fVolume = 1.0f;
			}
			m_State = FCS_FADING_IN;
		}
	}






}

// Moves the fade on and returns its state: FCS_READY after a fade-in, FCS_FADED_OUT after a fade-out.
TSoundFadeCtrl::FadeCtrlState TSoundFadeCtrl::Update(float fTimeElapsed) // FUNCTION: SHH 0x104b26a0
{
	if (m_State == FCS_FADING_OUT || m_State == FCS_FADING_IN)
	{
		if (m_fDuration > 0.0f)
		{
			m_fElapsed += fTimeElapsed;
			if (m_fElapsed >= m_fDuration)
				m_fElapsed = m_fDuration;
			else if (m_fElapsed < 0.0f)
				m_fElapsed = 0.0f;

			float fFadeAmount = m_fElapsed / m_fDuration;
			if (m_State == FCS_FADING_IN)
			{
				CalcFadeInVolume(fFadeAmount);
				if (fFadeAmount == 1.0f)
					m_State = FCS_READY;
			}
			else if (m_State == FCS_FADING_OUT)
			{
				CalcFadeOutVolume(fFadeAmount);
				if (fFadeAmount == 1.0f)
					m_State = FCS_FADED_OUT;
			}
		}
		else
			Reset();
	}
	return m_State;






}






// Finds the moment in a fade-in that has the current volume, so that a fade can turn around without a jump.
void TSoundFadeCtrl::CalcFadeInTimeOffset() // FUNCTION: SHH 0x104b27e0
{
	float fFadeAmount;

	switch (m_Type)
	{

	case FT_EQUALPOWER:
		fFadeAmount = MASin(m_fVolume) / static_cast<double>(FADE_HALF_PI);
		break;


	default:
		fFadeAmount = m_fVolume;
	}

	m_fElapsed = static_cast<double>(fFadeAmount) * m_fDuration;
}


// Finds the moment in a fade-out that has the current volume, so that a fade can turn around without a jump.
void TSoundFadeCtrl::CalcFadeOutTimeOffset() // FUNCTION: SHH 0x104b2850
{
	float fFadeAmount;

	switch (m_Type)
	{

	case FT_EQUALPOWER:
		fFadeAmount = MACos(m_fVolume) / static_cast<double>(FADE_HALF_PI);
		break;


	default:
		fFadeAmount = 1.0 - m_fVolume;
	}

	m_fElapsed = static_cast<double>(fFadeAmount) * m_fDuration;
}






// Sets the volume for a point in a fade-in, from 0 (start) to 1 (end). The equal power curve is a quarter of a
// sine wave; the other type is a straight line.
void TSoundFadeCtrl::CalcFadeInVolume(float fFadeAmount) // FUNCTION: SHH 0x104b28d0
{
	switch (m_Type)
	{
	case FT_EQUALPOWER:
		m_fVolume = sin(fFadeAmount * FADE_HALF_PI);
		break;
	default:
		m_fVolume = fFadeAmount;
		break;
	}


}


// Sets the volume for a point in a fade-out, from 0 (start) to 1 (end), on a cosine curve for equal power or
// else on a straight line.
void TSoundFadeCtrl::CalcFadeOutVolume(float fFadeAmount) // FUNCTION: SHH 0x104b2920
{
	switch (m_Type)
	{
	case FT_EQUALPOWER:
		m_fVolume = cos(fFadeAmount * FADE_HALF_PI);
		break;
	default:
		m_fVolume = 1.0f - fFadeAmount;
		break;
	}


}
