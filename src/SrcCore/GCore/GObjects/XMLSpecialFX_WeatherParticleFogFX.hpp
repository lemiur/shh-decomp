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

	virtual ~TWeatherParticleFogFX() // FUNCTION: SHH 0x10369cf0
	{
		TWeatherFXTextures::Unlock(m_particleFogTexture, m_textureFilename);
	}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10369950
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10369960
	virtual void Release(TRndVFX* pFX) { m_enable = false; } // FUNCTION: SHH 0x10369970
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual void LockResources();
	virtual void PreCacheResources();
	virtual void UnlockResources();

	TResource<TRndTexture> m_particleFogTexture; /* +0x014 */
	TString m_textureFilename; /* +0x018 */
	TRndWeatherParticleFog::TParams m_farFogParams; /* +0x020 */
}; // sizeof 0x110

#include "StdMem_Track.h"

inline TXMLSpecialFX* TWeatherParticleFogFX::CreateCopy() // FUNCTION: SHH 0x10369990
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherParticleFogFX* pNewFx = new TWeatherParticleFogFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

inline void TWeatherParticleFogFX::LockResources() // STUB: SHH 0x10369b60 // Retail reserves additional stack space around the resource calls.
{
	if (m_textureFilename.IsEmpty())
		return;
	Mem_PushCategory("Weather Textures", MEMORYGROUP_FX_UI);
	TWeatherFXTextures::Lock(m_particleFogTexture, m_textureFilename);
	Mem_PopCategory("Weather Textures");
}

inline void TWeatherParticleFogFX::PreCacheResources() // STUB: SHH 0x10369c00 // Retail reserves additional stack space around the texture precache call.
{
	if (m_textureFilename.IsEmpty())
		return;
	TWeatherFXTextures::Precache(m_particleFogTexture, m_textureFilename);
}

inline void TWeatherParticleFogFX::UnlockResources() // FUNCTION: SHH 0x10369c80
{
	TWeatherFXTextures::Unlock(m_particleFogTexture, m_textureFilename);
}

#endif
