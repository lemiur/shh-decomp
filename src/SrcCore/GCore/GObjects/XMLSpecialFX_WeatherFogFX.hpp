#ifndef XMLSPECIALFX_WEATHERFOGFX_HPP
#define XMLSPECIALFX_WEATHERFOGFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherFog.h"

struct TWeatherFogFX : public TXMLSpecialFX
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	TWeatherFogFX();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	TRndWeatherFog::Settings m_Settings;
};

#endif
