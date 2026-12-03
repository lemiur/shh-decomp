#ifndef XMLSPECIALFX_WEATHERSNOWFX_HPP
#define XMLSPECIALFX_WEATHERSNOWFX_HPP

#include "XMLSpecialFXObjects.h"

struct TWeatherSnowFX : public TXMLSpecialFX
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	TWeatherSnowFX();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	bool m_enableFog;
	float m_intensity;
	float m_intensityMin;
	float m_changeTimeMin;
	float m_changeTimeMax;
	float m_windDirection;
	float m_windMagnitude;
	float m_windChangeMin;
	float m_windChangeMax;
	float m_weatherFogIntensity;
	float m_snowSizeMin;
	float m_snowSizeMax;
	float m_snowLifeSpanMin;
	float m_snowLifeSpanMax;
	float m_snowGravityMin;
	float m_snowGravityMax;
	float m_snowDensityMin;
	float m_snowDensityMax;
	bool m_blockableByGeometry;
};

#endif
