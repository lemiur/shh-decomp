#ifndef SHV_ISILENTHILLSTREAMTRIGGER_H
#define SHV_ISILENTHILLSTREAMTRIGGER_H

#include "ITrigger.h"
#include "StdIDString.hpp"

struct IStreamGroup;

enum StreamTriggerState
{
	STS_None,
	STS_FadingOut,
	STS_PreLoading,
	STS_Loading,
	STS_PostLoading,
	STS_FadingIn,
	STS_Count
};

struct ISilentHillStreamTrigger : public ITrigger
{
	INSTANCE_DECLARE(ISilentHillStreamTrigger, ITrigger, true) // FUNCTION: SHH 0x10ee1850 // FUNCTION: SHH 0x10ee1880 // FUNCTION: SHH 0x10ee1920 // FUNCTION: SHH 0x10ee1950 // FUNCTION: SHH 0x10ee1970
	ISilentHillStreamTrigger();
	virtual bool Init();
	virtual void Trigger();
	virtual void Tick(const TGTickParams& params);
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	int GetStreamGroupIndex() const;

protected:
	void StartFadeOut();
	void StartStreamGroupPreLoading();
	void StartStreamGroupLoading();
	void StartStreamGroupPostLoading();
	void StartFadeIn();
	void FinishProcess();

private:
	TArray<IInstancePtr<IObject> > m_dTriggerWhenComplete;
	TArray<IInstancePtr<IObject> > m_dTriggerWhenFadeOutComplete;
	TArray<IInstancePtr<IObject> > m_dTriggerWhenStart;
	IInstancePtr<IStreamGroup> m_pCurrentStreamGroup;
	IInstancePtr<IStreamGroup> m_pInitialStreamGroup;
	TArray<IInstancePtr<IStreamGroup> > m_dAdditionalStreamGroups;
	short m_iCurrentGroupIndex;
	float m_elapsedSinceStateChange;
	StreamTriggerState m_eState;
	TIDString m_fadeOutControllerName;
	TIDString m_fadeInControllerName;
};

#endif
