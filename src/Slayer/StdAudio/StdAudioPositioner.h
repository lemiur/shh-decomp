#ifndef STDAUDIOPOSITIONER_H
#define STDAUDIOPOSITIONER_H

#include "Lib/Common/StdAudioPositionerBase.h"
#include "StdAudioError.h"
#include "StdAudioPatchType.h"

struct TXMLPropertyFormatter;
namespace StdAudio { struct StdAudioPatchMinorType; }
struct TVector;
struct TMatrix4;
namespace StdAudio { struct StdAudioCurve; }
namespace StdAudio { struct StdAudioString; }
namespace StdAudio { struct StdAudioPatchFloat; }

namespace StdAudio
{
extern const char* SA_STRINGS_SCALE[8];
extern const char* SA_STRINGS_SCALE[8];

struct StdAudioListener : public StdAudioItem
{
	StdAudioListener() {}
	virtual ~StdAudioListener() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioListener"; }
	virtual SA_ERROR Set(TMatrix4* pMatrix);
	TMatrix4* Get();
};

struct StdAudioPositioner : public StdAudioPositionerBase
{
	StdAudioPositioner();
	virtual ~StdAudioPositioner();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c518f0
	static const char* XML_GetName() { return "StdAudioPositioner"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR PollControlPatches();
	virtual SA_ERROR ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType);
	virtual SA_ERROR SetPosition(const TVector& position);
	virtual TVector GetPosition() const;
	SA_ERROR SetFalloffCurve(StdAudioCurve* pFallofCurve);
	SA_ERROR SetFalloffCurve(int falloffCurveId);
	int GetFalloffCurve() const;
protected:
	int m_FalloffCurve;
	StdAudioCurve* m_pFalloffCurve;
	TVector* m_pPosition;
	float InvSqrt(float x);
	float arctan2(float y, float x);
};

struct StdAudioPositionerStripped : public StdAudioPositioner
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioPositionerStripped"; }
};

struct StdAudioPositionerManual : public StdAudioPositionerBase
{
	StdAudioPositionerManual();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c53300
	static const char* XML_GetName() { return "StdAudioPositionerManual"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePatches();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR Set(unsigned int nTrimmerIndex, float fNewValue);
	virtual float Get(unsigned int nTrimmerIndex) const;
	virtual SA_ERROR PollControlPatches();
	virtual float GetPlugControlVariable(StdAudioString) const;
	virtual void SetPlugControlVariable(StdAudioString, float);
protected:
	StdAudioPatchFloat* m_ppfScale[8];
};

extern const char SA_STRING_SCALE0[];
extern const char SA_STRING_SCALE1[];
extern const char SA_STRING_SCALE2[];
extern const char SA_STRING_SCALE3[];
extern const char SA_STRING_SCALE4[];
extern const char SA_STRING_SCALE5[];
extern const char SA_STRING_SCALE6[];
extern const char SA_STRING_SCALE7[];
}

#endif
