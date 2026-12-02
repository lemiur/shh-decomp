#ifndef XMLSPECIALFX_DEPTHOFFIELDFX_HPP
#define XMLSPECIALFX_DEPTHOFFIELDFX_HPP

#include "XMLSpecialFXObjects.h"

struct TXMLPropertyFormatter;
struct TDbgXmlPropertyReader;
struct TRndVFX;

struct TDepthOfFieldFX : public TXMLSpecialFX /* +0x0 */ {
	virtual const char* XML_GetInstName() const; // override, xmlspecialfx_depthoffieldfx.hpp:8
	static const char* XML_GetName(); // xmlspecialfx_depthoffieldfx.hpp:8
	TDepthOfFieldFX(); // xmlspecialfx_depthoffieldfx.hpp:16
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, xmlspecialfx_depthoffieldfx.hpp:28
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f); // override, xmlspecialfx_depthoffieldfx.hpp:34
	virtual TXMLSpecialFX* CreateCopy(); // override, xmlspecialfx_depthoffieldfx.hpp:42
	virtual void SetRnDEffect(TRndVFX* pFX); // override, xmlspecialfx_depthoffieldfx.hpp:51
	virtual void InitRnDEffect(TRndVFX* pFX); // override, xmlspecialfx_depthoffieldfx.hpp:58
	virtual void Release(TRndVFX* pFX); // override, xmlspecialfx_depthoffieldfx.hpp:64
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio); // override, xmlspecialfx_depthoffieldfx.hpp:70
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect); // override, xmlspecialfx_depthoffieldfx.hpp:99
	float m_Near; /* +0x014 */
	float m_FocusPoint; /* +0x018 */
	float m_Far; /* +0x01C */
	float m_Power; /* +0x020 */
}; // sizeof 0x24

#endif
