#include "IRumbleRecorder.h"
#include "InstanceManager.h"
#include "GOTypes.h"
#include "StdFileName.h"
#include "StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "StdTextReader.h"
#include "CommandManager.h"
// include: c:\slayer\pc\slayer\stdglobal
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"





















INSTANCE_IMPLEMENT(IRumbleRecorder, IEntity) // FUNCTION: SHH 0x1037a740 // FUNCTION: SHH 0x1037a750 // FUNCTION: SHH 0x1037a760 // FUNCTION: SHH 0x1037a770 // FUNCTION: SHH 0x1037a780

IRumbleRecorder::IRumbleRecorder() // FUNCTION: SHH 0x1037a7c0
{
	managerFlags |= MANAGERFLAG_SINGLETON;
	m_bLogOut = false;
}

void IRumbleRecorder::PreCache() // STUB: SHH 0x1037a860 // Retail keeps pIF in a temporary and loads pRes at the call; Res() here stores its result before the arguments
{

	IStandard->base.pIF->Res()->PreCache(TString("%s\\%s", "GameInfo", "RumbleRecordings.pin"), RESOURCETYPE_PINTEXT, 0);
}




















































































void IRumbleRecorder::Quit() // FUNCTION: SHH 0x1037b180
{
	m_state = RR_None;
}

void IRumbleRecorder::Event_Delete() // FUNCTION: SHH 0x1037b1a0
{
	if (m_bLogOut)
		LogData();
	IObject::Event_Delete();
}


























void IRumbleRecorder::SetResolution(float resolution) // FUNCTION: SHH 0x1037b6d0
{
	m_recordResolution = resolution;
	if (m_recordResolution > 20.0)
		m_recordResolution = 20.0f;
}









































































void IRumbleRecorder::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x1037bb80
{
}


bool IRumbleRecorder::PlayRumble(unsigned char stream, const char* pName, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range) // FUNCTION: SHH 0x1037bb90
{
	if (stream >= INPUT_STREAM_COUNT)
		return false;

	if (IStandard->base.pIF->pDynamicParams->logRumble)
		Log(TString("Playing Rumble: %s Range: %.2f", pName ? pName : "NULL", range));

	for (int i = 0; i < m_dRecordedRumble.Length(); i++)
	{
		if (StrICmp(m_dRecordedRumble[i].m_name.GetBufPtr(), pName) == 0)
		{
			TRumbleRecorded* pRumble = new TRumbleRecorded(pName, i, time, fadeUpTime, fadeDownTime, bLoop, rumbleSource, range);
			m_state = RR_Playing;
			m_recordData.m_name = pName;
			if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->PlayRumble(stream, pRumble))
				delete pRumble;
			return true;
		}
	}


	return false;
}




void IRumbleRecorder::StartRecording(unsigned char stream, const char* pName) // FUNCTION: SHH 0x1037be20
{
	m_state = RR_Record;
	m_stream = stream;
	m_recordData.m_sampleResolution = m_recordResolution;
	m_recordData.m_name = pName;
	GetData(pName, m_recordData);
}

bool IRumbleRecorder::GetData(const char* pName, TRecordedRumble& data) // FUNCTION: SHH 0x1037be80
{
	for (int i = 0; i < m_dRecordedRumble.Length(); ++i)
	{
		if (StrICmp(m_dRecordedRumble[i].m_name.GetBufPtr(), pName) == 0)
		{
			data = m_dRecordedRumble[i];
			return true;
		}
	}
	return false;
}

void IRumbleRecorder::StopRecording() // FUNCTION: SHH 0x1037bf10
{
	m_state = RR_None;
}

void IRumbleRecorder::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1037bf30
{
	if (m_state == RR_Record || m_state == RR_Recording)
		Record(params.elapsed);

	IObject::Tick(params);
}

void IRumbleRecorder::Record(float deltaTime) // FUNCTION: SHH 0x1037bf80
{
	float left = LeftMotorInput();
	float right = RightMotorInput();
	switch (m_state)
	{
	case RR_Record:
		if (left > 0.0f || right > 0.0f)
		{
			NewRecord();
			RecordSample(left, right);
		}
		break;
	case RR_Recording:
		m_timeRecordingSample += deltaTime;
		if (m_timeRecordingSample > 1.0f / m_recordResolution)
		{
			m_timeRecordingSample -= 1.0f / m_recordResolution;
			RecordSample(left, right);

		}
		if (left <= 0.0f && right <= 0.0f)
		{
			m_timeNoInput += deltaTime;
			if (m_timeNoInput > 0.5f)
			{
				SaveRecord();
				m_state = RR_Record;
			}
		}
		else
			m_timeNoInput = 0.0f;
		break;
	}
}

void IRumbleRecorder::SaveRecord() // FUNCTION: SHH 0x1037c130
{
	m_bLogOut = true;

	while (m_recordData.m_left.Length() > m_lastInterestingIndex)
	{
		m_recordData.m_left.Remove(m_recordData.m_left.Length() - 1);
		m_recordData.m_right.Remove(m_recordData.m_right.Length() - 1);
	}


	for (int i = 0; i < m_dRecordedRumble.Length(); i++)
	{
		if (StrICmp(m_dRecordedRumble[i].m_name.GetBufPtr(), m_recordData.m_name.GetBufPtr()) == 0)
		{
			m_dRecordedRumble.At(i) = m_recordData;
			return;
		}
	}

	m_dRecordedRumble.Add(m_recordData);
}

void IRumbleRecorder::NewRecord() // FUNCTION: SHH 0x1037c250
{
	m_state = RR_Recording;
	m_recordData.Clear();
	m_timeNoInput = 0.0f;
	m_lastInterestingIndex = 0;
	m_timeRecordingSample = 0.0f;
	TRumble* pRumble = new TRumbleRecorded(m_recordData.m_name.GetBufPtr(), -1, 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->PlayRumble(m_stream, pRumble);
}

void IRumbleRecorder::RecordSample(float left, float right) // FUNCTION: SHH 0x1037c370
{
	MClamp(left, 0.0f, 1.0f); // the clamped values are discarded: the samples below take the raw inputs
	MClamp(right, 0.0f, 1.0f);
	unsigned char leftByte = (unsigned char)(left * 255.0f);
	unsigned char rightByte = (unsigned char)(right * 255.0f);
	m_recordData.m_left.Add(leftByte);
	m_recordData.m_right.Add(rightByte);

	if (left > 0.0f || right > 0.0f)
		m_lastInterestingIndex = m_recordData.m_left.Length();
}

float IRumbleRecorder::LeftMotorInput() // FUNCTION: SHH 0x1037c4c0
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandAmount(m_stream, 0x1e, true, 0); // command 0x1e: the id is not named in the evidence
}

float IRumbleRecorder::RightMotorInput() // FUNCTION: SHH 0x1037c4f0
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandAmount(m_stream, 0x1f, true, 0); // command 0x1f: the id is not named in the evidence
}

TRecordedRumble::TRecordedRumble() // FUNCTION: SHH 0x1037c520
{
	m_sampleResolution = 10.0f;
	Clear();
}

void TRecordedRumble::Clear() // FUNCTION: SHH 0x1037c5b0
{
	m_left.Clear();
	m_right.Clear();

}


#include "StdDynArray.hpp"

// FUNCTION: SHH 0x1037cf10 ??_EIRumbleRecorder@@UAEPAXI@Z
// FUNCTION: SHH 0x1037cf50 ??1TRecordedRumble@@QAE@XZ
// FUNCTION: SHH 0x1037cfd0 ??1IRumbleRecorder@@UAE@XZ
// FUNCTION: SHH 0x1037d0a0 ??4TRecordedRumble@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1037d910 ??0TRecordedRumble@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1037e030 ??_GTRecordedRumble@@QAEPAXI@Z
// FUNCTION: SHH 0x1037e610 ??_E?$TScriptDefTemplate@UIRumbleRecorder@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1037d340 ?Remove@?$TArray@E@@QAE_NH@Z
// FUNCTION: SHH 0x1037d9c0 ??0?$TArray@E@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1037dd30 ??$Add@PBE@?$TArray@E@@QAEXPBE0@Z

template bool TArray<unsigned char>::Remove(int);
template TArray<unsigned char>::TArray(TArray<unsigned char> const&);
template void TArray<unsigned char>::Add<unsigned char const*>(unsigned char const*, unsigned char const*);
// FUNCTION: SHH 0x1037d3b0 ??0?$TArray@UTRecordedRumble@@@@QAE@XZ
template TArray<TRecordedRumble>::TArray();
// FUNCTION: SHH 0x1037d430 ??1?$TArray@UTRecordedRumble@@@@UAE@XZ
template TArray<TRecordedRumble>::~TArray();
// FUNCTION: SHH 0x1037d550 ?OnHeapSwitch@?$TArray@UTRecordedRumble@@@@UAEXXZ
template void TArray<TRecordedRumble>::OnHeapSwitch();
// FUNCTION: SHH 0x1037d590 ?OnHeapReset@?$TArray@UTRecordedRumble@@@@UAEXXZ
template void TArray<TRecordedRumble>::OnHeapReset();
// FUNCTION: SHH 0x1037d680 ?Add@?$TArray@UTRecordedRumble@@@@QAEHABUTRecordedRumble@@@Z
template int TArray<TRecordedRumble>::Add(TRecordedRumble const&);
// FUNCTION: SHH 0x1037db20 ?At@?$TArray@UTRecordedRumble@@@@QAEAAUTRecordedRumble@@H@Z
template TRecordedRumble& TArray<TRecordedRumble>::At(int);
// FUNCTION: SHH 0x1037dc10 ?Expand@?$TArray@UTRecordedRumble@@@@AAEXH@Z
template void TArray<TRecordedRumble>::Expand(int);
// FUNCTION: SHH 0x1037dcb0 ?MoveToNewBuffer@?$TArray@UTRecordedRumble@@@@AAEXXZ
template void TArray<TRecordedRumble>::MoveToNewBuffer();
// FUNCTION: SHH 0x1037dd70 ?SetAllocLength@?$TArray@UTRecordedRumble@@@@QAEXH@Z
template void TArray<TRecordedRumble>::SetAllocLength(int);
// FUNCTION: SHH 0x1037df20 ?Allocate@?$TArray@UTRecordedRumble@@@@CAPAUTRecordedRumble@@H@Z
template TRecordedRumble* TArray<TRecordedRumble>::Allocate(int);
// FUNCTION: SHH 0x1037e0d0 ?Erase@?$TArray@UTRecordedRumble@@@@QAEXPAUTRecordedRumble@@0@Z
template void TArray<TRecordedRumble>::Erase(TRecordedRumble*, TRecordedRumble*);
// FUNCTION: SHH 0x1037df70 ??$UninitializedCopy@PAUTRecordedRumble@@PAU1@@opt@@YAXPAUTRecordedRumble@@00@Z
template void opt::UninitializedCopy<TRecordedRumble*, TRecordedRumble*>(TRecordedRumble*, TRecordedRumble*, TRecordedRumble*);

// FUNCTION: SHH 0x1037e1f0 ??$Move@PAUTRecordedRumble@@PAU1@@opt@@YAXPAUTRecordedRumble@@00@Z
template void opt::Move<TRecordedRumble*, TRecordedRumble*>(TRecordedRumble*, TRecordedRumble*, TRecordedRumble*);

// FUNCTION: SHH 0x1037d8d0 ??_E?$TArray@UTRecordedRumble@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1037da90 ?Add@?$TArray@E@@QAEXABU1@@Z
template void TArray<unsigned char>::Add(TArray<unsigned char> const&);
// FUNCTION: SHH 0x1037d270 ??4?$TArray@E@@QAEAAU0@ABU0@@Z
template TArray<unsigned char>& TArray<unsigned char>::operator=(TArray<unsigned char> const&);

// FUNCTION: SHH 0x1037e2c0 ?CreateInstance@?$TScriptDefTemplate@UIRumbleRecorder@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IRumbleRecorder>::CreateInstance();
// FUNCTION: SHH 0x1037e440 ?GetTypeInfo@?$TScriptDefTemplate@UIRumbleRecorder@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IRumbleRecorder>::GetTypeInfo();
// FUNCTION: SHH 0x1037e470 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRumbleRecorder@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IRumbleRecorder>::CreateDefaultInstance();
// FUNCTION: SHH 0x1037d110 ??C?$TResource@UTTextReader@@@@QAEPAUTTextReader@@XZ
template TTextReader* TResource<TTextReader>::operator->();

// IRumbleRecorder::StopRumble
bool IRumbleRecorder::StopRumble(unsigned char stream, const char* pName) // FUNCTION: SHH 0x1037bdf0
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StopRumble(stream, pName);
}
