#include "StdAudioSpeaker.h"
#include "../../StdAudioGroup.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "StdAudioMemory.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../StdAudioFilter.h"

namespace
{
// Inferred name for the default output string.
const char defaultOutputName[] = "Default Output";
}
















namespace StdAudio
{
const char SA_NAME_DEFAULT_OUTPUT_PATCH_0[] = "Default Output-Patch 0";
const char SA_NAME_DEFAULT_OUTPUT_PATCH_1[] = "Default Output-Patch 1";
const char SA_NAME_DEFAULT_OUTPUT_PATCH_2[] = "Default Output-Patch 2";
const char SA_NAME_DEFAULT_OUTPUT_PATCH_3[] = "Default Output-Patch 3";
const char SA_NAME_DEFAULT_OUTPUT_PATCH_4[] = "Default Output-Patch 4";
const char SA_NAME_DEFAULT_OUTPUT_PATCH_5[] = "Default Output-Patch 5";
const char SA_NAME_DEFAULT_OUTPUT_PATCH_6[] = "Default Output-Patch 6";
const char SA_NAME_DEFAULT_OUTPUT_PATCH_7[] = "Default Output-Patch 7";
const char SA_NAME_DEFAULT_OUTPUT_PATCH_8[] = "Default Output-Patch 8";
// GLOBAL: SHH 0x118f3980
const char* SA_NAME_DEFAULT_OUTPUT_PATCHES[] =
{
	SA_NAME_DEFAULT_OUTPUT_PATCH_0,
	SA_NAME_DEFAULT_OUTPUT_PATCH_1,
	SA_NAME_DEFAULT_OUTPUT_PATCH_2,
	SA_NAME_DEFAULT_OUTPUT_PATCH_3,
	SA_NAME_DEFAULT_OUTPUT_PATCH_4,
	SA_NAME_DEFAULT_OUTPUT_PATCH_5,
	SA_NAME_DEFAULT_OUTPUT_PATCH_6,
	SA_NAME_DEFAULT_OUTPUT_PATCH_7,
	SA_NAME_DEFAULT_OUTPUT_PATCH_8,
};
const char SA_NAME_DEFAULT_OUTPUT_PLUG_0[] = "Default Output-Plug 0";
const char SA_NAME_DEFAULT_OUTPUT_PLUG_1[] = "Default Output-Plug 1";
const char SA_NAME_DEFAULT_OUTPUT_PLUG_2[] = "Default Output-Plug 2";
const char SA_NAME_DEFAULT_OUTPUT_PLUG_3[] = "Default Output-Plug 3";
const char SA_NAME_DEFAULT_OUTPUT_PLUG_4[] = "Default Output-Plug 4";
const char SA_NAME_DEFAULT_OUTPUT_PLUG_5[] = "Default Output-Plug 5";
const char SA_NAME_DEFAULT_OUTPUT_PLUG_6[] = "Default Output-Plug 6";
const char SA_NAME_DEFAULT_OUTPUT_PLUG_7[] = "Default Output-Plug 7";
const char SA_NAME_DEFAULT_OUTPUT_PLUG_8[] = "Default Output-Plug 8";
// GLOBAL: SHH 0x118f39a4
const char* SA_NAME_DEFAULT_OUTPUT_PLUGS[] =
{
	SA_NAME_DEFAULT_OUTPUT_PLUG_0,
	SA_NAME_DEFAULT_OUTPUT_PLUG_1,
	SA_NAME_DEFAULT_OUTPUT_PLUG_2,
	SA_NAME_DEFAULT_OUTPUT_PLUG_3,
	SA_NAME_DEFAULT_OUTPUT_PLUG_4,
	SA_NAME_DEFAULT_OUTPUT_PLUG_5,
	SA_NAME_DEFAULT_OUTPUT_PLUG_6,
	SA_NAME_DEFAULT_OUTPUT_PLUG_7,
	SA_NAME_DEFAULT_OUTPUT_PLUG_8,
};

const unsigned int saiLegalChannels[] = { 1, 2, 6, 0 }; // GLOBAL: SHH 0x116eac58
}





































StdAudio::StdAudioSpeaker::StdAudioSpeaker() // FUNCTION: SHH 0x10c5d6e0
{

	m_Type = SA_ITEM_SPEAKER;
	m_bSerializeInContext = false;
	m_pMatListener = static_cast<TMatrix4*>(StdAudioMemory::Memalign(64, sizeof(TMatrix4)));
	if (m_pMatListener)
		m_pMatListener->Identity();
	SetID(SA_DEFAULT_OUTPUT_ID);
	SetName(StdAudioString(defaultOutputName));



}

StdAudio::StdAudioSpeaker::~StdAudioSpeaker() // FUNCTION: SHH 0x10c5d7b0
{
	if (m_pMatListener)
		StdAudioMemory::Free(m_pMatListener);
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::SetListenerMatrix(const TMatrix4& matrix) // FUNCTION: SHH 0x10c5d840
{
	TMatrix4 matInvertListener;
	Matrix4Inverse(&matInvertListener, &matrix);
	if (m_pMatListener)
		m_pMatListener->Set(matInvertListener);
	return SA_ERROR_OK;
}






const TMatrix4& StdAudio::StdAudioSpeaker::GetListenerMatrix() const // FUNCTION: SHH 0x10c5d910
{
	return *m_pMatListener;
}

unsigned int StdAudio::StdAudioSpeaker::GetPreferredChannels() const // FUNCTION: SHH 0x10c5d930
{
	return 2;
}


StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::CalculateEarCoefficientsFromAngle(const float fAngle, float* fScale, unsigned int nChannels) // FUNCTION: SHH 0x10c5d940
{
	float fDistance;
	for (unsigned int t = 0; t < csaunAngles; t++)
		fScale[t] = 0.0f;
	for (unsigned int t = 0; t < csaunAngles - 1; t++)
	{
		if (fAngle >= csafEarAngles[t] && fAngle < csafEarAngles[t + 1])
		{
			fDistance = csafEarAngles[t + 1] - csafEarAngles[t];
			fScale[csafEarChannelMapping[t]] += 1.0 - (fAngle - csafEarAngles[t]) / fDistance;
			fScale[csafEarChannelMapping[t + 1]] += 1.0 - (csafEarAngles[t + 1] - fAngle) / fDistance;
			++t;
		}
	}
	return SA_ERROR_OK;
}








StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::CreatePatchAndPlug(StdAudioString sBaseName, unsigned int nChannels, StdAudioPatchFloat** hpfNewPatch, StdAudioPlug** hpgNewPlug, StdAudioGroup* pInputPlugs) // FUNCTION: SHH 0x10c5dac0
{
	*hpfNewPatch = new StdAudioPatchFloat;

	(*hpfNewPatch)->Lock();
	(*hpfNewPatch)->m_bSerializeInContext = false;
	(*hpfNewPatch)->SetName(SA_NAME_DEFAULT_OUTPUT_PATCHES[nChannels]);
	(*hpfNewPatch)->Resize(nChannels * 1024);
	(*hpfNewPatch)->m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
	(*hpfNewPatch)->m_MinorType.m_NumChannels = static_cast<unsigned char>(nChannels);

	if (nChannels > 2)
	{
		(*hpfNewPatch)->SetInputAlignment(nChannels);
		(*hpfNewPatch)->SetOutputAlignment(nChannels);
	}
	if (nChannels == 1)
		(*hpfNewPatch)->SetOutputAlignment(1);
	(*hpfNewPatch)->m_MinorType.m_BitsPerSample = 32;
	(*hpfNewPatch)->m_MinorType.m_SampleRate = 44100;
	(*hpfNewPatch)->Unlock();

	switch (nChannels)
	{
	case 1:
		(*hpfNewPatch)->SetID(0x10700);
		break;
	case 2:
		(*hpfNewPatch)->SetID(0x10701);
		break;
	case 6:
		(*hpfNewPatch)->SetID(0x10702);
		break;
	case 8:
		(*hpfNewPatch)->SetID(0x10703);
		break;
	default:
		STDAUDIO_DEBUG("Don't know that patch type during creation");
		break;
	}

	InsertToPossessions((*hpfNewPatch)->m_Id);
	*hpgNewPlug = new StdAudioPlug;
	(*hpgNewPlug)->SetName(SA_NAME_DEFAULT_OUTPUT_PLUGS[nChannels]);
	InsertToPossessions((*hpgNewPlug)->m_Id);
	(*hpgNewPlug)->m_MajorType = (*hpfNewPatch)->m_MajorType;
	(*hpgNewPlug)->m_MinorType = (*hpfNewPatch)->m_MinorType;
	(*hpgNewPlug)->m_Patch = (*hpfNewPatch)->m_Id;
	(*hpgNewPlug)->m_Process = m_Id;
	(*hpgNewPlug)->m_bSerializeInContext = false;
	(*hpgNewPlug)->m_bIsInput = true;
	m_pInputPlugs->InsertLockless((*hpgNewPlug)->m_Id);
	return SA_ERROR_OK;
}






























StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::SetupPatches() // FUNCTION: SHH 0x10c5de00
{
	Lock();
	for (unsigned int t = 0; t < 8; t++)
	{
		m_pPatch[t] = 0;
		m_pPlug[t] = 0;
	}
	m_pInputPlugs = new StdAudioGroup;
	m_pInputPlugs->m_bSerializeInContext = false;
	m_InputPlugs = m_pInputPlugs->m_Id;
	InsertToPossessions(m_InputPlugs);

	const unsigned int* pnChannel = saiLegalChannels;
	while (*pnChannel)
	{
		CreatePatchAndPlug(defaultOutputName, *pnChannel, &m_pPatch[*pnChannel], &m_pPlug[*pnChannel], m_pInputPlugs);
		pnChannel++;
	}
	Unlock();
	return SA_ERROR_OK;
}















StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c5df70
{
	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::Attach() // FUNCTION: SHH 0x10c5df80
{




	m_bIsAttached = true;
	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::Detach() // FUNCTION: SHH 0x10c5dfa0
{
	if (!m_bIsAttached)
		return SA_INFORMATION_NOT_ATTACHED;
	Stop();
	Heartbeat(0.0);
	m_bIsAttached = false;
	return StdAudioPipe::Detach();

}

unsigned int StdAudio::StdAudioSpeaker::GetActualChannels() const // FUNCTION: SHH 0x10c5e000
{

	return 2;
}


StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::CopyAndDownmix5_1ToStereo(float* pfTarget, float* pfSource, unsigned int nActualSamples, unsigned int nChannels) // FUNCTION: SHH 0x10c5e010
{
	while (nActualSamples--)
	{
		pfTarget[0] = pfSource[0] * csafStereoDownmixLeft[0] +
			pfSource[1] * csafStereoDownmixLeft[1] +
			pfSource[2] * csafStereoDownmixLeft[2] +
			pfSource[3] * csafStereoDownmixLeft[3] +
			pfSource[4] * csafStereoDownmixLeft[4] +
			pfSource[5] * csafStereoDownmixLeft[5];
		pfTarget[1] = pfSource[0] * csafStereoDownmixRight[0] +
			pfSource[1] * csafStereoDownmixRight[1] +
			pfSource[2] * csafStereoDownmixRight[2] +
			pfSource[3] * csafStereoDownmixRight[3] +
			pfSource[4] * csafStereoDownmixRight[4] +
			pfSource[5] * csafStereoDownmixRight[5];
		pfSource += 6;
		pfTarget += nChannels;
	}
	return SA_ERROR_OK;
}













StdAudio::SA_ERROR StdAudio::StdAudioSpeaker::CopyAndConvertToWAVOrder(float* pfTarget, float* pfSource, unsigned int nActualSamples) // FUNCTION: SHH 0x10c5e180
{
	while (nActualSamples--)
	{
		pfTarget[0] = pfSource[0];
		pfTarget[1] = pfSource[2];
		pfTarget[2] = pfSource[1];
		pfTarget[3] = pfSource[5];
		pfTarget[4] = pfSource[3];
		pfTarget[5] = pfSource[4];
		pfSource += 6;
		pfTarget += 6;
	}
	return SA_ERROR_OK;
}





void StdAudio::StdAudioSpeaker::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5e200
{
	Halt();
}



























// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5e670 ??_EStdAudioSpeaker@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c5e6b0 ??1StdAudioCollector@StdAudio@@UAE@XZ
