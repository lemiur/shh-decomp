#include "IAudioFermata.h"
#include "InstanceManager.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "ILevelProperties.h"
#include "../IAudioBound.h"
#include "../IAudioManager.h"
#include "StdDynArray.hpp"






















INSTANCE_IMPLEMENT(IAudioFermata, IAudio) // FUNCTION: SHH 0x104b5b40 // FUNCTION: SHH 0x104b5b50 // FUNCTION: SHH 0x104b5b60 // FUNCTION: SHH 0x104b5b70 // FUNCTION: SHH 0x104b5b80



IAudioFermata::IAudioFermata() : m_fVelocity(0.001f) // FUNCTION: SHH 0x104b5bc0
{
}


IAudioFermata::~IAudioFermata() // FUNCTION: SHH 0x104b5c00
{
}


bool IAudioFermata::Init() // FUNCTION: SHH 0x104b5c20
{
	if (IObject::Init())
	{
		IAudioManager::GetSingleton()->Register(this);
		if (m_triggerType == ATT_BOUND_TRIGGERED)
		{
			for (unsigned int i = 0; i < mBoundList.Length(); ++i)
			{
				IAudioBound* pAudioBound = rtti_cast<IAudioBound>(mBoundList.At(i).GetPtr());
				if (pAudioBound)
				{
					mAudioBoundList.Add(pAudioBound);
				}
			}
		}
		return true;
	}
	return false;

}


void IAudioFermata::SlayEd_Init() // FUNCTION: SHH 0x104b5d40
{
	Init();
	ILevelProperties::GetGlobalInstance()->GetSoundCategory(mSound.GetSoundBankName(), mSound.GetCueName(), m_soundCategory);




}


void IAudioFermata::Prop_Serialize() // FUNCTION: SHH 0x104b5d80
{
	TScriptDef* pDef = GetClassScriptDef();
	pDef->Prop_AddFlt("Velocity", m_fVelocity, 0, 0.0f, 0.1f)->SetHelpText("The speed at which attenuation occurs.  The higher the number, the faster the attenuation.");
	IAudio::Prop_Serialize();



}


void IAudioFermata::Trigger() // FUNCTION: SHH 0x104b5de0
{
	if (!m_bIsTriggered)
	{
		m_bIsTriggered = true;
		TSoundAPI::GetSingleton()->StartFermata(m_fVelocity);
	}

}


void IAudioFermata::UnTrigger() // FUNCTION: SHH 0x104b5e20
{
	if (m_bIsTriggered)
	{
		m_bIsTriggered = false;
		TSoundAPI::GetSingleton()->StopFermata();
	}

}


void IAudioFermata::Ghost() // FUNCTION: SHH 0x104b5e50
{
	m_bDisabled = true;
}


void IAudioFermata::UnGhost() // FUNCTION: SHH 0x104b5e70
{
	m_bDisabled = false;
}


void IAudioFermata::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104b5e90
{
	IAudio::SlayEd_QueryDrawInfo(dList);


}


void IAudioFermata::UpdateTriggers(float fElapsed) // FUNCTION: SHH 0x104b5eb0
{
	if (m_triggerType != ATT_EVENT_TRIGGERED && !m_bDisabled)
	{



		bool bTrigger = false;
		switch (m_triggerType)
		{
		case ATT_BOUND_TRIGGERED:
			for (unsigned int i = 0; i < mAudioBoundList.Length(); ++i)
			{
				if (IAudioManager::GetSingleton()->IsBoundTriggered(mAudioBoundList.At(i).GetPtr()))
				{
					bTrigger = true;
					break;
				}
			}
			break;
		}

		if (bTrigger != m_bLastTriggerState)
		{
			if (bTrigger)
			{
				Trigger();
			}
			else
			{
				UnTrigger();
			}
			m_bLastTriggerState = bTrigger;
		}


	}
}

void IAudioFermata::DisplayDebugInfo() // STUB: SHH 0x104b5fb0 // Retail materializes the bound-instance validity test with a different instruction sequence.
{
	switch (m_triggerType)
	{
	case ATT_BOUND_TRIGGERED:
		for (unsigned int i = 0; i < mBoundList.Length(); ++i)
		{
			if (mBoundList.At(i).GetPtr())
			{
				IAudioBound* pAudioBound = rtti_cast<IAudioBound>(mBoundList.At(i).GetPtr());
				if (pAudioBound)
				{
					pAudioBound->DisplayDebugInfo();
				}
			}
		}
		break;
	}
}


void IAudioFermata::SlayEd_Link(IInstance* pInstance) // FUNCTION: SHH 0x104b6080
{
	IAudioBound* pAudioBound = rtti_cast<IAudioBound>(pInstance);
	if (pAudioBound)
	{
		if (!mBoundList.Contains(pAudioBound))
		{
			mBoundList.Add(pAudioBound);
		}
	}

}


void IAudioFermata::SetVolume(float fVolume) // FUNCTION: SHH 0x104b6180
{

}




// Compiler-generated in this object:
// FUNCTION: SHH 0x104b6470 ??_EIAudioFermata@@UAEPAXI@Z
// FUNCTION: SHH 0x104b6800 ??_G?$TScriptDefTemplate@UIAudioFermata@@@@UAEPAXI@Z





// FUNCTION: SHH 0x104b64b0 ?CreateInstance@?$TScriptDefTemplate@UIAudioFermata@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104b6630 ?GetTypeInfo@?$TScriptDefTemplate@UIAudioFermata@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104b6660 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAudioFermata@@@@MAEPAUIInstance@@XZ
