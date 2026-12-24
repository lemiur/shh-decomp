#ifndef XMLSPECIALFXOBJECTS_H
#define XMLSPECIALFXOBJECTS_H
#include "XMLHeader.h"
#include "StdString.h"
#include "StdColor.h"
#include "StdMathVector.h"
#include "StdAssert.h"
#include "TXMLPropertyFormatter.h"
#include "XMLSpecialFXEditor.h"
struct TXMLPropertyFormatter;
struct TDbgXmlPropertyReader;
struct TRndVFX;
struct ICameraControlManager;
namespace XMLSpecialFXConstants
{
	enum
	{
		NUMBER_OF_CHANNELS = 8,
		DEFAULT_CHANNEL = 2,
		EDITOR_CHANNEL = 7,
		SHV_HACK_CHANNEL = 6,
		DISABLED_CHANNEL = -1
	};
}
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

static const char* XMLSpecialFXStrings[XML_SFX_COUNT + 1] =
{
	"SFX_DepthOfField", "SFX_Fog", "SFX_WeatherTextures", "SFX_WeatherRain", "SFX_WeatherSnow", "SFX_WeatherFog", "SFX_WeatherParticleFog",
	"SFX_CinemaFilterTint", "SFX_CinemaFilterBrightness", "SFX_CinemaFilterToneMap", "SFX_CinemaFilterBloom", "SFX_CinemaFilterGrain",
	"SFX_CinemaFilterDepthOfField", "SFX_MotionBlur", "SFX_HeatHaze", NULL
};
static const char* s_validCreateFX[] = { "SFX_DepthOfField", "SFX_Fog", "SFX_WeatherTextures", "SFX_WeatherRain", "SFX_WeatherSnow", "SFX_WeatherFog", "SFX_WeatherParticleFog", "SFX_CinemaFilterTint", "SFX_CinemaFilterBrightness", "SFX_CinemaFilterToneMap", "SFX_CinemaFilterBloom", "SFX_CinemaFilterGrain", "SFX_CinemaFilterDepthOfField", "SFX_MotionBlur", "SFX_HeatHaze", 0 };
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
struct TXMLSpecialFX {
	// vfptr /* +0x000 */, 14-slot vtable
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10363080
	static const char* XML_GetName() { return "TXMLSpecialFX"; }






	// Starts as a disabled effect of the given type, without a name and without a time for blending.
	TXMLSpecialFX(XMLSpecialFXType type) : m_enable(false), m_inited(false), m_rampTime(0.0f), m_type(type) {} // FUNCTION: SHH 0x10363020
	// Nothing to release beyond the members.
	virtual ~TXMLSpecialFX() {} // FUNCTION: SHH 0x103630a0
	void SetupInterp(TXMLSpecialFX*);






	// Transfers the name, the blend time (at least 0.05 seconds) and the on/off setting to or from XML.
	virtual void XML_Serialize(TXMLPropertyFormatter& f) { XML_Serialize_Common(f); } // FUNCTION: SHH 0x103630d0
	// Gives the same settings as XML_Serialize() to the effects editor.
	virtual void Dbg_Serialize(TDbgXmlPropertyReader& f) { XML_Serialize_Common(f); } // FUNCTION: SHH 0x10363100
	virtual void SetRnDEffect(TRndVFX*) = 0; // vtbl slot 4
	virtual void InitRnDEffect(TRndVFX*) = 0; // vtbl slot 5


	// Does nothing; effects that switch something off when they end override this.
	virtual void Release(TRndVFX* pFX) {} // FUNCTION: SHH 0x10363120
	virtual void SetCameraAttributes(ICameraControlManager* pMCam) {} // FUNCTION: SHH 0x10363130


	// Moves this effect towards the target; MixRatio is the way from pPrevEntry (0) to the target (1). The base
	// takes over the target at once. Returns true while there is more to blend.
	virtual bool Interpolate(TXMLSpecialFX* pTargetFXState, TXMLSpecialFX* pPrevEntry, float MixRatio) // FUNCTION: SHH 0x10363140
	{
		*this = *pTargetFXState;
		return true;
	}
	// Copies the name, blend time and on/off setting. The type stays as it is.
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& otherEffect) // FUNCTION: SHH 0x10363170
	{
		m_inited = otherEffect.m_inited;
		m_name = otherEffect.m_name;
		m_rampTime = otherEffect.m_rampTime;
		m_enable = otherEffect.m_enable;
		return *this;
	}

	virtual TXMLSpecialFX* CreateCopy() = 0; // vtbl slot 10
	virtual void LockResources() {} // FUNCTION: SHH 0x103631d0
	virtual void UnlockResources() {} // FUNCTION: SHH 0x103631e0
	virtual void PreCacheResources() {} // FUNCTION: SHH 0x103631f0
	float GetRampTime() { return m_rampTime; } // xmlspecialfxobjects.h:115
	float SetRampTime(float newTime) { return m_rampTime = newTime; } // xmlspecialfxobjects.h:116
	XMLSpecialFXType GetType() const { return m_type; } // xmlspecialfxobjects.h:118
	const char* GetTypeName() const;
	bool IsType(XMLSpecialFXType type) const { return type == m_type; }






	bool AssertType(XMLSpecialFXType type) const { ASSERT(type == m_type); return type == m_type; }
	bool m_enable; /* +0x004 */
	bool m_inited; /* +0x005 */
	TString m_name; /* +0x008 */
protected:
	float m_rampTime; /* +0x00C */
	float InterpolateValue(float x, float y, float amount)
	{
		return x + (y - x) * amount;
	}
	TRGB InterpolateValue(TRGB& x, TRGB& y, float amount) // FUNCTION: SHH 0x10365910
	{
		TRGB ret;
		ret.r = InterpolateValue(x.r, y.r, amount);
		ret.g = InterpolateValue(x.g, y.g, amount);
		ret.b = InterpolateValue(x.b, y.b, amount);
		return ret;
	}
	TVector InterpolateValue(TVector& x, TVector& y, float amount) // FUNCTION: SHH 0x10367f40
	{
		TVector ret;
		ret.x = InterpolateValue(x.x, y.x, amount);
		ret.y = InterpolateValue(x.y, y.y, amount);
		ret.z = InterpolateValue(x.z, y.z, amount);
		return ret;
	}

	int InterpolateValue(int x, int y, float amount)
	{
		float diff = (y - x) * amount;
		return static_cast<int>(x + diff + 0.5);
	}
private:
	XMLSpecialFXType m_type; /* +0x010 */
	template <class T>
	void XML_Serialize_Common(T& f)
	{
		f.XML_Attr("Name", m_name);
		f.XML_Attr("RampTime", m_rampTime);
		if (m_rampTime < 0.05f)
			m_rampTime = 0.05f;
		f.XML_Attr("Enable", m_enable);
	}
}; // sizeof 0x14

#endif
