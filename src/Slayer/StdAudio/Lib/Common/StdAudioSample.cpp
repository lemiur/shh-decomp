#include "../../StdAudioPlayer.h"
#include "StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "../../../Standard/StdSimple.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdAudioDebug.h"
#include "StdAudioMemory.h"
#include "../../../Standard/StdMemory.h"
#include "StdFile.h"
#include "../../../Standard/StdFileSystem.h"
#include "../../../StdOS/PC/StdFilePC.h"
#include <TXMLPropertyFormatter.hpp>
#include "../../StdAudioFilter.h"







// Starts without a file, without data and not connected to an output patch.
StdAudio::StdAudioSample::StdAudioSample() // FUNCTION: SHH 0x10c5b060
{
	m_nReadHead = 0;
	m_Length = 0;
	m_pBuffer = 0;
	m_pbOutput = 0;
	m_Type = SA_ITEM_SAMPLE;
	m_Size = sizeof(StdAudioSample);
}

// Frees the sample data. With a resource manager it only unlocks the resource, so data that was loaded from a
// file is leaked.
StdAudio::StdAudioSample::~StdAudioSample() // FUNCTION: SHH 0x10c5b110
{
	FreeBuffer();
}
// Loads the whole sample file into the audio memory pool. Fails if the file is missing or empty.
StdAudio::SA_ERROR StdAudio::StdAudioSample::LoadAsStdFile() // FUNCTION: SHH 0x10c5b180
{
	unsigned int nFileLength;

	if (m_FileName == "")
		return SA_ERROR_SERIALIZATION_FAILED;

	if (!StdFile::Exists(*m_FileName, false))
	{
		STDAUDIO_DEBUG(*TString("File not found: %s", *m_FileName));
		return SA_ERROR_SERIALIZATION_FAILED;
	}

	nFileLength = StdFile::Length(*m_FileName);

	m_Length = nFileLength;

	if (!m_Length || m_Length < 0)
		return SA_ERROR_CANNOT_ATTACH;


	if (m_pBuffer)
		StdAudioMemory::Free(m_pBuffer);




	Mem_PushCategory("StdAudioSample buffer", MEMORYGROUP_AUDIO);

	m_pBuffer = reinterpret_cast<StdAudioObject*>(StdAudioMemory::Malloc(m_Length));
	if (m_pBuffer)
	{
		char pFilename[256];
		SlayerFileSystem().ConstructFullFilename(pFilename, *m_FileName, false);

		if (!StdOSFile::ReadFileIntoBuffer(pFilename, m_pBuffer, m_Length))
		{

			Mem_PopCategory("StdAudioSample buffer");
			return SA_ERROR_OK;
		}
		else
		{
			STDAUDIO_DEBUG(*TString("Cannot read sample %s", *m_FileName));
			Mem_PopCategory("StdAudioSample buffer");
			return SA_ERROR_CANNOT_ATTACH;
		}
	}
	else
	{
		STDAUDIO_DEBUG(*TString("Cannot allocate memory for sample %s", *m_FileName));
		Mem_PopCategory("StdAudioSample buffer");
		return SA_ERROR_CANNOT_ATTACH;
	}
}

// Gets the sample from the resource manager and locks it. Reports samples larger than 512 KB.
StdAudio::SA_ERROR StdAudio::StdAudioSample::LoadAsResource() // FUNCTION: SHH 0x10c5b560
{
	if (m_pContext->GetFileAccessMethod() == SA_USING_RESOURCE_MANAGER)
	{










		if (m_FileName == "")
			return SA_ERROR_SERIALIZATION_FAILED;

		TFileName tfnSampleFileIn(*m_FileName, LOWERCASE);

		TFileName tfnSampleFileOut;
		if (!IStandard->base.pIF->pRes->QueryPath(tfnSampleFileIn.GetFile(REMOVE_EXT), RESOURCETYPE_OGG_VORBIS, tfnSampleFileOut))
			return SA_ERROR_SERIALIZATION_FAILED;

		Mem_PushCategory("StdAudioSample resource", MEMORYGROUP_AUDIO);

		if (IStandard->base.pIF->pRes && IStandard->base.pIF->pRes->IsPreCaching())
			IStandard->base.pIF->pRes->PreCache(tfnSampleFileIn, RESOURCETYPE_OGG_VORBIS, 0);

		IStandard->base.pIF->pRes->GetResource(m_rSampleMemory, tfnSampleFileIn, RESOURCETYPE_OGG_VORBIS);
		IStandard->base.pIF->pRes->Lock(tfnSampleFileIn, RESOURCETYPE_OGG_VORBIS, 0);
		Mem_PopCategory("StdAudioSample resource");

		if (m_rSampleMemory.IsPtrValid())
		{
			m_Length = *reinterpret_cast<unsigned int*>(m_rSampleMemory.GetPtr());
			m_pBuffer = reinterpret_cast<StdAudioObject*>(reinterpret_cast<char*>(m_rSampleMemory.GetPtr()) + 4);

			if (m_Length > 524288)
			{
				STDAUDIO_DEBUG(*TString("Memory-resident sample %s length is %d!  Notify audio designer!", *m_FileName, m_Length));
			}

			return SA_ERROR_OK;
		}
		return SA_ERROR_CANNOT_ATTACH;
	}
	else
	{
		return SA_WARNING_NOT_IMPLEMENTED;
	}
}
// Loads the sample data ahead of playback: from the resource manager if possible, otherwise from the file.
StdAudio::SA_ERROR StdAudio::StdAudioSample::Prebuffer() // FUNCTION: SHH 0x10c5b9a0
{
	if (m_pContext->GetFileAccessMethod() == SA_USING_RESOURCE_MANAGER)
	{
		if (!IsError(LoadAsResource()))
			return SA_ERROR_OK;
	}

	return LoadAsStdFile();






















}
// Switches to another file name and loads that sample.
StdAudio::SA_ERROR StdAudio::StdAudioSample::Prebuffer(StdAudio::StdAudioString fileName) // FUNCTION: SHH 0x10c5b9e0
{
	m_FileName = fileName;
	return Prebuffer();
}
void StdAudio::StdAudioSample::FreeBuffer() // FUNCTION: SHH 0x10c5ba50
{
	if (m_pBuffer)
	{
		switch (m_pContext->GetFileAccessMethod())
		{
			case SA_USING_STD_FILE:
				StdAudioMemory::Free(m_pBuffer);
				break;
			case SA_USING_RESOURCE_MANAGER:

				IStandard->base.pIF->Res()->Unlock(m_rSampleMemory.m_pResBase, false, false);
				break;


			default:
				STDAUDIO_DEBUG("Unknown file access method");
				break;
		}
		m_pBuffer = 0;
	}
}
unsigned int StdAudio::StdAudioSample::GetDataLength() // FUNCTION: SHH 0x10c5bb10
{
	if (m_Length)
		return m_Length;
	return SA_ERROR_UNKNOWN_LENGTH;

}
// Rewinds the sample to its beginning.
StdAudio::SA_ERROR StdAudio::StdAudioSample::Reset() // FUNCTION: SHH 0x10c5bb40
{
	m_nReadHead = 0;
	return StdAudioProcess::Reset();

}

// Adds nothing of its own; events get the processing that is common to all processes.
StdAudio::SA_ERROR StdAudio::StdAudioSample::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c5bb60
{
	switch (pCurrentEvent->m_EventType)
	{
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);









}

// Copies sample bytes to the output patch. At the end it wraps around if the player loops, or else stops.
StdAudio::SA_ERROR StdAudio::StdAudioSample::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c5bb90
{
	char* pbOutput;
	unsigned int nActualSamples;
	bool bSamplesWritten = false;
	unsigned int nRequestedSamples = DetermineFramesToProcess(timeToWork) * 64;
	nRequestedSamples = 65536;
	if (!m_pbOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (IsError(m_pbOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;

	if (m_pbOutput && m_pbOutput->HasWriters())
		m_pbOutput->Heartbeat(0.0);
	m_pbOutput->AcquireInputBuffer(nRequestedSamples, &pbOutput, nActualSamples);
	if (nActualSamples)
		bSamplesWritten = true;

	if (m_pParentPlayer && m_pParentPlayer->WillLoop())
	{
		while (nActualSamples--)
		{
			m_nReadHead %= m_Length;
			*pbOutput++ = reinterpret_cast<char*>(m_pBuffer)[m_nReadHead++];
		}
	}
	else
	{
		while (nActualSamples--)
		{
			if (m_nReadHead >= m_Length)
			{
				Stop();
				break;
			}
			*pbOutput++ = reinterpret_cast<char*>(m_pBuffer)[m_nReadHead++];
		}
	}
	m_pbOutput->ReleaseInputBuffer();
	if (bSamplesWritten)
	{
	}
	m_pbOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
}































// Serializes the file name, which is written without its folder and extension. After reading, the name points
// into a temporary string that does not outlive this call.
void StdAudio::StdAudioSample::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c5bd80
{
	StdAudioProcess::XML_Serialize(f);

	if (f.XML_IsReading())
	{
		STDAUDIO_DEBUG("Serializing into temp space!");
		TString fileName(*m_FileName);
		f.XML_Attr("FileName", fileName);
		m_FileName = fileName.GetBufPtr();
	}
	else
	{

		TString fileName;
		if (!m_FileName.IsEmpty())
		{
			TFileName tfnFile(*m_FileName, LOWERCASE);
			fileName = tfnFile.GetFile(REMOVE_EXT);
		}

		f.XML_Attr("FileName", fileName);
	}
}
// Loads the sample if needed and caches the byte patch that it writes to. Fails without a file name.
StdAudio::SA_ERROR StdAudio::StdAudioSample::Attach() // FUNCTION: SHH 0x10c5bf10
{
	if (m_FileName == "")
		return SA_ERROR_CANNOT_ATTACH;
	if (CountOutputPlugs() != 1)
		return SA_ERROR_CANNOT_ATTACH;

	StdAudioPlug* ppOutput = GetOutputPlug();
	if (ppOutput->m_MajorType != SA_PATCH_AUDIO || ppOutput->m_MinorType.m_Intrinsic != SA_INTRINSIC_BYTE)
	{
		ppOutput->Unlock();
		return SA_ERROR_CANNOT_ATTACH;
	}
	ppOutput->Unlock();

	if (!m_pBuffer)
	{
		if (IsError(Prebuffer()))
			return SA_ERROR_CANNOT_ATTACH;
	}

	m_pbOutput = GetOutputPatch<StdAudioPatchByte>();
	if (IsError(m_pbOutput))
		return SA_ERROR_CANNOT_ATTACH;
	m_pbOutput->SetInputAlignment(1);
	m_pbOutput->Unlock();
	return StdAudioProcess::Attach();



}
// Forgets the output patch and frees the sample data, but does not mark the process as detached.
StdAudio::SA_ERROR StdAudio::StdAudioSample::Detach() // FUNCTION: SHH 0x10c5c020
{
	m_pbOutput = 0;
	FreeBuffer();
	return SA_ERROR_OK;
}
// Creates the "Output" plug for bytes and the group that holds it, if they do not exist yet.
StdAudio::SA_ERROR StdAudio::StdAudioSample::CreatePlugs() // FUNCTION: SHH 0x10c5c040
{ // The allocator's temporary frame differs, and the map extent includes an adjacent XML helper.
	StdAudioGroup* pgOutputs = 0;
	StdAudioPlug* pplOutput = 0;
	unsigned int nOutputs = CountOutputPlugs();

	Mem_PushCategory("Sample plugs", MEMORYGROUP_AUDIO);

	if (!m_OutputPlugs)
	{
		pgOutputs = new StdAudioGroup;
		pgOutputs->Lock();
		InsertToPossessions(pgOutputs->m_Id);
		m_OutputPlugs = pgOutputs->m_Id;
	}

	if (!nOutputs)
	{
		pplOutput = new StdAudioPlug;
		pplOutput->Lock();
		InsertToPossessions(pplOutput->m_Id);
		pplOutput->SetName(StdAudioString("Output"));
		pplOutput->m_Process = m_Id;
		pplOutput->m_bIsInput = false;
		pplOutput->m_MinorType.m_Format = SA_PATCH_RAW;
		pplOutput->m_MinorType.m_Intrinsic = SA_INTRINSIC_BYTE;
		pplOutput->m_MinorType.m_BitsPerSample = 8;
	}

	Mem_PopCategory("Sample plugs");

	if (pgOutputs && pplOutput)
	{
		pgOutputs->InsertLockless(pplOutput->m_Id);
		pgOutputs->Unlock();
		pplOutput->Unlock();
	}

	return StdAudioEmitter::CreatePlugs();
}








// Compiler-generated in this object:
// FUNCTION: SHH 0x10c5c8a0 ??1StdAudioEmitter@StdAudio@@UAE@XZ
// FUNCTION: SHH 0x10c5c9e0 ??_GStdAudioSource@StdAudio@@UAEPAXI@Z
// FUNCTION: SHH 0x10c5ca40 ??_GStdAudioSample@StdAudio@@UAEPAXI@Z

// FUNCTION: SHH 0x10c5ca80 ?AcquireInputBuffer@?$StdAudioPatchBase@D@StdAudio@@QAE?AW4SA_ERROR@2@IPAPADAAI@Z
// Recover the byte patch's input-buffer template.
// FUNCTION: SHH 0x10c5cd20 ?ReleaseInputBuffer@?$StdAudioPatchBase@D@StdAudio@@QAE?AW4SA_ERROR@2@XZ
// Recover the byte patch's release template.
