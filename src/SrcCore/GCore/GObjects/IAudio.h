#ifndef IAUDIO_H
#define IAUDIO_H

#include "IEntity.h"
#include "../GSound.h"
#include "../IInstancePtr.hpp"

struct IAudioBound;

struct IAudio : public IEntity
{
	enum EAudioTriggerType
	{
		ATT_BOUND_TRIGGERED = 0,
		ATT_EVENT_TRIGGERED = 1
	};

	INSTANCE_DECLARE(IAudio, IEntity, true) // FUNCTION: SHH 0x104b40d0 // FUNCTION: SHH 0x104b4100 // FUNCTION: SHH 0x104b4190 // FUNCTION: SHH 0x104b41c0 // FUNCTION: SHH 0x104b41e0
	IAudio();
	virtual ~IAudio();
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Ghost();
	virtual void UnGhost();
	bool IsSelected();
	bool IsDisabled() const;
	void Enable();
	void Disable();
	virtual void UpdateTriggers(float fElapsed);
	virtual void DisplayDebugInfo();
	GSound& GetSound();
	void SetVolume(float fVolume);
	void StopSound();
	virtual void SlayEd_Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void SlayEd_Select(bool bSelected) { m_bSelected = bSelected; } // FUNCTION: SHH 0x104b41f0
	virtual void SlayEd_Link(IInstance* pInstance);

protected:
	TString m_soundCategory; // PC only, used by SlayEd_Init.
	GSound mSound;
	TArray<IInstancePtr<IObject> > mBoundList;
	TArray<TString> m_strBoundList;
	TArray<IInstancePtr<IAudioBound> > mAudioBoundList;
	EAudioTriggerType m_triggerType;
	bool m_bLastTriggerState;
	bool m_bDisabled;
	bool m_bSelected;
	bool m_bIsTriggered;
	float m_fFadeInTime;
	unsigned int m_FadeInType;
	float m_fFadeOutTime;
	unsigned int m_FadeOutType;
	TSoundFadeCtrl m_FadeCtrl;
	float m_fVolume;
};

#endif
