#ifndef STDAUDIOOBJECT_H
#define STDAUDIOOBJECT_H

namespace StdAudio
{
// The PC map assigns allocation operators to StdAudioMemory.cpp.
struct StdAudioObject
{
	StdAudioObject();
	~StdAudioObject();
	static void* operator new(unsigned int size);
	static void* operator new(unsigned int size, const char* file, int line);
	static void* operator new(unsigned int, unsigned int, const char*, int);
	static void* operator new[](unsigned int);
	static void* operator new[](unsigned int, const char*, int);
	static void* operator new[](unsigned int, unsigned int, const char*, int);
	static void operator delete(void* p);
	static void operator delete(void* p, const char* file, int line);
	static void operator delete[](void*);
};
}

#endif
