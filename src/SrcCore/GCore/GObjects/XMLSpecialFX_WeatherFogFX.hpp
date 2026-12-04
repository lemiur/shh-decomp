#ifndef XMLSPECIALFX_WEATHERFOGFX_HPP
#define XMLSPECIALFX_WEATHERFOGFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherFog.h"

struct TWeatherFogFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x103674a0
	static const char* XML_GetName() { return "WeatherFog"; }

	TWeatherFogFX() // STUB: SHH 0x10368190
		: TXMLSpecialFX(XML_SFX_WEATHER_FOG)
	{}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	TRndWeatherFog::Settings m_Settings; /* +0x020 */
}; // sizeof 0xE0

#endif
