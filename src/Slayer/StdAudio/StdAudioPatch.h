#ifndef STDAUDIOPATCH_H
#define STDAUDIOPATCH_H
#include <string.h>
#include "StdAudioProcess.h"
#include "StdAudioPatchType.h"
#include "StdAudioBuffer.h"
#include "Lib/Common/StdAudioDebug.h"
#include <limits.h>
#include "StdAudioEvent.h"
#include <TXMLPropertyFormatter.h>
#include "StdAudioContext.h"
namespace StdAudio
{
template <class T>
struct StdAudioPatchBase : public StdAudioProcess
{
	SA_PATCH_MAJOR_TYPE m_MajorType;
	StdAudioPatchMinorType m_MinorType;
	StdAudioSafeBool m_bBufferEnabled;
	StdAudioSafeBool unk5C;
protected:
	unsigned int m_nWriters;
	unsigned int m_nReaders;
	int m_idReader;
	unsigned int m_InputRangeBegin;
	unsigned int m_InputRangeEnd;
	unsigned int m_OutputRangeEnd;
	unsigned int m_OutputRangeBegin;
	unsigned int m_BufferLengthThisCycle;
	unsigned int m_BufferLengthNextCycle;
	unsigned short m_nInputAlignment;
	unsigned short m_nOutputAlignment;
	volatile bool m_bInputJustReceivedHeartbeat; // volatile: producer and consumer heartbeat flags
	volatile bool m_bOutputJustReceivedHeartbeat; // volatile: producer and consumer heartbeat flags
	StdAudioBuffer<T> m_Buffer;
	StdAudioLock m_LockBufferResize;
	unsigned int m_nActualBufferLength;
public:
	StdAudioPatchBase();
	StdAudioPatchBase(SA_PATCH_MAJOR_TYPE*, StdAudioPatchMinorType*);
	void SetInputAlignment(const unsigned int newAlignment) { m_nInputAlignment = static_cast<unsigned short>(newAlignment); }
	void SetOutputAlignment(const unsigned int newAlignment) { m_nOutputAlignment = static_cast<unsigned short>(newAlignment); }
	unsigned short GetInputAlignment() { return m_nInputAlignment; }
	unsigned short GetOutputAlignment() { return m_nOutputAlignment; }
	SA_ERROR AcquireInputBuffer(unsigned int requestedSize, T** inputBuffer, unsigned int& actualSize);
	SA_ERROR QueryInputBuffer(unsigned int, T**, unsigned int&, bool&);
	SA_ERROR ReleaseInputBuffer();
	SA_ERROR AcquireOutputBuffer(const unsigned int requestedSize, T** outputBuffer, unsigned int& actualSize);
	SA_ERROR QueryOutputBuffer(const unsigned int, T**, unsigned int&, bool);
	SA_ERROR ReleaseOutputBuffer();
	unsigned int GetHunger();
	bool IsReceivingInput();
	bool IsSendingOutput();
	bool HasReaders();
	bool HasWriters();
	SA_ERROR Dump();




	virtual ~StdAudioPatchBase()
	{
		if (unk5C)
		{
			STDAUDIO_DEBUG("Patch destroyed while I/O operation is pending:");
			DumpToDebug();
		}
	}
	virtual SA_ERROR Reset();
	virtual SA_ERROR AddReader(int idReader);
	virtual SA_ERROR ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType);
	virtual SA_ERROR RemoveReader(int idReader);
	virtual unsigned int GetSize();
	virtual SA_ERROR Resize(unsigned int newSize);
	virtual SA_ERROR EnableBuffer();
	virtual SA_ERROR DisableBuffer();
	virtual bool IsBufferEnabled();
	virtual unsigned int Length();
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR Purge();
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR Detach();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

enum { SA_MAX_PATCH_READERS = 16 };
// Gets samples to read. Later calls in the same heartbeat return the write position, not the read position.
template <class T>
inline SA_ERROR StdAudioPatchBase<T>::AcquireOutputBuffer(const unsigned int requestedSize, T** outputBuffer, unsigned int& actualSize) // FUNCTION: SHH 0x10c384f0 // MATCH-PENDING: R17, one code-free statement (line 91) at X360 _d lines 506-509 (no code there; owner ruling 2026-12-11)
{
	m_nReaders++; if (0) {}
	if (!IsBufferEnabled())
		EnableBuffer();

	if (m_bOutputJustReceivedHeartbeat == false)
	{
		unsigned int nOutputRangeSize = m_OutputRangeEnd - m_OutputRangeBegin;
		actualSize = nOutputRangeSize;
		if (outputBuffer != NULL)
			*outputBuffer = m_Buffer.Begin() + m_InputRangeEnd;
		if (m_nReaders >= SA_MAX_PATCH_READERS)
			return SA_WARNING_TOO_MANY_OUTPUTS;
	}
	else
	{
		m_bOutputJustReceivedHeartbeat = false;
		m_OutputRangeEnd += requestedSize;
		if (m_OutputRangeEnd > m_BufferLengthThisCycle)
			m_OutputRangeEnd = m_BufferLengthThisCycle;
		if (m_OutputRangeBegin <= m_InputRangeEnd && m_OutputRangeEnd >= m_InputRangeEnd)
			m_OutputRangeEnd = m_InputRangeEnd;
		m_OutputRangeEnd = (m_OutputRangeEnd / m_nOutputAlignment) * m_nOutputAlignment;
		if (m_OutputRangeEnd < m_OutputRangeBegin)
			m_OutputRangeEnd = m_OutputRangeBegin;
		actualSize = m_OutputRangeEnd - m_OutputRangeBegin;
		if (outputBuffer != NULL)
			*outputBuffer = m_Buffer.Begin() + m_OutputRangeBegin;
	}

	if (!actualSize)
		return SA_ERROR_PATCH_EMPTY;
	return SA_ERROR_OK;
}





















































































































































// Gets room to write samples. All writers in the same heartbeat get the same room, so they must add their sound
// to what is there. Returns SA_INFORMATION_PATCH_FULL, with a size of 0, if there is no room.
template <class T>
inline SA_ERROR StdAudioPatchBase<T>::AcquireInputBuffer(unsigned int requestedSize, T** inputBuffer, unsigned int& actualSize)
{
	++m_nWriters;

	if (m_nWriters > SA_MAX_PATCH_READERS)
		STDAUDIO_DEBUG("Maximum patch writers exceeded");

	if (!IsBufferEnabled())
		EnableBuffer();

	if (!m_bInputJustReceivedHeartbeat)
	{
		unsigned int nInputRangeSize = m_InputRangeBegin - m_InputRangeEnd;
		actualSize = nInputRangeSize;
		if (inputBuffer)
			*inputBuffer = m_Buffer.Begin() + m_InputRangeEnd;
		if (m_nWriters >= SA_MAX_PATCH_READERS)
			return SA_WARNING_TOO_MANY_INPUTS;
	}
	else
	{
		m_bInputJustReceivedHeartbeat = false;
		m_InputRangeBegin += requestedSize;
		if (m_InputRangeBegin >= m_Buffer.Length())
			m_InputRangeBegin = m_Buffer.Length() - 1;
		if (m_InputRangeEnd < m_OutputRangeBegin && m_InputRangeBegin >= m_OutputRangeBegin)
			m_InputRangeBegin = m_OutputRangeBegin - 1;
		m_InputRangeBegin = (m_InputRangeBegin / m_nInputAlignment) * m_nInputAlignment;
		if (m_InputRangeBegin < m_InputRangeEnd)
			m_InputRangeBegin = m_InputRangeEnd;
		actualSize = m_InputRangeBegin - m_InputRangeEnd;
		if (inputBuffer)
			*inputBuffer = m_Buffer.Begin() + m_InputRangeEnd;
	}

	if (!actualSize)
		return SA_INFORMATION_PATCH_FULL;
	return SA_ERROR_OK;
}



























































































































































// Ends a write that AcquireInputBuffer() started. Once no writer is left, the next Heartbeat() makes the
// samples available for reading.
template <class T>
inline SA_ERROR StdAudioPatchBase<T>::ReleaseInputBuffer()
{
	m_nWriters--;
	if (m_nWriters > SA_MAX_PATCH_READERS)
		STDAUDIO_DEBUG("Maximum patch writers exceeded");
	return SA_ERROR_OK;
}





















































































































































































// Ends a read that AcquireOutputBuffer() started; a call without a matching read is ignored. Once no reader is
// left, the next Heartbeat() clears the samples that were read and moves on.
template <class T>
inline SA_ERROR StdAudioPatchBase<T>::ReleaseOutputBuffer() // FUNCTION: SHH 0x10c386e0
{
	m_nReaders--;
	if (m_nReaders == UINT_MAX)
	{
		STDAUDIO_DEBUG("Spurious ReleaseOutputBuffer() -- ignored");
		m_nReaders = 0;
		return SA_ERROR_OK;
	}
	if (m_nReaders > SA_MAX_PATCH_READERS)
	{

		STDAUDIO_DEBUG("Maximum patch readers exceeded");
	}
	return SA_ERROR_OK;
}

// A buffer of 32-bit float samples that connects two audio processes.
struct StdAudioPatchFloat : public StdAudioPatchBase<float>
{
	StdAudioPatchFloat()
	{
		m_Type = SA_ITEM_PATCH;
		m_Size = sizeof(StdAudioPatchFloat);
		m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
		m_MinorType.m_Format = SA_PATCH_RAW;
		m_MinorType.m_Intrinsic = SA_INTRINSIC_FLOAT;
		m_MinorType.m_BitsPerSample = 32;
		m_MinorType.m_NumChannels = 1;
		m_MinorType.m_SampleRate = 44100;
	}
	virtual ~StdAudioPatchFloat() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioPatchFloat"; }
};
struct StdAudioPatchByte : public StdAudioPatchBase<char>
{
	StdAudioPatchByte()
	{
		m_Type = SA_ITEM_PATCH;
		m_Size = sizeof(StdAudioPatchByte);
		m_MinorType.m_Intrinsic = SA_INTRINSIC_BYTE;
		m_MinorType.m_BitsPerSample = 8;
	}
	virtual ~StdAudioPatchByte() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioPatchByte"; }
};
// A buffer of 16-bit integer samples that connects two audio processes.
struct StdAudioPatchInt16 : public StdAudioPatchBase<short>
{
	StdAudioPatchInt16()
	{
		m_Type = SA_ITEM_PATCH;
		m_Size = sizeof(StdAudioPatchInt16);
		m_MinorType.m_Intrinsic = SA_INTRINSIC_INT16;
		m_MinorType.m_BitsPerSample = 16;
	}
	virtual ~StdAudioPatchInt16() {}
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioPatchInt16"; }
};
// Returns true while a writer holds the input buffer.
template <class T>
inline bool StdAudioPatchBase<T>::IsReceivingInput()
{
	return m_nWriters > 0;
}
// Returns true while a reader holds the output buffer.
template <class T>
inline bool StdAudioPatchBase<T>::IsSendingOutput()
{
	return m_nReaders > 0;
}
template <class T>
inline bool StdAudioPatchBase<T>::HasReaders()
{
	return m_OutputRangeEnd != m_OutputRangeBegin || m_nReaders != 0;
}
template <class T>
inline bool StdAudioPatchBase<T>::HasWriters()
{
	return m_InputRangeBegin != m_InputRangeEnd || m_nWriters != 0;
}
// Starts as an empty mono patch without a buffer, which is allocated on first use.
template <class T>
inline StdAudioPatchBase<T>::StdAudioPatchBase()
{
	m_idReader = 0;
	m_MajorType = SA_PATCH_AUDIO;
	m_MinorType.m_Format = SA_PATCH_RAW;
	m_MinorType.m_NumChannels = 1;
	m_nInputAlignment = 4;
	m_nOutputAlignment = 4;
	m_nActualBufferLength = m_Buffer.Length();
	m_Buffer.Resize(0);
	m_bBufferEnabled.Set(false);
	unk5C.Set(false);
	Reset();
}
// Clears all samples and puts the read and write positions back to the start of the buffer.
template <class T>
inline SA_ERROR StdAudioPatchBase<T>::Reset()
{
	m_InputRangeBegin = 0;
	m_InputRangeEnd = 0;
	m_OutputRangeEnd = 0;
	m_OutputRangeBegin = 0;
	m_nWriters = 0;
	m_nReaders = 0;
	m_bInputJustReceivedHeartbeat = false;
	m_bOutputJustReceivedHeartbeat = false;
	m_BufferLengthThisCycle = m_Buffer.Length();
	m_BufferLengthNextCycle = m_Buffer.Length();
	if (m_BufferLengthThisCycle)
	{
		for (unsigned int i = 0; i < m_BufferLengthThisCycle; ++i)
			*m_Buffer.GetElement(i) = T();
	}
	return StdAudioProcess::Reset();
}
// Registers the process that reads the patch. Fails if another process is registered already.
template <class T>
SA_ERROR StdAudioPatchBase<T>::AddReader(int idReader)
{
	if (!m_idReader || m_idReader == idReader)
	{
		m_idReader = idReader;
		return SA_ERROR_OK;
	}
	return SA_WARNING_NOT_IMPLEMENTED;
}
// Switches to a new sample format, which drops all samples, and passes the format on to the reader.
template <class T>
SA_ERROR StdAudioPatchBase<T>::ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType)
{
	unsigned int nLengthPerChannel = m_nActualBufferLength / m_MinorType.m_NumChannels;
	if (HasWriters() || HasReaders())
	{
	}
	if (GetName() != "")
	{
	}
	if (IsBufferEnabled())
		DisableBuffer();
	Reset();
	if (pMajorType)
		m_MajorType = *pMajorType;
	if (pMinorType)
		memcpy(&m_MinorType, pMinorType, sizeof(StdAudioPatchMinorType));
	if (m_MinorType.m_NumChannels > 4u)
	{
		SetInputAlignment(m_MinorType.m_NumChannels);
		SetOutputAlignment(m_MinorType.m_NumChannels);
	}
	else
	{
		SetInputAlignment(4);
		SetOutputAlignment(m_MinorType.m_NumChannels);
	}
	SA_ERROR result = SA_ERROR_OK;
	if (m_idReader)
	{
		StdAudioProcess* pReader = m_pContext->LockTurn<StdAudioProcess>(m_idReader);
		if (IsError(pReader))
			return SA_ERROR_CANNOT_LOCK;
		result = pReader->ChangeImpedance(pMajorType, pMinorType);
		pReader->Unlock();
	}
	if (pMinorType->m_NumChannels)
		Resize(pMinorType->m_NumChannels * nLengthPerChannel);
	return result;
}
// Starts a new cycle: makes the written samples readable and frees the space of those already read.
template <class T>
SA_ERROR StdAudioPatchBase<T>::Heartbeat(const double& timeToWork)
{
	if (m_bInputJustReceivedHeartbeat && m_bOutputJustReceivedHeartbeat)
	{
	}
	m_bInputJustReceivedHeartbeat = true;
	m_bOutputJustReceivedHeartbeat = true;
	if (!IsBufferEnabled())
		EnableBuffer();
	if (!m_nWriters)
	{
		if (m_InputRangeBegin >= m_Buffer.Length() - m_nInputAlignment && m_OutputRangeBegin != 0 && m_OutputRangeBegin <= m_InputRangeEnd)
		{
			m_BufferLengthThisCycle = m_InputRangeBegin;
			m_InputRangeBegin = 0;
		}
		m_InputRangeEnd = m_InputRangeBegin;
	}
	if (!m_nReaders)
	{
		if (m_OutputRangeBegin != m_OutputRangeEnd)
		{
			unsigned int nLastToClear = m_OutputRangeEnd;
			if (m_OutputRangeEnd == m_Buffer.Length())
				nLastToClear--;
			// Original names pStart/pEnd are swapped relative to begin/end.
			char* pStart = reinterpret_cast<char*>(m_Buffer.GetElement(nLastToClear));
			char* pEnd = reinterpret_cast<char*>(m_Buffer.GetElement(m_OutputRangeBegin));
			unsigned int nBytes = pStart - pEnd;
			StdAudioMemory::Memset(m_Buffer.GetElement(m_OutputRangeBegin), 0, nBytes);
		}
		if (m_OutputRangeEnd >= m_BufferLengthThisCycle && m_InputRangeBegin < m_OutputRangeEnd)
			m_OutputRangeEnd = 0;
		m_OutputRangeBegin = m_OutputRangeEnd;
	}
	return StdAudioProcess::Heartbeat(timeToWork);
}
// Not implemented: the reader stays registered until the patch is detached.
template <class T>
SA_ERROR StdAudioPatchBase<T>::RemoveReader(int)
{
	return SA_WARNING_NOT_IMPLEMENTED;
}
// Returns the length of the buffer in samples, even while its memory is not allocated.
template <class T>
unsigned int StdAudioPatchBase<T>::GetSize()
{
	return m_nActualBufferLength;
}
// Sets the length of the buffer in samples. Its memory is only resized now if the patch is playing.
template <class T>
SA_ERROR StdAudioPatchBase<T>::Resize(unsigned int newSize)
{
	m_nActualBufferLength = newSize;
	if (IsPlaying())
		m_Buffer.Resize(newSize);
	if (!m_Buffer.Length())
		return SA_ERROR_OUT_OF_MEMORY;
	Reset();
	return SA_ERROR_OK;
}
// Allocates the memory of the buffer, so that samples can be written and read.
template <class T>
SA_ERROR StdAudioPatchBase<T>::EnableBuffer()
{
	SA_ERROR status;
	while ((status = m_LockBufferResize.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(status))
		return status;

	// The PC checks the buffer size's sign bit before resizing.
	if (m_nActualBufferLength & (1u << 31))
	{
		m_bBufferEnabled.Set(false);
		m_LockBufferResize.Unlock();
	}
	m_Buffer.Resize(m_nActualBufferLength);
	m_bInputJustReceivedHeartbeat = true;
	m_bOutputJustReceivedHeartbeat = true;
	m_BufferLengthThisCycle = m_nActualBufferLength;
	m_BufferLengthNextCycle = m_nActualBufferLength;
	m_bBufferEnabled.Set(true);
	m_LockBufferResize.Unlock();
	return SA_ERROR_OK;
}
// Frees the memory of the buffer. Its length is kept for the next EnableBuffer().
template <class T>
SA_ERROR StdAudioPatchBase<T>::DisableBuffer()
{
	SA_ERROR status;
	while ((status = m_LockBufferResize.Lock(m_Id)) == SA_ERROR_CANNOT_LOCK)
		StdAudioRest::Rest();
	if (IsError(status))
		return status;
	m_bBufferEnabled.Set(false);
	m_Buffer.Resize(0);
	m_LockBufferResize.Unlock();
	return SA_ERROR_OK;
}
// Returns true while the memory of the buffer is allocated.
template <class T>
bool StdAudioPatchBase<T>::IsBufferEnabled()
{
	return m_bBufferEnabled.Get();
}
// Returns the length of the buffer in samples, the same as GetSize().
template <class T>
unsigned int StdAudioPatchBase<T>::Length()
{
	return m_nActualBufferLength;
}
// Drops all samples, the same as Reset().
template <class T>
SA_ERROR StdAudioPatchBase<T>::Purge()
{
	Reset();
	return SA_ERROR_OK;
}
// Allocates the buffer on a start and frees it on a stop, unless an I/O operation is still using it.
template <class T>
SA_ERROR StdAudioPatchBase<T>::ProcessEvent(StdAudioEvent* pCurrentEvent)
{
	switch (pCurrentEvent->m_EventType)
	{
	case SA_EVENT_STOP:
		if (unk5C)
			break;
		if (IsBufferEnabled())
			DisableBuffer();
		break;
	case SA_EVENT_START:
		if (IsPlaying())
			break;
		if (!IsBufferEnabled())
			EnableBuffer();
		break;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}
// Frees the buffer, forgets the reader and detaches the patch.
template <class T>
SA_ERROR StdAudioPatchBase<T>::Detach()
{
	DisableBuffer();
	Reset();
	m_idReader = 0;
	return StdAudioProcess::Detach();
}
// Serializes the sample format and the alignments, but not the samples themselves.
template <class T>
void StdAudioPatchBase<T>::XML_Serialize(TXMLPropertyFormatter& f)
{
	StdAudioProcess::XML_Serialize(f);
	f.XML_EnumAttr("MajorType", reinterpret_cast<unsigned int&>(m_MajorType), g_MajorPatchTypeMap);
	f.XML_EnumAttr("MinorFormatType", reinterpret_cast<unsigned int&>(m_MinorType.m_Format), g_MinorPatchFormatTypeMap);
	f.XML_EnumAttr("IntrinsicType", reinterpret_cast<unsigned int&>(m_MinorType.m_Intrinsic), g_IntrinsicTypeMap);
	f.XML_Attr("InputAlignment", m_nInputAlignment);
	f.XML_Attr("OutputAlignment", m_nOutputAlignment);
	f.XML_Attr("BitsPerSample", m_MinorType.m_BitsPerSample);
	f.XML_Attr("NumChannels", m_MinorType.m_NumChannels);
	f.XML_Attr("SampleRate", m_MinorType.m_SampleRate);
}
}

#endif
