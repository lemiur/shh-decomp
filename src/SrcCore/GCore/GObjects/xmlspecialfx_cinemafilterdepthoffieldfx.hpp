#ifndef XMLSPECIALFX_CINEMAFILTERDEPTHOFFIELDFX_HPP
#define XMLSPECIALFX_CINEMAFILTERDEPTHOFFIELDFX_HPP

#include "XMLSpecialFXObjects.h"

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

#endif
