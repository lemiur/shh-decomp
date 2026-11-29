// StdGlobalStream.h -- the streaming manager. Partial: only the functions this tree calls so far.
#ifndef STDGLOBALSTREAM_H
#define STDGLOBALSTREAM_H

#include "../Standard/StdIDString.hpp"

// Partial: the class has a virtual destructor and 0x4D8 bytes of members; nothing here may depend on its layout.
struct TStreamManager
{
	virtual ~TStreamManager();
	void Tick(float& elapse, unsigned int& flags);
	void ForceShutDownImmediate();
	void RegisterStreamingCallback(void (*callback)(int, void*), void* pData); // stdglobalstream.cpp:736
	signed char GetStreamGroupIndexFromGroupName(TIDString); // stdglobalstream.cpp:757
	void LoadStreamGroup(int GroupIndex); // stdglobalstream.cpp:3558
};

#endif
