#ifndef SHV_TALEXFLASHLIGHT_H
#define SHV_TALEXFLASHLIGHT_H

#include "SHV_TFlashlight.h"

struct TXMLPropertyFormatter;

struct TAlexFlashlight : public TFlashlight
{
	enum ENUM_MODE
	{
		MODE_NORMAL = 0,
		MODE_REACTION = 1,
		MODE_PRECISION = 2,
		MODE_STALK = 3,
	};

	TAlexFlashlight() : m_eTargetMode(MODE_NORMAL) {}
	TAlexFlashlight::ENUM_MODE TargetMode() const;
	void SetTargetModeNormal();
	void SetTargetModeReaction();
	void SetTargetModePrecision();
	void SetTargetModeStalk();
	virtual void XML_Serialize(TXMLPropertyFormatter& f) { TFlashlight::XML_Serialize(f); }

private:
	TAlexFlashlight::ENUM_MODE m_eTargetMode;
};

#endif
