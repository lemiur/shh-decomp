#ifndef XMLSPECIALFX_WEATHERFOGFX_HPP
#define XMLSPECIALFX_WEATHERFOGFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherFog.h"

struct TWeatherFogFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x103674a0
	static const char* XML_GetName() { return "WeatherFog"; }

	TWeatherFogFX() // FUNCTION: SHH 0x10368190
		: TXMLSpecialFX(XML_SFX_WEATHER_FOG)
	{}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368080
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368090
	virtual void Release(TRndVFX* pFX) { m_enable = false; } // FUNCTION: SHH 0x103680a0
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	TRndWeatherFog::Settings m_Settings; /* +0x020 */
}; // sizeof 0xE0

#include "StdMem_Track.h"

inline TXMLSpecialFX* TWeatherFogFX::CreateCopy() // FUNCTION: SHH 0x103680c0
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherFogFX* pNewFx = new TWeatherFogFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

#endif
