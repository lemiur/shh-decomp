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


bool GSound::Init(const char* szSoundBankName, const char* szCueName) // FUNCTION: SHH 0x104b12a0
{
	mszSoundBankName.Set(szSoundBankName);
	mszCueName.Set(szCueName);
	return Init();
}


bool GSound::Init(TScriptDef* pObjectScriptDef, const char* szCueName) // FUNCTION: SHH 0x104b12e0
{
	TString cueName(szCueName);
	return Init(pObjectScriptDef, cueName);
}


bool GSound::Init(TScriptDef* pObjectScriptDef, const TString& szCueName) // FUNCTION: SHH 0x104b1350
{
	if (!pObjectScriptDef || szCueName.IsEmpty())
		return false;
	TString szSoundBankName;
	return Init(*szSoundBankName, *szCueName);

}


bool GSound::Init(const TString& szCueName) // FUNCTION: SHH 0x104b1400
{
	if (szCueName.IsEmpty())
		return false;
	TString szSoundBankName;
	return Init(*szSoundBankName, *szCueName);

}


// bool GSound::Init() // STUB: SHH 0x104b14b0 // Needs the retail control flow and member operations.
// {























































// }


void GSound::LinkToObject(int objectID) // FUNCTION: SHH 0x104b1a30
{
	mObjectId = objectID;
	Set3D(true);
}


// void GSound::Prop_Serialize(TScriptDef* pScriptDef, unsigned short flags) // STUB: SHH 0x104b1a50 // Needs the retail control flow and member operations.
// {




// }


void GSound::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& __formal) // FUNCTION: SHH 0x104b1b30
{
}


// void GSound::Update(float fElapsed) // STUB: SHH 0x104b1b40 // Needs the retail control flow and member operations.
// {

































// }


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


// bool GSound::Play() // STUB: SHH 0x104b1cf0 // Needs the retail control flow and member operations.
// {





































// }





// bool GSound::Play(float fVolume) // STUB: SHH 0x104b1ed0 // Needs the retail control flow and member operations.
// {





























// }


// bool GSound::Restart(float fVolume) // STUB: SHH 0x104b2010 // Needs the retail control flow and member operations.
// {


































// }

void GSound::Set3D(const bool bIs3D) // FUNCTION: SHH 0x104b21d0
{
	mbIs3D = bIs3D;
	if (IsValid())
		TSoundAPI::GetSingleton()->Set3D(mHandle, bIs3D);



}


void GSound::Set3DPosition(const TMatrix4& position) // STUB: SHH 0x104b2210 // The warning expression emits a different set of temporaries.
{
	if (TSoundAPI::GetSingleton()->IsValidSoundHandle(mHandle))
	{
		if (mObjectId)
		{
			Warning(WARNING_Audio, TErrorString(TString("<SOUND> WARNING Trying to set the 3d position of a GSound object linked to an IObject")));
		}
		else
		{
			mbPositionInitialised = true;
			TSoundAPI::GetSingleton()->SetSoundEmitterPosition(mHandle, position);
		}
	}
}


void GSound::InvalidateHandle() // FUNCTION: SHH 0x104b2320
{
	mHandle = TSoundAPI::GetSingleton()->PrepareSound(mszSoundBankName, mszCueName, mbIs3D);
}


float GSound::GetElapsedTimeSincePlay() // FUNCTION: SHH 0x104b2360
{
	return TSoundAPI::GetSingleton()->GetPlayOffset(mHandle);
}


bool GSound::IsValid() const // FUNCTION: SHH 0x104b2380
{
	return TSoundAPI::GetSingleton()->IsValidSoundHandle(mHandle);
}


void GSound::Stop() // FUNCTION: SHH 0x104b23a0
{
	TSoundAPI::GetSingleton()->StopSound(mHandle, 0);
	if (m_pFadeCtrl)
		m_pFadeCtrl->Reset();
}


bool GSound::IsPlaying() // FUNCTION: SHH 0x104b23e0
{
	return TSoundAPI::GetSingleton()->IsSoundPlaying(mHandle);
}


bool GSound::IsPreparing() // FUNCTION: SHH 0x104b2400
{
	return TSoundAPI::GetSingleton()->IsSoundPreparing(mHandle);
}


bool GSound::IsPaused() // FUNCTION: SHH 0x104b2420
{
	return TSoundAPI::GetSingleton()->IsSoundPaused(mHandle);
}


bool GSound::IsStopped() // FUNCTION: SHH 0x104b2440
{
	return TSoundAPI::GetSingleton()->IsSoundStopped(mHandle);
}


void GSound::SetVolume(float fVolume) // FUNCTION: SHH 0x104b2460
{
	if (IsValid())
		TSoundAPI::GetSingleton()->SetSoundVolume(mHandle, fVolume);


}


void GSound::SetFadeControl(TSoundFadeCtrl* pFadeCtrl) // FUNCTION: SHH 0x104b24a0
{
	m_pFadeCtrl = pFadeCtrl;
}



void GSound::SetCueAndSoundBankName(const char* szCueAndSoundBankName) // FUNCTION: SHH 0x104b24c0
{
	mszCueAndSoundBankName.Set(szCueAndSoundBankName);
}



TSoundFadeCtrl::TSoundFadeCtrl() // FUNCTION: SHH 0x104b24e0
{
	m_Type = FT_EQUALPOWER;
	m_fDuration = 0.0f;
	m_fVolume = 1.0f;
	m_fMultiplier = 1.0f;
	Reset();
}


void TSoundFadeCtrl::Reset() // FUNCTION: SHH 0x104b2530
{
	m_State = FCS_READY;
	m_fElapsed = 0.0f;
	m_fMultiplier = 1.0f;
}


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







void TSoundFadeCtrl::CalcFadeInTimeOffset() // STUB: SHH 0x104b27e0 // VC8 reserves eight fewer stack bytes than retail.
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



void TSoundFadeCtrl::CalcFadeOutTimeOffset() // STUB: SHH 0x104b2850 // VC8 reserves eight fewer stack bytes than retail.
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
