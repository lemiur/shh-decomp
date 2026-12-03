#ifndef XMLSPECIALFX_MOTIONBLUR_HPP
#define XMLSPECIALFX_MOTIONBLUR_HPP

#include "XMLSpecialFXObjects.h"

struct TMotionBlurFX : public TXMLSpecialFX
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	TMotionBlurFX();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f);
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio);
	virtual void SetRnDEffect(TRndVFX* pFX);
	virtual void InitRnDEffect(TRndVFX* pFX);
	virtual void Release(TRndVFX* pFX);
	virtual TXMLSpecialFX* CreateCopy();
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect);
	float m_CameraMultiplier;
};

#endif
