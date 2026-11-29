#ifndef STDAUDIOEFFECT_H
#define STDAUDIOEFFECT_H

#include "Lib/Common/StdAudioPipe.h"
#include "StdAudioError.h"
#include "StdAudioPatchType.h"
#include "Lib/Common/StdAudioReverbFree.h"

namespace StdAudio { struct StdAudioPatchFloat; }
namespace StdAudio { struct StdAudioString; }
namespace StdAudio { struct StdAudioPlug; }
namespace StdAudio { struct StdAudioPatchMinorType; }
namespace StdAudio { struct StdAudioEvent; }
struct TXMLPropertyFormatter;
namespace StdAudio { template <class T> struct StdAudioBuffer; }
namespace StdAudio { struct StdAudioCurve; }

namespace StdAudio
{
struct StdAudioEffect : public StdAudioPipe
{
	StdAudioEffect();
	virtual ~StdAudioEffect() {}
	StdAudioPatchFloat* m_ppfInput;
	StdAudioPatchFloat* ProvideInputPatch(StdAudioString);
	StdAudioPlug* ProvideInputPlug(StdAudioString);
	virtual bool PollControlPatch(StdAudioPatchFloat* ppfControlPatch, float& fControlValue);
	virtual SA_ERROR KickInputPatch();
	virtual SA_ERROR ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType);
	virtual SA_ERROR CreatePlugs() = 0;
	virtual SA_ERROR CreatePatches() = 0;
	virtual unsigned int CalculateRequestedOutputSamples(const double& timeToWork);
	virtual unsigned int CalculateRequestedInputSamples(unsigned int nActualOutputSamples);
	virtual SA_ERROR PollControlPatches();
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual void Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR GetEffectRatio(unsigned int& nDividend, unsigned int& nDivisor);
	virtual SA_ERROR BecomeBusProcess();
	bool m_bIsBusProcess;
	bool m_bOutputSizeForced;
};

struct StdAudioPitchGain : public StdAudioEffect
{
	StdAudioPitchGain();
	virtual ~StdAudioPitchGain();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c4c4b0
	static const char* XML_GetName() { return "StdAudioPitchGain"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual SA_ERROR Reset();
	virtual float GetPlugControlVariable(StdAudioString) const;
	virtual void SetPlugControlVariable(StdAudioString, float);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR PollControlPatches();
	virtual void Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual unsigned int CalculateRequestedInputSamples(unsigned int nActualOutputSamples);
	virtual unsigned int CalculateRequestedOutputSamples(const double& timeToWork);
	virtual float GetVolumeScalar();
	virtual SA_ERROR SetVolumeScalar(float fScalar);
	float m_fPitch;
protected:
	virtual void RenderMonoToMono(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderMonoToMonoFixedVolumePitch(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderMonoToMonoVariableVolumePitch(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderMonoToMonoNoPitch(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderMonoToMonoNoPitchNoVolume(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual void RenderMonoToMonoSilence(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	StdAudioPatchFloat* m_ppfPitch;
	StdAudioPatchFloat* m_ppfPitchMax;
	StdAudioPatchFloat* m_ppfPitchMin;
	float m_fRandomPitchMod;
	float m_fPitchMax;
	float m_fPitchMin;
	float m_fPitchStart;
	float m_fPitchEnd;
	float m_fPitchAccel;
	float m_fLastSignal[8];
	StdAudioPatchFloat* m_ppfVolume;
	StdAudioPatchFloat* m_ppfVolumeMax;
	StdAudioPatchFloat* m_ppfVolumeMin;
	float m_fVolumeScalar;
	float m_fVolume;
	float m_fVolumeMax;
	float m_fVolumeMin;
	float m_fRandomVolMod;
	float m_fVolumeStart;
	float m_fVolumeEnd;
	float m_fVolumeAccel;
};

struct StdAudioPitchGainStripped : public StdAudioPitchGain
{
	StdAudioPitchGainStripped();
	virtual ~StdAudioPitchGainStripped();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c4c920
	static const char* XML_GetName() { return "StdAudioPitchGainStripped"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual SA_ERROR PollControlPatches();
};

struct StdAudioReverbSimple : public StdAudioEffect
{
	StdAudioReverbSimple();
	virtual ~StdAudioReverbSimple();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c5b000
	static const char* XML_GetName() { return "StdAudioReverb"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR SetDelayLineLength(int nDelayLineLength);
	int GetDelayLineLength();
	StdAudioPatchFloat* m_ppfWetness;
	StdAudioBuffer<float>* m_pbfDelayLine;
	float m_fWetness;
	unsigned int m_nDelayLineLength;
	unsigned int m_nCurrentDelaySource;
};

struct StdAudioFunction : public StdAudioEffect
{
	StdAudioFunction();
	virtual ~StdAudioFunction();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c3cfd0
	static const char* XML_GetName() { return "StdAudioFunction"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual float GetPlugControlVariable(StdAudioString) const;
	virtual void SetPlugControlVariable(StdAudioString, float);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual void Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual SA_ERROR BecomeBusProcess();
	SA_ERROR SetCurve(StdAudioCurve* pCurve);
	SA_ERROR SetCurve(int Id);
	int GetCurve() const;
protected:
	int m_Curve;
	StdAudioCurve* m_pCurve;
	float m_fInput;
};
struct StdAudioTrimmer;

struct StdAudioGain : public StdAudioEffect
{
	StdAudioGain();

	virtual ~StdAudioGain();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c3e960
	static const char* XML_GetName() { return "StdAudioGain"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual float GetPlugControlVariable(StdAudioString sPlugName) const;
	virtual void SetPlugControlVariable(StdAudioString sPlugName, float fValue);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual void Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual unsigned int CalculateRequestedInputSamples(unsigned int nActualOutputSamples);
	virtual SA_ERROR PollControlPatches();
	StdAudioPatchFloat* m_ppfVolume;
	StdAudioPatchFloat* m_ppfVolumeMax;
	StdAudioPatchFloat* m_ppfVolumeMin;
	StdAudioPatchFloat* m_ppfPause;
	float m_fVolume;
	float m_fVolumeStart;
	float m_fVolumeEnd;
	float m_fVolumeAccel;
	float m_fVolumeMax;
	float m_fVolumeMin;
	float m_fPause;
	float m_fRandomVolMod;
	StdAudioTrimmer* m_pPauseTrimmer;



};

struct StdAudioPitchShifter : public StdAudioEffect
{
	StdAudioPitchShifter();

	virtual ~StdAudioPitchShifter();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c4dd10
	static const char* XML_GetName() { return "StdAudioPitchShifter"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual SA_ERROR Reset();
	virtual float GetPlugControlVariable(StdAudioString sPlugName) const;
	virtual void SetPlugControlVariable(StdAudioString sPlugName, float fValue);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR PollControlPatches();
	virtual void Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual unsigned int CalculateRequestedInputSamples(unsigned int nActualOutputSamples);
	StdAudioPatchFloat* m_ppfPitch;
	StdAudioPatchFloat* m_ppfPitchMax;
	StdAudioPatchFloat* m_ppfPitchMin;
	float m_fRandomPitchMod;
	float m_fPitch;
	float m_fPitchMax;
	float m_fPitchMin;
	float m_fPitchEnd;
	float m_fPitchStart;
	float m_fPitchAccel;
	float m_fLastSignal[8];



};

struct StdAudioStateVariableFilter : public StdAudioEffect
{
	enum FilterType
	{
		FilterType_Low = 0,
		FilterType_Band = 1,
		FilterType_High = 2,
		FilterType_Notch = 3,
	};
	StdAudioStateVariableFilter();
	virtual ~StdAudioStateVariableFilter();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c5f8d0
	static const char* XML_GetName() { return "StdAudioStateVariableFilter"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual float GetPlugControlVariable(StdAudioString plugName) const;
	virtual void SetPlugControlVariable(StdAudioString plugName, float fValue);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual void Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	virtual unsigned int CalculateRequestedInputSamples(unsigned int nActualOutputSamples);
	virtual SA_ERROR PollControlPatches();
	void SetFilterType(StdAudioStateVariableFilter::FilterType FType);
	StdAudioStateVariableFilter::FilterType GetFilterType() const;
	static const char* const* GetFilterTypeNames();
	StdAudioStateVariableFilter::FilterType m_FilterType;
	StdAudioPatchFloat* m_ppfVolume;
	StdAudioPatchFloat* m_ppfVolumeMax;
	StdAudioPatchFloat* m_ppfVolumeMin;
	float m_fVolume;
	float m_fVolumeStart;
	float m_fVolumeEnd;
	float m_fVolumeAccel;
	float m_fVolumeMax;
	float m_fVolumeMin;
	float m_fRandomVolMod;
	float m_fLow;
	float m_fBand;
	float m_fHigh;
	float m_fNotch;
	float m_fFrequency;
	float m_fQ;
	float m_fDelay1;
	float m_fDelay2;
	StdAudioPatchFloat* m_ppfFrequency;
	StdAudioPatchFloat* m_ppfQ;
};

class revmodel;

struct StdAudioReverbFree : public StdAudioEffect
{
	StdAudioReverbFree();
	virtual ~StdAudioReverbFree();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c5a0b0
	static const char* XML_GetName() { return "StdAudioReverbFree"; }
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual float GetPlugControlVariable(StdAudioString) const;
	virtual void SetPlugControlVariable(StdAudioString, float);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR PollControlPatches();
	virtual unsigned int CalculateRequestedInputSamples(unsigned int nActualOutputSamples);
	virtual unsigned int CalculateRequestedOutputSamples(const double& timeToWork);
	virtual void Render(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	void RenderMono(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	void RenderStereo(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	void Render6Channel(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	void Render8Channel(unsigned int& nActualInputSamples, float*& pfInput, unsigned int& nActualOutputSamples, float*& pfOutput);
	StdAudioReverbParams m_Params;
	StdAudioPatchFloat* m_ppfDry;
	StdAudioPatchFloat* m_ppfWet;
	StdAudioPatchFloat* m_ppfWidth;
	StdAudioPatchFloat* m_ppfMode;
	StdAudioPatchFloat* m_ppfRoomSize;
	StdAudioPatchFloat* m_ppfDamp;
	revmodel* pReverbEngine;
	float* m_pfStereoIn;
	float* m_pfStereoOut;
	unsigned int m_nStereoSize;
};
}

#endif
