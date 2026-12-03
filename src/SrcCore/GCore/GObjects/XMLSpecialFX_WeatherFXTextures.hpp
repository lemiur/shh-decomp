#ifndef XMLSPECIALFX_WEATHERFXTEXTURES_HPP
#define XMLSPECIALFX_WEATHERFXTEXTURES_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndTexture;

struct TWeatherFXTextures : public TXMLSpecialFX
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	TWeatherFXTextures();
	virtual ~TWeatherFXTextures();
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
	static void Unlock(TResource<TRndTexture>& res, TString& name);
	void ToAllTextures(void (*func)(TResource<TRndTexture>&, TString&));
	virtual void LockResources();
	virtual void PreCacheResources();
	virtual void UnlockResources();
	TResource<TRndTexture> m_SnowTexture;
	TResource<TRndTexture> m_RainDiffuseTexture;
	TResource<TRndTexture> m_RainNormalTexture;
	TResource<TRndTexture> m_RainSplashTexture;
	TResource<TRndTexture> m_FogTexture;
	TString m_SnowName;
	TString m_RainName;
	TString m_RainNormalName;
	TString m_SplashName;
	TString m_FogName;
};

#endif
