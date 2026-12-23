#ifndef STDAUDIOCUE_H
#define STDAUDIOCUE_H
#include "XMLHeader.h"
#include "StdAudioGroup.h"

struct TVector;

namespace StdAudio
{
struct StdAudioPitchGainStripped;
struct StdAudioPositioner;

struct StdAudioConfigPitchGainParams
{
	float fPitch;
	float fPitchMin;
	float fPitchMax;
	float fVolume;
	float fVolumeMin;
	float fVolumeMax;
};

struct StdAudioConfigCueParams
{
	int falloffCurveId;
	StdAudioConfigPitchGainParams pitchgainParams;
	unsigned long nPriority;
	unsigned char bLowFrequencyChannel;
	unsigned char __unused1;
	unsigned short __unused2;
};

struct StdAudioCue : public StdAudioTimeline
{
	StdAudioCue();
	StdAudioCue(const StdAudioCue&);
	virtual ~StdAudioCue();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c2fc40
	static const char* XML_GetName() { return "StdAudioCue"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePossessions();
	virtual SA_ERROR DeleteDependents();
	virtual SA_ERROR Set3D(bool bIs3D);
	virtual bool Get3D();
	virtual int GetPitchGain();
	virtual int GetPositioner();
	virtual int GetInternalTimeline();
	virtual SA_ERROR SetPosition(const TVector& position);
	virtual TVector GetPosition();
	virtual SA_ERROR SetLowFrequencyEffectChannel(bool bIsLFE);
	virtual bool GetLowFrequencyEffectChannel();
protected:
	int m_idPitchGain;
	StdAudioPitchGainStripped* m_pPitchGain;
	int m_idPositioner;
	StdAudioPositioner* m_pPositioner;
	int m_idInternalTimeline;
	StdAudioTimeline* m_pInternalTimeline;
};
}

#endif
