#ifndef IAUDIOSETVOLUME_H
#define IAUDIOSETVOLUME_H

#include "GObjects/IEntity.h"














struct IAudioSetVolume : public IEntity
{
	INSTANCE_DECLARE(IAudioSetVolume, IEntity, true)

	enum eSetType
	{
		IAUDIO_INSTANCE = 0,
		XACT_CATEGORY = 1
	};

	IAudioSetVolume() : mfTriggerVolume(0.0f), mfUnTriggerVolume(-96.0f), mfTriggerRampTime(0.0f), mfUnTriggerRampTime(0.0f) {}
	virtual ~IAudioSetVolume() {}
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void SlayEd_Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual bool SlayEd_IsLinkable() const { return true; }
	virtual void SlayEd_Link(IInstance* pInstance);
	virtual void Prop_Serialize();

protected:
	float mfTriggerVolume;
	float mfUnTriggerVolume;
	float mfTriggerRampTime;
	float mfUnTriggerRampTime;
	TArray<IInstancePtr<IObject> > mSoundList;
};

#endif
