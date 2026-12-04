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

	virtual ~TWeatherFXTextures() // FUNCTION: SHH 0x10368ca0
	{
		ToAllTextures(Unlock);
	}
	template <class T> void CommonSerialize(T& f);
	void FormatFilenameForPlatform(TString& name);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368710
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368720
	virtual void Release(TRndVFX* pFX) { m_enable = false; } // FUNCTION: SHH 0x10368730
	virtual TXMLSpecialFX* CreateCopy();
	static void Lock(TResource<TRndTexture>& res, TString& name);
	static void Precache(TResource<TRndTexture>& res, TString& name);

	static void Unlock(TResource<TRndTexture>& res, TString& name) // FUNCTION: SHH 0x10368be0
	{
		if (res.IsPtrValid())
		{
			TResourceManager* pRM = IStandard->base.pIF->pRes;
			pRM->Unlock(res.m_pResBase, false, false);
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

#include "StdMem_Track.h"

inline TXMLSpecialFX* TWeatherFXTextures::CreateCopy() // FUNCTION: SHH 0x10368750
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherFXTextures* pNewFx = new TWeatherFXTextures;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

template <class T>
void TWeatherFXTextures::CommonSerialize(T& f)
{
	f.XML_Attr("SnowTexture", m_SnowName);
	f.XML_Attr("RainTexture", m_RainName);
	f.XML_Attr("RainNormalTexture", m_RainNormalName);
	f.XML_Attr("SplashTexture", m_SplashName);
	f.XML_Attr("FogTexture", m_FogName);

	m_SnowName.Path_StripExt();
	m_RainName.Path_StripExt();
	m_RainNormalName.Path_StripExt();
	m_SplashName.Path_StripExt();
	m_FogName.Path_StripExt();
}

inline void TWeatherFXTextures::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10368570 // The inherited formatter call reserves a different frame.
{
	TXMLSpecialFX::XML_Serialize(f);
	CommonSerialize(f);
}

inline void TWeatherFXTextures::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x103685a0
{
	TXMLSpecialFX::Dbg_Serialize(f);
	CommonSerialize(f);
}

inline void TWeatherFXTextures::Lock(TResource<TRndTexture>& res, TString& name) // STUB: SHH 0x10368870 // The filename temporary and resource accessor occupy different slots.
{
	if (!name.IsEmpty() && !res.IsPtrValid())
	{
		const TFileName filename(*name, LOWERCASE);
		res.m_pResBase = IStandard->base.pIF->Res()->GetResource(TIDString(filename.GetFile(REMOVE_EXT)), RESOURCETYPE_TEXTURE);
		IStandard->base.pIF->Res()->Lock(res.m_pResBase, 0);
	}
}

inline void TWeatherFXTextures::Precache(TResource<TRndTexture>& res, TString& name) // STUB: SHH 0x10368ac0 // The filename temporary and resource accessor occupy different slots.
{
	if (!name.IsEmpty())
	{
		const TFileName filename(name, LOWERCASE);
		res.m_pResBase = IStandard->base.pIF->Res()->PreCache(TIDString(filename.GetFile(REMOVE_EXT)), RESOURCETYPE_TEXTURE, 0);
	}
}

inline void TWeatherFXTextures::LockResources() // STUB: SHH 0x10368820 // Retail reserves more stack space around the texture-lock calls.
{
	Mem_PushCategory("Weather Textures", MEMORYGROUP_FX_UI);
	ToAllTextures(Lock);
	Mem_PopCategory("Weather Textures");
}

#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherMgr.h"

inline void TWeatherFXTextures::PreCacheResources() // STUB: SHH 0x10368a70 // Retail reserves more stack space around the texture and fog precache calls.
{
	ToAllTextures(Precache);
	g_pRndWeatherMgr->GetFogManager().PreCache();
}

inline void TWeatherFXTextures::UnlockResources() // FUNCTION: SHH 0x10368bc0
{
	ToAllTextures(Unlock);
}

inline TXMLSpecialFX& TWeatherFXTextures::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x103685d0
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TWeatherFXTextures& other = static_cast<const TWeatherFXTextures&>(otherEffect);

	UnlockResources();
	m_SnowName = other.m_SnowName;
	m_RainName = other.m_RainName;
	m_RainNormalName = other.m_RainNormalName;
	m_SplashName = other.m_SplashName;
	m_FogName = other.m_FogName;
	LockResources();

	return *this;
}

#endif
