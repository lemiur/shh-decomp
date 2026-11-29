#ifndef STDAUDIOPATCH_H
#define STDAUDIOPATCH_H

#include "StdAudioProcess.h"
#include "StdAudioPatchType.h"
#include "StdAudioBuffer.h"
#include "Lib/Common/StdAudioDebug.h"
#include <limits.h>

namespace StdAudio { struct StdAudioEvent; }
struct TXMLPropertyFormatter;
namespace StdAudio
{
template <class T>
struct StdAudioPatchBase : public StdAudioProcess
{
	StdAudioPatchBase();
	StdAudioPatchBase(SA_PATCH_MAJOR_TYPE*, StdAudioPatchMinorType*);
	virtual ~StdAudioPatchBase();
	virtual SA_ERROR Reset();
	virtual SA_ERROR AddReader(int idReader);
	virtual SA_ERROR ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType);
	virtual SA_ERROR RemoveReader(int idReader);
	virtual unsigned int GetSize();
	virtual SA_ERROR Resize(unsigned int newSize);
	void SetInputAlignment(const unsigned int newAlignment) { m_nInputAlignment = static_cast<unsigned short>(newAlignment); }
	void SetOutputAlignment(const unsigned int newAlignment) { m_nOutputAlignment = static_cast<unsigned short>(newAlignment); }
	unsigned short GetInputAlignment();
	unsigned short GetOutputAlignment();
	SA_PATCH_MAJOR_TYPE m_MajorType;
	StdAudioPatchMinorType m_MinorType;
	StdAudioSafeBool m_bBufferEnabled;
	StdAudioSafeBool unk5C;
	SA_ERROR AcquireInputBuffer(unsigned int requestedSize, T** inputBuffer, unsigned int& actualSize);
	SA_ERROR QueryInputBuffer(unsigned int, T**, unsigned int&, bool&);
	SA_ERROR ReleaseInputBuffer();
	SA_ERROR AcquireOutputBuffer(const unsigned int requestedSize, T** outputBuffer, unsigned int& actualSize);
	SA_ERROR QueryOutputBuffer(const unsigned int, T**, unsigned int&, bool);
	SA_ERROR ReleaseOutputBuffer();
	virtual SA_ERROR EnableBuffer();
	virtual SA_ERROR DisableBuffer();
	virtual bool IsBufferEnabled();
	virtual unsigned int Length();
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR Purge();
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	unsigned int GetHunger();
	bool IsReceivingInput();
	bool IsSendingOutput();
	bool HasReaders();
	bool HasWriters();
	virtual SA_ERROR Detach();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	SA_ERROR Dump();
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
};

enum { SA_MAX_PATCH_READERS = 16 };

template <class T>
inline SA_ERROR StdAudioPatchBase<T>::AcquireOutputBuffer(const unsigned int requestedSize, T** outputBuffer, unsigned int& actualSize) // STUB: SHH 0x10c384f0
{ // The IsBufferEnabled call still differs in receiver register selection.
	++m_nReaders;
	if (IsBufferEnabled() == false)
		EnableBuffer();

	if (!m_bOutputJustReceivedHeartbeat)
	{
		unsigned int nOutputRangeSize = m_OutputRangeEnd - m_OutputRangeBegin;
		actualSize = nOutputRangeSize;
		if (outputBuffer)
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
		if (outputBuffer)
			*outputBuffer = m_Buffer.Begin() + m_OutputRangeBegin;
	}

	if (!actualSize)
		return SA_ERROR_PATCH_EMPTY;
	return SA_ERROR_OK;
}



































































































































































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





























































































































































template <class T>
inline SA_ERROR StdAudioPatchBase<T>::ReleaseInputBuffer()
{
	m_nWriters--;
	if (m_nWriters > SA_MAX_PATCH_READERS)
		STDAUDIO_DEBUG("Maximum patch writers exceeded");
	return SA_ERROR_OK;
}























































































































































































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


struct StdAudioPatchFloat : public StdAudioPatchBase<float>
{
	StdAudioPatchFloat();
	virtual ~StdAudioPatchFloat();
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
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
	virtual ~StdAudioPatchByte();
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
};

struct StdAudioPatchInt16 : public StdAudioPatchBase<short>
{
	StdAudioPatchInt16()
	{
		m_Type = SA_ITEM_PATCH;
		m_Size = sizeof(StdAudioPatchInt16);
		m_MinorType.m_Intrinsic = SA_INTRINSIC_INT16;
		m_MinorType.m_BitsPerSample = 16;
	}
	virtual ~StdAudioPatchInt16();
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
};

template <class T>
inline bool StdAudioPatchBase<T>::IsReceivingInput()
{
	return m_nWriters > 0;
}

template <class T>
inline bool StdAudioPatchBase<T>::IsSendingOutput()
{
	return m_nReaders > 0;
}
template <class T>
inline bool StdAudioPatchBase<T>::HasWriters()
{
	return m_InputRangeBegin != m_InputRangeEnd || m_nWriters != 0;
}
}

#endif
