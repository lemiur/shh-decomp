#ifndef STDAUDIOSPEAKER_H
#define STDAUDIOSPEAKER_H

#include "StdAudioPipe.h"

struct TMatrix4;
namespace StdAudio { struct StdAudioGroup; }

namespace StdAudio
{
struct StdAudioCollector : public StdAudioPipe
{
};

// Inferred name for the reserved default-output item ID.
enum { SA_DEFAULT_OUTPUT_ID = 0x10104 };

extern const unsigned int saiLegalChannels[];
extern const unsigned int csaunAngles;
extern const unsigned int csafEarChannelMapping[];
extern const float csafEarAngles[];

struct StdAudioSpeaker : public StdAudioCollector
{
	StdAudioSpeaker();

	virtual ~StdAudioSpeaker();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR SetupPatches();
	virtual unsigned int GetHunger() = 0;
	virtual unsigned int GetPreferredChannels() const;
	virtual unsigned int GetActualChannels() const;
	virtual bool IsMusicMuted() { return false; } // FUNCTION: SHH 0x10c5e660
	virtual SA_ERROR SetListenerMatrix(const TMatrix4& matrix);
	const TMatrix4& GetListenerMatrix() const;
	virtual SA_ERROR CalculateEarCoefficientsFromAngle(const float fAngle, float* fScale, unsigned int nChannels);
protected:
	virtual SA_ERROR CreatePatchAndPlug(StdAudioString, unsigned int, StdAudioPatchFloat**, StdAudioPlug**, StdAudioGroup*);
	virtual SA_ERROR HeartbeatPatch(const double&, StdAudioPatchFloat*, unsigned int) = 0;
	StdAudioPatchFloat* m_pPatch[9];
	StdAudioPlug* m_pPlug[9];
	StdAudioGroup* m_pInputPlugs;
	TMatrix4* m_pMatListener;
	virtual SA_ERROR CopyAndConvertToWAVOrder(float* pfTarget, float* pfSource, unsigned int nActualSamples);
	virtual SA_ERROR CopyAndDownmix5_1ToStereo(float* pfTarget, float* pfSource, unsigned int nActualSamples, unsigned int nChannels);



};
}

#endif
