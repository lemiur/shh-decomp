#ifndef XMLSPECIALFX_CINEMAFILTERDEPTHOFFIELDFX_HPP
#define XMLSPECIALFX_CINEMAFILTERDEPTHOFFIELDFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"
struct TCinemaFilterDepthOfFieldFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10364480
	static const char* XML_GetName() { return "CinemaFilterDepthOfField"; }

	TCinemaFilterDepthOfFieldFX() // FUNCTION: SHH 0x103643f0
		: TXMLSpecialFX(XML_SFX_CINEMAFILTERDEPTHOFFIELD),
		  m_near(0.0f),
		  m_far(0.0f)
	{}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	float m_near; /* +0x014 */
	float m_far; /* +0x018 */
}; // sizeof 0x1C

inline void TCinemaFilterDepthOfFieldFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10364530
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}

inline void TCinemaFilterDepthOfFieldFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x103645f0
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

#include "StdMem_Track.h"

inline TXMLSpecialFX* TCinemaFilterDepthOfFieldFX::CreateCopy() // FUNCTION: SHH 0x10364750
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterDepthOfFieldFX* pNewFx = new TCinemaFilterDepthOfFieldFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

inline bool TCinemaFilterDepthOfFieldFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10364620
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TCinemaFilterDepthOfFieldFX* pTarget = static_cast<TCinemaFilterDepthOfFieldFX*>(pTargetFXState);
	TCinemaFilterDepthOfFieldFX* pPrev = static_cast<TCinemaFilterDepthOfFieldFX*>(pPrevEntry);
	m_near = InterpolateValue(pPrev->m_near, pTarget->m_near, MixRatio);
	m_far = InterpolateValue(pPrev->m_far, pTarget->m_far, MixRatio);
	m_enable = pPrev->m_enable || pTarget->m_enable;
	return true;
}

#endif
