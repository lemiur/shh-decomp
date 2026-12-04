#ifndef XMLSPECIALFX_CINEMAFILTERGRAINFX_HPP
#define XMLSPECIALFX_CINEMAFILTERGRAINFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"
struct TRndTexture;

struct TCinemaFilterGrainFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10364ae0
	static const char* XML_GetName() { return "CinemaFilterGrain"; }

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

inline void TCinemaFilterGrainFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10364b60
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}

inline void TCinemaFilterGrainFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x10364ba0
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

#include "StdMem_Track.h"

inline TXMLSpecialFX* TCinemaFilterGrainFX::CreateCopy() // FUNCTION: SHH 0x10365170
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterGrainFX* pNewFx = new TCinemaFilterGrainFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

template <class T>
void TCinemaFilterGrainFX::XML_SerializeCommon(T& f)
{
	f.XML_Attr("GrainTextureName", m_noiseTextureName);
	f.XML_Attr("GrainIntensity", m_noiseIntensity);
	f.XML_Attr("GrainWidthScale", m_noiseWidthScale);
	f.XML_Attr("GrainHeightScale", m_noiseHeightScale);
	f.XML_Attr("FramesPerSecond", m_framesPerSecond);
}

inline void TCinemaFilterGrainFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10364b00 // The inherited formatter call reserves a different frame.
{
	TXMLSpecialFX::XML_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TCinemaFilterGrainFX::Dbg_Serialize(TDbgXmlPropertyReader& f) // FUNCTION: SHH 0x10364b30
{
	TXMLSpecialFX::Dbg_Serialize(f);
	XML_SerializeCommon(f);
}

inline void TCinemaFilterGrainFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10364bd0
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetActiveGrain(m_enable);
	LockResources();
	pCF->SetFilmGrainParams(m_noiseTexture, m_noiseIntensity, m_noiseWidthScale, m_noiseHeightScale, m_framesPerSecond);
}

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

inline void TCinemaFilterGrainFX::LockResources() // STUB: SHH 0x10364eb0 // The filename and resource-accessor temporaries occupy different stack slots.
{
	if (!m_noiseTextureName.IsEmpty() && !m_noiseTexture.IsPtrValid() && IStandard->base.pIF->pRes)
	{
		TFileName filename(*m_noiseTextureName);
		TResourceManager* pRes = IStandard->base.pIF->pRes;
		m_noiseTexture.m_pResBase = pRes->GetResource(TIDString(filename.GetFile(REMOVE_EXT)), RESOURCETYPE_TEXTURE);
		IStandard->base.pIF->Res()->Lock(m_noiseTexture.m_pResBase, 0);
	}
}

inline void TCinemaFilterGrainFX::PreCacheResources() // STUB: SHH 0x10365060 // The filename and resource-accessor temporaries occupy different stack slots.
{
	if (!m_noiseTextureName.IsEmpty())
	{
		TFileName filename(m_noiseTextureName);
		TResourceManager* pRes = IStandard->base.pIF->pRes;
		m_noiseTexture.m_pResBase = pRes->PreCache(TIDString(filename.GetFile(REMOVE_EXT)), RESOURCETYPE_TEXTURE, 0);
	}
}

#endif
