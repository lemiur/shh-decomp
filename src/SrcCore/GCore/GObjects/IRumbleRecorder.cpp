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
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
static inline TEInterface* Interface_GetGameInterface() { return IStandard->base.pIF; }



















INSTANCE_IMPLEMENT(IRumbleRecorder, IEntity) // FUNCTION: SHH 0x1037a740 // FUNCTION: SHH 0x1037a750 // FUNCTION: SHH 0x1037a760 // FUNCTION: SHH 0x1037a770 // FUNCTION: SHH 0x1037a780
// Starts as a singleton that has nothing to write to the log.
IRumbleRecorder::IRumbleRecorder() // FUNCTION: SHH 0x1037a7c0
{
	managerFlags |= MANAGERFLAG_SINGLETON;
	m_bLogOut = false;
}
// Requests the file with the recorded rumbles.
void IRumbleRecorder::PreCache() // FUNCTION: SHH 0x1037a860
{

	IEngine()->pRes->PreCache(TString("%s\\%s", "GameInfo", "RumbleRecordings.pin"), RESOURCETYPE_PINTEXT, 0);
}

// Reads the recorded rumbles from RumbleRecordings.pin. Fails if the file is missing or has errors.
bool IRumbleRecorder::Init() // FUNCTION: SHH 0x1037a900
{
	m_state = RR_None;
	m_recordResolution = 10.0f;
	if (!IObject::Init())
		return false;


	if (m_dRecordedRumble.Length() > 0)
		return true;

	ASSERTMSG(Interface_GetGameInterface()->pRes, "Resource Manager not allocated.");


	TTextReaderParams params("", "\x27\"", " \t", "#");
	params.bIgnoreEmptyLines = true;
	params.bReturnBlankEntries = false;

	TResource<TTextReader> pReader;
	Interface_GetGameInterface()->pRes->GetResource(pReader, TString("%s\\%s", "GameInfo", "RumbleRecordings.pin"), RESOURCETYPE_PINTEXT);
	Interface_GetGameInterface()->Res()->Lock(pReader.m_pResBase, &params);




	if (!pReader.IsPtrValid() || pReader->m_dErrors.Length() != 0)
		return false;






	unsigned int line = 0;

	if (pReader->nLines == 0)
		return true;

	while (true)
	{
		TRecordedRumble rumble;


		ASSERTMSG(pReader->GetLineStringCount( line ) == 2, TErrorString("Expected \x27nameOfRumble resolution\x27 but got: \x27%s\x27", pReader->GetString(line)));
		rumble.m_name = pReader->GetLineString(line, 0);


		float resolution = TString(pReader->GetLineString(line, 1)).ToFloat();
		ASSERTMSG(resolution > 0, "Resolution must be greater than 0.");
		rumble.m_sampleResolution = resolution;
		if (rumble.m_sampleResolution > 20.0)
			rumble.m_sampleResolution = 20.0f;


		if (++line >= pReader->nLines) break;
		for (int n = 0; n < pReader->GetLineStringCount(line); ++n)
		{
			float fValue = TString(pReader->GetLineString(line, n)).ToFloat();
			MClamp(fValue, 0.0f, 1.0f); // original bug: return value discarded
			rumble.m_left.Add((unsigned char)(fValue * 255.0f));
		}


		if (++line >= pReader->nLines) break;
		for (int n = 0; n < pReader->GetLineStringCount(line); ++n)
		{
			float fValue = TString(pReader->GetLineString(line, n)).ToFloat();
			MClamp(fValue, 0.0f, 1.0f); // original bug: return value discarded
			rumble.m_right.Add((unsigned char)(fValue * 255.0f));
		}


		m_dRecordedRumble.Add(rumble);

		if (++line >= pReader->nLines) break;
	}

	Interface_GetGameInterface()->Res()->Unlock(pReader.m_pResBase, false, false);

	return true;
}
// Stops recording; a rumble that is still being recorded is not saved.
void IRumbleRecorder::Quit() // FUNCTION: SHH 0x1037b180
{
	m_state = RR_None;
}
// Writes the rumbles to the log before it is deleted, if any were recorded in this session.
void IRumbleRecorder::Event_Delete() // FUNCTION: SHH 0x1037b1a0
{
	if (m_bLogOut)
		LogData();
	IObject::Event_Delete();
}


// Writes all recorded rumbles to the log in the format of the rumble file.
void IRumbleRecorder::LogData() // FUNCTION: SHH 0x1037b1e0
{
	Log("----------------- RUMBLE DATA --------------------");
	Log("");
	for (int i = 0; i < m_dRecordedRumble.Length(); ++i)
	{
		Log(TString("%s %.2f", *m_dRecordedRumble[i].m_name, m_dRecordedRumble[i].m_sampleResolution));
		TString left;
		for (int j = 0; j < m_dRecordedRumble[i].m_left.Length(); ++j)
			left.Append(TString("%.2f ", (float)m_dRecordedRumble[i].m_left[j] / 255.0f));
		Log(left);
		TString right;
		for (int j = 0; j < m_dRecordedRumble[i].m_right.Length(); ++j)
			right.Append(TString("%.2f ", (float)m_dRecordedRumble[i].m_right[j] / 255.0f));
		Log(right);
		Log("");
	}
	Log("--------------------------------------------------");
}



// Sets how many samples per second new recordings use, up to 20.
void IRumbleRecorder::SetResolution(float resolution) // FUNCTION: SHH 0x1037b6d0
{
	m_recordResolution = resolution;
	if (m_recordResolution > 20.0)
		m_recordResolution = 20.0f;
}

// Gives both motor strengths at a moment in a recording, blending samples. It repeats until timeToPlay if that
// is above 0; index -1 reads the recording in progress. Returns false once it is over or if rumble is off.
bool IRumbleRecorder::Read(int index, float time, float timeToPlay, float& left, float& right) // FUNCTION: SHH 0x1037b720
{
	left = 0.0f;
	right = 0.0f;
	ASSERTMSG(index == -1 || ( index >= 0 && index < m_dRecordedRumble.Length()), TErrorString("Bad index - Internal Error with RumbleRecorder - Tell Michel."));
	TRecordedRumble* pRumble = index >= 0 ? &m_dRecordedRumble[index] : &m_recordData;
	int maxCount = MMax(pRumble->m_left.Length(), pRumble->m_right.Length());
	int s1 = (int)(pRumble->m_sampleResolution * time);
	int s2 = s1 + 1;
	if (s2 >= pRumble->m_left.Length())
		s2 = s1;
	if ((time > timeToPlay && timeToPlay > 0.0f) || !IStandard->base.pIF->pDynamicParams->rumble)
		return false;
	if (timeToPlay > 0.0f)
	{
		while (s1 >= pRumble->m_left.Length())
			s1 -= pRumble->m_left.Length();
		s2 = s1 + 1;
		if (s2 >= pRumble->m_left.Length())
			s2 = 0;
	}
	else
	{
		if (index != -1 && s1 >= maxCount)
			return false;
		if (index == -1 && s1 >= maxCount + 30)
			return false;
	}
	float leftStart = 0.0f;
	float left2 = 0.0f;
	float rightStart = 0.0f;
	float r2 = 0.0f;
	if (s1 < pRumble->m_left.Length())
		leftStart = (float)pRumble->m_left[s1] / 255.0f;
	if (s2 < pRumble->m_left.Length())
		left2 = (float)pRumble->m_left[s2] / 255.0f;
	if (s1 < pRumble->m_right.Length())
		rightStart = (float)pRumble->m_right[s1] / 255.0f;
	if (s2 < pRumble->m_right.Length())
		r2 = (float)pRumble->m_right[s2] / 255.0f;
	else
		r2 = rightStart;
	float period = 1.0f / pRumble->m_sampleResolution;
	float t = time;
	while (t > period)
		t -= period;
	t /= period;
	left = leftStart + (left2 - leftStart) * t;
	right = rightStart + (r2 - rightStart) * t;
	return true;
}


















// Draws nothing.
void IRumbleRecorder::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x1037bb80
{
}

// Plays a recorded rumble on a player's controller. Returns false if there is none by that name.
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
bool IRumbleRecorder::StopRumble(unsigned char stream, const char* pName) // FUNCTION: SHH 0x1037bdf0
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StopRumble(stream, pName);
}
void IRumbleRecorder::StartRecording(unsigned char stream, const char* pName) // FUNCTION: SHH 0x1037be20
{
	m_state = RR_Record;
	m_stream = stream;
	m_recordData.m_sampleResolution = m_recordResolution;
	m_recordData.m_name = pName;
	GetData(pName, m_recordData);
}
// Copies the recorded rumble with this name. Returns false if there is none.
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
// Stops recording; a rumble that is still being recorded is not saved.
void IRumbleRecorder::StopRecording() // FUNCTION: SHH 0x1037bf10
{
	m_state = RR_None;
}
// Samples the controller while recording, but is not called: the recorder starts without the tick flag.
void IRumbleRecorder::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1037bf30
{
	if (m_state == RR_Record || m_state == RR_Recording)
		Record(params.elapsed);

	IObject::Tick(params);
}
// Starts recording at the first motor input, and saves after half a second without any.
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
// Cuts the silence at the end and stores the recording, replacing one with the same name.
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
// Starts an empty recording and plays it on the controller while it is being made.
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
// Adds one sample for each motor and notes where the last one with any strength is.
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
// Returns how strongly the control for COMMAND_EXT_7 is pressed, which sets the left motor's strength.
float IRumbleRecorder::LeftMotorInput() // FUNCTION: SHH 0x1037c4c0
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandAmount(m_stream, 0x1e, true, 0); // command 0x1e: the id is not named in the evidence
}
// Returns how strongly the control for COMMAND_EXT_8 is pressed, which sets the right motor's strength.
float IRumbleRecorder::RightMotorInput() // FUNCTION: SHH 0x1037c4f0
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandAmount(m_stream, 0x1f, true, 0); // command 0x1f: the id is not named in the evidence
}
// Starts empty, at 10 samples per second.
TRecordedRumble::TRecordedRumble() // FUNCTION: SHH 0x1037c520
{
	m_sampleResolution = 10.0f;
	Clear();
}
// Removes all samples but keeps the name and the sample rate.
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




// FUNCTION: SHH 0x1037d3b0 ??0?$TArray@UTRecordedRumble@@@@QAE@XZ

// FUNCTION: SHH 0x1037d430 ??1?$TArray@UTRecordedRumble@@@@UAE@XZ

// FUNCTION: SHH 0x1037d550 ?OnHeapSwitch@?$TArray@UTRecordedRumble@@@@UAEXXZ

// FUNCTION: SHH 0x1037d590 ?OnHeapReset@?$TArray@UTRecordedRumble@@@@UAEXXZ

// FUNCTION: SHH 0x1037d680 ?Add@?$TArray@UTRecordedRumble@@@@QAEHABUTRecordedRumble@@@Z

// FUNCTION: SHH 0x1037db20 ?At@?$TArray@UTRecordedRumble@@@@QAEAAUTRecordedRumble@@H@Z

// FUNCTION: SHH 0x1037dc10 ?Expand@?$TArray@UTRecordedRumble@@@@AAEXH@Z

// FUNCTION: SHH 0x1037dcb0 ?MoveToNewBuffer@?$TArray@UTRecordedRumble@@@@AAEXXZ

// FUNCTION: SHH 0x1037dd70 ?SetAllocLength@?$TArray@UTRecordedRumble@@@@QAEXH@Z

// FUNCTION: SHH 0x1037df20 ?Allocate@?$TArray@UTRecordedRumble@@@@CAPAUTRecordedRumble@@H@Z

// FUNCTION: SHH 0x1037e0d0 ?Erase@?$TArray@UTRecordedRumble@@@@QAEXPAUTRecordedRumble@@0@Z

// FUNCTION: SHH 0x1037df70 ??$UninitializedCopy@PAUTRecordedRumble@@PAU1@@opt@@YAXPAUTRecordedRumble@@00@Z


// FUNCTION: SHH 0x1037e1f0 ??$Move@PAUTRecordedRumble@@PAU1@@opt@@YAXPAUTRecordedRumble@@00@Z


// FUNCTION: SHH 0x1037d8d0 ??_E?$TArray@UTRecordedRumble@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1037da90 ?Add@?$TArray@E@@QAEXABU1@@Z

// FUNCTION: SHH 0x1037d270 ??4?$TArray@E@@QAEAAU0@ABU0@@Z


// FUNCTION: SHH 0x1037e2c0 ?CreateInstance@?$TScriptDefTemplate@UIRumbleRecorder@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1037e440 ?GetTypeInfo@?$TScriptDefTemplate@UIRumbleRecorder@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1037e470 ?CreateDefaultInstance@?$TScriptDefTemplate@UIRumbleRecorder@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1037d110 ??C?$TResource@UTTextReader@@@@QAEPAUTTextReader@@XZ







