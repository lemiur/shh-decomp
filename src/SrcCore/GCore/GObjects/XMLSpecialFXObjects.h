#ifndef XMLSPECIALFXOBJECTS_H
#define XMLSPECIALFXOBJECTS_H

#include "StdString.h"

struct TXMLPropertyFormatter;
struct TDbgXmlPropertyReader;
struct TRndVFX;
struct ICameraControlManager;
struct TRGB;
struct TVector;

enum XMLSpecialFXType {
	XML_SFX_NONE = -1,
	XML_SFX_FIRST = 0,
	XML_SFX_DEPTH_OF_FIELD = 0,
	XML_SFX_FOG = 1,
	XML_SFX_WEATHER_TEXTURES = 2,
	XML_SFX_WEATHER_RAIN = 3,
	XML_SFX_WEATHER_SNOW = 4,
	XML_SFX_WEATHER_FOG = 5,
	XML_SFX_WEATHER_PARTICLEFOG = 6,
	XML_SFX_CINEMAFILTERTINT = 7,
	XML_SFX_CINEMAFILTERBRIGHTNESS = 8,
	XML_SFX_CINEMAFILTERTONEMAP = 9,
	XML_SFX_CINEMAFILTERBLOOM = 10,
	XML_SFX_CINEMAFILTERGRAIN = 11,
	XML_SFX_CINEMAFILTERDEPTHOFFIELD = 12,
	XML_SFX_MOTION_BLUR = 13,
	XML_SFX_HEAT_HAZE = 14,
	XML_SFX_COUNT = 15
}; // sizeof 0x4

struct TXMLSpecialFX {
	// vfptr /* +0x000 */, 14-slot vtable
	virtual const char* XML_GetInstName() const; // vtbl slot 0, xmlspecialfxobjects.h:57
	static const char* XML_GetName();
	TXMLSpecialFX(XMLSpecialFXType type); // xmlspecialfxobjects.h:66
	virtual ~TXMLSpecialFX(); // vtbl slot 1, xmlspecialfxobjects.h:68
	void SetupInterp(TXMLSpecialFX*);
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // vtbl slot 2, xmlspecialfxobjects.h:77
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f); // vtbl slot 3, xmlspecialfxobjects.h:79
	virtual void SetRnDEffect(TRndVFX*) = 0; // vtbl slot 4
	virtual void InitRnDEffect(TRndVFX*) = 0; // vtbl slot 5
	virtual void Release(TRndVFX* pFX); // vtbl slot 6, xmlspecialfxobjects.h:85
	virtual void SetCameraAttributes(ICameraControlManager* pMCam); // vtbl slot 7, xmlspecialfxobjects.h:86
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio); // vtbl slot 8, xmlspecialfxobjects.h:91
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect); // vtbl slot 9, xmlspecialfxobjects.h:97
	virtual TXMLSpecialFX* CreateCopy() = 0; // vtbl slot 10
	virtual void LockResources(); // vtbl slot 11, xmlspecialfxobjects.h:111
	virtual void UnlockResources(); // vtbl slot 12, xmlspecialfxobjects.h:112
	virtual void PreCacheResources(); // vtbl slot 13, xmlspecialfxobjects.h:113
	float GetRampTime() { return m_rampTime; } // xmlspecialfxobjects.h:115
	float SetRampTime(float newTime); // xmlspecialfxobjects.h:116
	XMLSpecialFXType GetType() const; // xmlspecialfxobjects.h:118
	const char* GetTypeName() const;
	bool IsType(XMLSpecialFXType type) const; // xmlspecialfxobjects.h:120
	bool AssertType(XMLSpecialFXType type) const; // xmlspecialfxobjects.h:121
	bool m_enable; /* +0x004 */
	bool m_inited; /* +0x005 */
	TString m_name; /* +0x008 */
protected:
	float m_rampTime; /* +0x00C */
	float InterpolateValue(float x, float y, float amount); // xmlspecialfxobjects.h:131
	TRGB InterpolateValue(TRGB& x, TRGB& y, float amount); // xmlspecialfxobjects.h:136
	TVector InterpolateValue(TVector& x, TVector& y, float amount); // xmlspecialfxobjects.h:145
	int InterpolateValue(int x, int y, float amount); // xmlspecialfxobjects.h:154
private:
	XMLSpecialFXType m_type; /* +0x010 */
}; // sizeof 0x14

inline XMLSpecialFXType TXMLSpecialFX::GetType() const
{
	return m_type;
}

#endif
