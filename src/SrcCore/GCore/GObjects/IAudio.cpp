#include "IAudio.h"

#include "InstanceManager.h"
#include "../IAudioManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "../IAudioBound.h"
#include "StdRTTI.h"
#include "ILevelProperties.h"
#include "TInstRenderData.h"

// GLOBAL: SHH 0x118e4e00
const char* g_pAudioTriggerTypeName[] =
{
	"Bound Triggered",
	"Event Triggered",
	0
};

// GLOBAL: SHH 0x118e4e0c
const char* g_FadeTypeNameList[] =
{
	"Linear",
	"Equal-Power",
	0
};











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

bool IAudio::Init() // FUNCTION: SHH 0x104b3230
{

	if (mSound.Init())
	{

		if (mSound.Is3D())
		{
			mSound.LinkToObject(GetID());
		}


		if (m_fFadeInTime > 0.0 || m_fFadeOutTime > 0.0)
		{
			mSound.SetFadeControl(&m_FadeCtrl);
		}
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
	}
	return false;
}

void IAudio::SlayEd_Init() // FUNCTION: SHH 0x104b33e0
{

	Init();

	ILevelProperties::GetGlobalInstance()->GetSoundCategory(mSound.GetSoundBankName(), mSound.GetCueName(), m_soundCategory);

}


void IAudio::Prop_Serialize() // FUNCTION: SHH 0x104b3420
{
	TScriptDef* pScriptDef = GetClassScriptDef();

	mSound.Prop_Serialize(pScriptDef, 0);
	pScriptDef->Prop_AddDrp("Trigger Type", (unsigned int&)m_triggerType, 0, g_pAudioTriggerTypeName, 2)->SetHelpText("How the audio is managed and triggered. zone triggered triggers when camera enters the same zone (usually only used for ambience), event triggered triggers when receiving a trigger event (music nearly always uses this)")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddInstPtrList("Bounds", mBoundList, 10, 0);


	pScriptDef->Prop_AddFlt("Fade-In Duration", m_fFadeInTime, 0, -1e38f, 1e38f);
	pScriptDef->Prop_AddDrp("Fade-In Type", m_FadeInType, 0, g_FadeTypeNameList, 2);
	pScriptDef->Prop_AddFlt("Fade-Out Duration", m_fFadeOutTime, 0, -1e38f, 1e38f);
	pScriptDef->Prop_AddDrp("Fade-Out Type", m_FadeOutType, 0, g_FadeTypeNameList, 2);

	pScriptDef->Prop_AddFlt("Volume", m_fVolume, 0, 0.0f, 1.0f)->SetHelpText("An attenuation parameter for this IAudio object.  1.0 plays the sound at normal volume and 0.0 plays it silently.");


	IObject::Prop_Serialize();
}


void IAudio::Trigger() // FUNCTION: SHH 0x104b3590
{
	if (!m_bIsTriggered)
	{
		m_bIsTriggered = true;



		if (m_fFadeInTime > 0.0)
		{

			m_FadeCtrl.BeginFade(m_fFadeInTime, static_cast<TSoundFadeCtrl::FadeType>(m_FadeInType), false);
		}




		if (!mSound.IsPlaying())
		{
			if (m_fFadeInTime > 0.0)
			{
				m_FadeCtrl.m_fMultiplier = m_fVolume;
				mSound.Play(0.0f);
			}
			else
			{
				mSound.Play(m_fVolume);
			}
		}
	}
	else { mSound.Restart(m_fVolume); }
}


void IAudio::UnTrigger() // FUNCTION: SHH 0x104b3680
{

	if (m_bIsTriggered)
	{
		m_bIsTriggered = false;

		if (mSound.IsPlaying())
		{
			if (m_fFadeOutTime > 0.0)
			{
				m_FadeCtrl.BeginFade(m_fFadeOutTime, static_cast<TSoundFadeCtrl::FadeType>(m_FadeOutType), true);
			}
			else
			{
				mSound.Stop();
			}
		}
	}
}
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



void IAudio::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // STUB: SHH 0x104b3750 // 663/663 bytes; retail frame is 0x70 vs ours 0x74 (4-byte gap before first At(i)).
{
	dList.Add(new TInstRenderDataSprite(m_soundCategory, 32.0f));
	if (m_triggerType == ATT_BOUND_TRIGGERED)
	{
		for (unsigned int i = 0; i < mBoundList.Length(); ++i)
		{
			if (mBoundList.At(i) != NULL)
			{
				dList.Add(new TInstRenderDataLink(this, mBoundList.At(i), TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
			}
		}
	}
	mSound.SlayEd_QueryDrawInfo(dList);
	IEntity::SlayEd_QueryDrawInfo(dList);
}









void IAudio::UpdateTriggers(float fElapsed) // FUNCTION: SHH 0x104b39f0
{
	if (m_bIsTriggered && mSound.IsStopped())
		UnTrigger();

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

		if (bTrigger != m_bLastTriggerState && mSound.IsValid())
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








void IAudio::DisplayDebugInfo() // FUNCTION: SHH 0x104b3b40
{
	if (mSound.IsValid())
	{
		switch (m_triggerType)
		{
		case ATT_BOUND_TRIGGERED:
			for (unsigned int i = 0; i < mBoundList.Length(); ++i)
			{
				if (mBoundList.At(i) != NULL)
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
}



void IAudio::SlayEd_Link(IInstance* pInstance) // FUNCTION: SHH 0x104b3c20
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
// FUNCTION: SHH 0x104b46f0 ??$rtti_cast@UIAudioBound@@@@YAPAUIAudioBound@@PAUTRTTI@@@Z
template IAudioBound* rtti_cast<IAudioBound>(TRTTI*);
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
