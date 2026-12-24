#ifndef XMLSPECIALFX_WEATHERFXTEXTURES_HPP
#define XMLSPECIALFX_WEATHERFXTEXTURES_HPP

#include "XMLSpecialFXObjects.h"
#include "StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"

struct TRndTexture;
// Textures for snow, rain and splashes, locked while the effect exists. Nothing draws with its fog texture.
struct TWeatherFXTextures : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10368550
	static const char* XML_GetName() { return "WeatherTextures"; }
	// Starts disabled and without textures.
	TWeatherFXTextures() // FUNCTION: SHH 0x103683e0
		: TXMLSpecialFX(XML_SFX_WEATHER_TEXTURES)
	{}
	// Unlocks the weather textures.
	virtual ~TWeatherFXTextures() // FUNCTION: SHH 0x10368ca0
	{
		UnlockResources();
	}
	template <class T> void CommonSerialize(T& f);
	void FormatFilenameForPlatform(TString& name) { name.Path_StripExt(); }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	virtual void SetRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368710
	virtual void InitRnDEffect(TRndVFX* pFX) {} // FUNCTION: SHH 0x10368720
	virtual void Release(TRndVFX* pFX) { m_enable = false; } // FUNCTION: SHH 0x10368730
	virtual TXMLSpecialFX* CreateCopy();
	static void Lock(TResource<TRndTexture>& res, TString& name);
	static void Precache(TResource<TRndTexture>& res, TString& name);
	// Unlocks a texture and clears the pointer to it, if there is one.
	static void Unlock(TResource<TRndTexture>& res, TString& name) // FUNCTION: SHH 0x10368be0
	{
		if (res.IsPtrValid())
		{
			IStandard->base.pIF->pRes->Unlock(res);

			res = TResource<TRndTexture>::Null;
		}
	}
	// Calls a function, such as Lock or Unlock, for each of the five textures and its file name.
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
// Returns a new copy with its own locks on the textures, which the caller must delete.
inline TXMLSpecialFX* TWeatherFXTextures::CreateCopy() // FUNCTION: SHH 0x10368750
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TWeatherFXTextures* pNewFx = new TWeatherFXTextures;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}
// Transfers the five texture names and removes the file extensions from them.
template <class T>
inline void TWeatherFXTextures::CommonSerialize(T& f)
{
	f.XML_Attr("SnowTexture", m_SnowName);
	f.XML_Attr("RainTexture", m_RainName);
	f.XML_Attr("RainNormalTexture", m_RainNormalName);
	f.XML_Attr("SplashTexture", m_SplashName);
	f.XML_Attr("FogTexture", m_FogName);

	FormatFilenameForPlatform(m_SnowName);
	FormatFilenameForPlatform(m_RainName);
	FormatFilenameForPlatform(m_RainNormalName);
	FormatFilenameForPlatform(m_SplashName);
	FormatFilenameForPlatform(m_FogName);
}
// Transfers the names of the weather textures to or from XML.
inline void TWeatherFXTextures::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10368570
{
	TXMLSpecialFX::XML_Serialize(f);
	CommonSerialize(f);
}
// Gives the names of the weather textures to the effects editor.
inline void TWeatherFXTextures::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x103685a0
{
	TXMLSpecialFX::Dbg_Serialize(f);
	CommonSerialize(f);
}
// Loads a texture and keeps it in memory. Does nothing without a name or if it is loaded already.
inline void TWeatherFXTextures::Lock(TResource<TRndTexture>& res, TString& name) // FUNCTION: SHH 0x10368870
{
	if (!name.IsEmpty() && !res.IsPtrValid())
	{
		IStandard->base.pIF->pRes->GetResource(res, *name, RESOURCETYPE_TEXTURE);

		IStandard->base.pIF->Res()->Lock(res.m_pResBase, 0);
	}
}
// Loads a texture ahead of time, if it has a name.
inline void TWeatherFXTextures::Precache(TResource<TRndTexture>& res, TString& name) // FUNCTION: SHH 0x10368ac0
{
	if (!name.IsEmpty())
	{
		IStandard->base.pIF->pRes->PreCache(res, name, RESOURCETYPE_TEXTURE);

	}
}
// Loads the weather textures and keeps them in memory.
inline void TWeatherFXTextures::LockResources() // FUNCTION: SHH 0x10368820
{
	Mem_PushCategory("Weather Textures", MEMORYGROUP_FX_UI);
	ToAllTextures(Lock);
	Mem_PopCategory("Weather Textures");
}

#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherMgr.h"
// Loads the weather textures ahead of time. The fog itself has nothing to load.
inline void TWeatherFXTextures::PreCacheResources() // FUNCTION: SHH 0x10368a70
{
	ToAllTextures(Precache);
	g_pRndWeatherMgr->GetFogManager().PreCache();
}
// Lets go of the weather textures.
inline void TWeatherFXTextures::UnlockResources() // FUNCTION: SHH 0x10368bc0
{
	ToAllTextures(Unlock);
}
// Copies the texture names, lets go of the old textures and loads the new ones.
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
