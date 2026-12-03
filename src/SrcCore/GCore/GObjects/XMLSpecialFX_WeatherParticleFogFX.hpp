#ifndef XMLSPECIALFX_WEATHERPARTICLEFOGFX_HPP
#define XMLSPECIALFX_WEATHERPARTICLEFOGFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherParticleFog.h"

struct TRndTexture;

struct TWeatherParticleFogFX : public TXMLSpecialFX
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	TWeatherParticleFogFX();
	virtual ~TWeatherParticleFogFX();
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
	TResource<TRndTexture> m_particleFogTexture;
	TString m_textureFilename;
	TRndWeatherParticleFog::TParams m_farFogParams;
};

#endif
