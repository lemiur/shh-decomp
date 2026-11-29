#ifndef STDAUDIOPIPE_H
#define STDAUDIOPIPE_H

#include "../../StdAudioProcess.h"
#include "../../StdAudioError.h"
#include "../../StdAudioPatchType.h"

namespace StdAudio { struct StdAudioPlug; }
namespace StdAudio { struct StdAudioPatchFloat; }

namespace StdAudio
{
struct StdAudioPipe : public StdAudioProcess
{
	StdAudioPipe();
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePossessions();
	virtual SA_ERROR CreatePatches();
	virtual SA_ERROR CreatePlugs();
	virtual StdAudioPlug* GetInputPlug();
	virtual StdAudioPlug* GetOutputPlug();
	virtual SA_ERROR CreateInputPlug();
	virtual SA_ERROR CreateOutputPlug();
	virtual SA_ERROR CreateInputPatch();
	virtual SA_ERROR ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType);
protected:
	StdAudioPatchMinorType m_MinorType;
	StdAudioPatchFloat* m_ppOutput;
};

struct StdAudioRateConverter : public StdAudioPipe
{
};
}

#endif
