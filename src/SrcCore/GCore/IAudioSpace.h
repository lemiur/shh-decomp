#ifndef IAUDIOSPACE_H
#define IAUDIOSPACE_H

#include "GObjects/IEntity.h"
#include "StdIDString.hpp"













struct IAudioSpace : public IEntity
{
	INSTANCE_DECLARE(IAudioSpace, IEntity, true)

	IAudioSpace();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Prop_Serialize();
	virtual void Trigger();

protected:
	TIDString m_ReverbPreset;
	TArray<TIDString> m_dReverbPresets;
	bool unk24C;
};

#endif
