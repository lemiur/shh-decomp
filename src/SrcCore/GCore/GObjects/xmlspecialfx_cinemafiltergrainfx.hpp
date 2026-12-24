#ifndef XMLSPECIALFX_CINEMAFILTERGRAINFX_HPP
#define XMLSPECIALFX_CINEMAFILTERGRAINFX_HPP

#include "XMLSpecialFXObjects.h"
#include "StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"
struct TRndTexture;
// Settings for film grain: a noise texture that is laid over the picture and jumps around.
struct TCinemaFilterGrainFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10364ae0
	static const char* XML_GetName() { return "CinemaFilterGrain"; }
	// Starts disabled and without a texture, with grain that would change 24 times per second.
	TCinemaFilterGrainFX() // FUNCTION: SHH 0x103649c0
		: TXMLSpecialFX(XML_SFX_CINEMAFILTERGRAIN),
		  m_noiseIntensity(0.0f),
		  m_noiseWidthScale(1.0f),
		  m_noiseHeightScale(1.0f),
		  m_framesPerSecond(24.0f)
	{}
private:
	TCinemaFilterGrainFX(TCinemaFilterGrainFX&);
public:
	virtual ~TCinemaFilterGrainFX() // FUNCTION: SHH 0x103653a0
	{
		UnlockResources();
	}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	template <class T> void XML_SerializeCommon(T& f);
	virtual void UnlockResources() // FUNCTION: SHH 0x10364e20
	{
		if (m_noiseTexture.IsPtrValid())
		{
			IStandard->base.pIF->Res()->Unlock(m_noiseTexture.m_pResBase, false, false);

			m_noiseTexture = TResource<TRndTexture>::Null;
		}
	}

	virtual void LockResources();
	virtual void PreCacheResources();
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
private:
	TString m_noiseTextureName; /* +0x014 */
	TResource<TRndTexture> m_noiseTexture; /* +0x018 */
	float m_noiseIntensity; /* +0x01C */
	float m_noiseWidthScale; /* +0x020 */
	float m_noiseHeightScale; /* +0x024 */
	float m_framesPerSecond; /* +0x028 */
}; // sizeof 0x2C
// Counts this effect as a user of the cinema filters, only once.
inline void TCinemaFilterGrainFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10364b60
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}
// Gives up one use of the cinema filters.
inline void TCinemaFilterGrainFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x10364ba0
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

#include "StdMem_Track.h"
// Returns a new copy with its own lock on the noise texture, which the caller must delete.
inline TXMLSpecialFX* TCinemaFilterGrainFX::CreateCopy() // FUNCTION: SHH 0x10365170
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterGrainFX* pNewFx = new TCinemaFilterGrainFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}
// Transfers the texture name, strength, size and frame rate of the grain.
template <class T>
inline void TCinemaFilterGrainFX::XML_SerializeCommon(T& f)
{
	f.XML_Attr("GrainTextureName", m_noiseTextureName);
	f.XML_Attr("GrainIntensity", m_noiseIntensity);
	f.XML_Attr("GrainWidthScale", m_noiseWidthScale);
	f.XML_Attr("GrainHeightScale", m_noiseHeightScale);
	f.XML_Attr("FramesPerSecond", m_framesPerSecond);
}
// Transfers the film grain settings to or from XML.
inline void TCinemaFilterGrainFX::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10364b00
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}
// Gives the film grain settings to the effects editor.
inline void TCinemaFilterGrainFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10364b30
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}
// Passes the film grain settings to the cinema filters, after loading the texture if necessary.
inline void TCinemaFilterGrainFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10364bd0
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetActiveGrain(m_enable);
	LockResources();
	pCF->SetFilmGrainParams(m_noiseTexture, m_noiseIntensity, m_noiseWidthScale, m_noiseHeightScale, m_framesPerSecond);
}
// Blends the strength, size and frame rate of the grain. The texture changes only at the end.
inline bool TCinemaFilterGrainFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10364c60
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TCinemaFilterGrainFX* pTarget = static_cast<TCinemaFilterGrainFX*>(pTargetFXState);
	TCinemaFilterGrainFX* pPrev = static_cast<TCinemaFilterGrainFX*>(pPrevEntry);

	m_noiseIntensity = InterpolateValue(pPrev->m_noiseIntensity, pTarget->m_noiseIntensity, MixRatio);
	m_noiseWidthScale = InterpolateValue(pPrev->m_noiseWidthScale, pTarget->m_noiseWidthScale, MixRatio);
	m_noiseHeightScale = InterpolateValue(pPrev->m_noiseHeightScale, pTarget->m_noiseHeightScale, MixRatio);
	m_framesPerSecond = InterpolateValue(pPrev->m_framesPerSecond, pTarget->m_framesPerSecond, MixRatio);

	m_enable = pPrev->m_enable || pTarget->m_enable;
	return true;
}








// Copies all film grain settings, lets go of the old texture and loads the new one.
inline TXMLSpecialFX& TCinemaFilterGrainFX::operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x10365240
{
	AssertType(otherEffect.GetType());
	TXMLSpecialFX::operator=(otherEffect);
	const TCinemaFilterGrainFX& other = static_cast<const TCinemaFilterGrainFX&>(otherEffect);

	UnlockResources();
	m_noiseTextureName = other.m_noiseTextureName;
	LockResources();
	m_noiseIntensity = other.m_noiseIntensity;
	m_noiseWidthScale = other.m_noiseWidthScale;
	m_noiseHeightScale = other.m_noiseHeightScale;
	m_framesPerSecond = other.m_framesPerSecond;

	return *this;
}
// Loads the noise texture and keeps it in memory, if one is named and it is not loaded yet.
inline void TCinemaFilterGrainFX::LockResources() // FUNCTION: SHH 0x10364eb0
{
	if (!m_noiseTextureName.IsEmpty() && !m_noiseTexture.IsPtrValid() && IStandard->base.pIF->pRes)
	{
		IStandard->base.pIF->pRes->GetResource(m_noiseTexture, *m_noiseTextureName, RESOURCETYPE_TEXTURE);


		IStandard->base.pIF->Res()->Lock(m_noiseTexture.m_pResBase, 0);
	}
}
// Loads the noise texture ahead of time, if one is named.
inline void TCinemaFilterGrainFX::PreCacheResources() // FUNCTION: SHH 0x10365060
{
	if (!m_noiseTextureName.IsEmpty())
	{
		IStandard->base.pIF->pRes->PreCache(m_noiseTexture, m_noiseTextureName, RESOURCETYPE_TEXTURE);


	}
}

#endif
