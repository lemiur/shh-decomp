#ifndef XMLSPECIALFX_CINEMAFILTERBRIGHTNESSFX_HPP
#define XMLSPECIALFX_CINEMAFILTERBRIGHTNESSFX_HPP

#include "XMLSpecialFXObjects.h"

struct TCinemaFilterBrightnessFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10363e50
	static const char* XML_GetName() { return "CinemaFilterBrightness"; }

	TCinemaFilterBrightnessFX() // STUB: SHH 0x103641c0
		: TXMLSpecialFX(XML_SFX_CINEMAFILTERBRIGHTNESS),
		  m_brightness(0.0f),
		  m_contrast(0.0f)
	{}

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);

	float m_brightness; /* +0x014 */
	float m_contrast; /* +0x018 */
}; // sizeof 0x1C

#endif
