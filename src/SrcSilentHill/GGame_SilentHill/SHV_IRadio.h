#ifndef SHV_IRADIO_H
#define SHV_IRADIO_H

#include "IEntity.h"
#include "../../SrcCore/GCore/GSound.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"


















struct ISilentHillRadioControl : public IEntity
{
	INSTANCE_DECLARE(ISilentHillRadioControl, IEntity, true) // FUNCTION: SHH 0x10dd8610 // FUNCTION: SHH 0x10dd8640 // FUNCTION: SHH 0x10dd86d0 // FUNCTION: SHH 0x10dd8700 // FUNCTION: SHH 0x10dd8720

	ISilentHillRadioControl();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
};

struct ISilentHillRadio : public IEntity
{
	static float s_globalRadioVolume;
	static bool s_bToggledOn;

	INSTANCE_DECLARE(ISilentHillRadio, IEntity, false) // FUNCTION: SHH 0x10dd8770 // FUNCTION: SHH 0x10dd87a0 // FUNCTION: SHH 0x10dd8830 // FUNCTION: SHH 0x10dd8860 // FUNCTION: SHH 0x10dd8880

	ISilentHillRadio();
	virtual ~ISilentHillRadio();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);

protected:
	bool CheckRadioVariable() const;
	void GetNearbyNightmareCharacterList(TArray<IInstancePtr<IObject> >& dNightmareCharacterList) const;
	void GetNearbyRadioControlList(TArray<IInstancePtr<IObject> >& dRadioControlList) const;
	float GetVolumeIntensity(const TArray<IInstancePtr<IObject> >& dMonsterList) const;

private:
	GSound m_radioSound;
	float m_countdownUntilNextPoll;
	float m_currentVolume;
	bool m_bInitialized;
};

#endif
