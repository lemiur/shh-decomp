#ifndef XMLSPECIALFX_WEATHERFXTEXTURES_HPP
#define XMLSPECIALFX_WEATHERFXTEXTURES_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"

struct TRndTexture;

struct TWeatherFXTextures : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10368550
	static const char* XML_GetName() { return "WeatherTextures"; }

	TWeatherFXTextures() // FUNCTION: SHH 0x103683e0
		: TXMLSpecialFX(XML_SFX_WEATHER_TEXTURES)
	{}

	virtual ~TWeatherFXTextures() // STUB: SHH 0x10368ca0
	{
		ToAllTextures(Unlock);
	}

	void FormatFilenameForPlatform(TString& name);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual TXMLSpecialFX* CreateCopy();
	static void Lock(TResource<TRndTexture>& res, TString& name);
	static void Precache(TResource<TRndTexture>& res, TString& name);

	static void Unlock(TResource<TRndTexture>& res, TString& name) // STUB: SHH 0x10368be0
	{
		if (res.IsPtrValid())
		{
			TResourceManager* pRM = IStandard->base.pIF->pRes;
			pRM->Unlock(res.GetResourceBase(), false, false);
			res = TResource<TRndTexture>::Null;
		}
	}

	void ToAllTextures(void (*func)(TResource<TRndTexture>&, TString&)) // FUNCTION: SHH 0x103689e0
	{
		func(m_SnowTexture, m_SnowName);
		func(m_RainDiffuseTexture, m_RainName);
		func(m_RainNormalTexture, m_RainNormalName);
		func(m_RainSplashTexture, m_SplashName);
		func(m_FogTexture, m_FogName);
	}

	virtual void LockResources();
	virtual void PreCacheResources();
	virtual void UnlockResources();

	TResource<TRndTexture> m_SnowTexture; /* +0x014 */
	TResource<TRndTexture> m_RainDiffuseTexture; /* +0x018 */
	TResource<TRndTexture> m_RainNormalTexture; /* +0x01C */
	TResource<TRndTexture> m_RainSplashTexture; /* +0x020 */
	TResource<TRndTexture> m_FogTexture; /* +0x024 */
	TString m_SnowName; /* +0x028 */
	TString m_RainName; /* +0x02C */
	TString m_RainNormalName; /* +0x030 */
	TString m_SplashName; /* +0x034 */
	TString m_FogName; /* +0x038 */
}; // sizeof 0x3C

#endif
