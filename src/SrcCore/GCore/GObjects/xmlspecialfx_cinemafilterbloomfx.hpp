#ifndef XMLSPECIALFX_CINEMAFILTERBLOOMFX_HPP
#define XMLSPECIALFX_CINEMAFILTERBLOOMFX_HPP

#include "XMLSpecialFXObjects.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"
struct TCinemaFilterBloomFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10363310
	static const char* XML_GetName() { return "CinemaFilterBloom"; }

	TCinemaFilterBloomFX() // FUNCTION: SHH 0x10363250
		: TXMLSpecialFX(XML_SFX_CINEMAFILTERBLOOM),
		  m_bloomBand1ID(2),
		  m_bloomBand1Intensity(0.5f),
		  m_bloomBand2ID(5),
		  m_bloomBand2Intensity(0.2f),
		  m_bloomLuminanceThreshold(0.8f)
	{}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	int m_bloomBand1ID; /* +0x014 */
	float m_bloomBand1Intensity; /* +0x018 */
	int m_bloomBand2ID; /* +0x01C */
	float m_bloomBand2Intensity; /* +0x020 */
	float m_bloomLuminanceThreshold; /* +0x024 */
}; // sizeof 0x28

inline void TCinemaFilterBloomFX::InitRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10363650
{
	if (m_inited)
		return;
	m_inited = true;

	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Init();
}

inline void TCinemaFilterBloomFX::Release(TRndVFX* pFX) // FUNCTION: SHH 0x103637f0
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->Release();
}

#include "StdMem_Track.h"

inline TXMLSpecialFX* TCinemaFilterBloomFX::CreateCopy() // FUNCTION: SHH 0x10363a60
{
	Mem_PushCategory("XML SFXManager Data", MEMORYGROUP_FX_UI);
	TCinemaFilterBloomFX* pNewFx = new TCinemaFilterBloomFX;
	*pNewFx = *this;
	Mem_PopCategory("XML SFXManager Data");
	return pNewFx;
}

inline void TCinemaFilterBloomFX::SetRnDEffect(TRndVFX* pFX) // FUNCTION: SHH 0x10363690
{
	TRndVFXCinemaFilters* pCF = static_cast<TRndVFXCinemaFilters*>(pFX);
	pCF->SetBloomBand1(m_bloomBand1ID, m_bloomBand1Intensity);
	pCF->SetBloomBand2(m_bloomBand2ID, m_bloomBand2Intensity);
	pCF->SetBloomLuminanceThreshold(m_bloomLuminanceThreshold);
	pCF->SetActiveBloom(m_enable);
}

inline bool TCinemaFilterBloomFX::Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10363820
{
	if (MixRatio > 1.0)
	{
		*this = *pTargetFXState;
		return false;
	}

	TCinemaFilterBloomFX* pTarget = static_cast<TCinemaFilterBloomFX*>(pTargetFXState);
	TCinemaFilterBloomFX* pPrev = static_cast<TCinemaFilterBloomFX*>(pPrevEntry);

	m_bloomBand1ID = InterpolateValue(pPrev->m_bloomBand1ID, pTarget->m_bloomBand1ID, MixRatio);
	m_bloomBand1Intensity = InterpolateValue(pPrev->m_bloomBand1Intensity, pTarget->m_bloomBand1Intensity, MixRatio);
	m_bloomBand2ID = InterpolateValue(pPrev->m_bloomBand2ID, pTarget->m_bloomBand2ID, MixRatio);
	m_bloomBand2Intensity = InterpolateValue(pPrev->m_bloomBand2Intensity, pTarget->m_bloomBand2Intensity, MixRatio);
	m_bloomLuminanceThreshold = InterpolateValue(pPrev->m_bloomLuminanceThreshold, pTarget->m_bloomLuminanceThreshold, MixRatio);
	m_enable = pPrev->m_enable || pTarget->m_enable;
	return true;
}

#endif
