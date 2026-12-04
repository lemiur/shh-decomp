#ifndef XMLSPECIALFX_WEATHERPARTICLEFOGFX_HPP
#define XMLSPECIALFX_WEATHERPARTICLEFOGFX_HPP

#include "XMLSpecialFXObjects.h"
#include "xmlspecialfx_weatherfxtextures.hpp"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherParticleFog.h"

struct TWeatherParticleFogFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10368f80
	static const char* XML_GetName() { return "WeatherParticleFog"; }

	TWeatherParticleFogFX() // FUNCTION: SHH 0x10368ea0
		: TXMLSpecialFX(XML_SFX_WEATHER_PARTICLEFOG)
	{}

	virtual ~TWeatherParticleFogFX() // STUB: SHH 0x10369cf0
	{
		TWeatherFXTextures::Unlock(m_particleFogTexture, m_textureFilename);
	}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual void LockResources();
	virtual void PreCacheResources();
	virtual void UnlockResources();

	TResource<TRndTexture> m_particleFogTexture; /* +0x014 */
	TString m_textureFilename; /* +0x018 */
	TRndWeatherParticleFog::TParams m_farFogParams; /* +0x020 */
}; // sizeof 0x110

#endif
