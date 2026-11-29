#ifndef STDAUDIOBUFFER_H
#define STDAUDIOBUFFER_H

#include "Lib/Common/StdAudioMemory.h"

namespace StdAudio
{
template <class T>
struct StdAudioBuffer : public StdAudioObject
{
	StdAudioBuffer(unsigned int);
	StdAudioBuffer();
	StdAudioBuffer(const StdAudioBuffer&);
	~StdAudioBuffer()
	{
		if (m_Buffer)
			StdAudioMemory::Free(m_Buffer);
	}
	void Resize(unsigned int newSize);
	unsigned int Length()
	{
		if (!m_Buffer)
			return 0;
		return m_Length;
	}
	T* GetElement(unsigned int);
	T* operator[](unsigned int offset);
	T* Begin() { return m_Buffer; }
	T* End();
protected:
	unsigned int m_Length;
	T* m_Buffer;
};
}

#endif
