// StdStringManage.h -- the registry of shared, reference-counted strings behind TString (StdStringManage.cpp).
#ifndef STDSTRINGMANAGE_H
#define STDSTRINGMANAGE_H

namespace StringsManager
{
	void* Allocate(unsigned int size);
	void Deallocate(void* pData, unsigned int size);
	const char* RegisterString(const char* str);
	void AddStringRef(char* str);
	void UnregisterString(char* str);
	void QueryStringAllocs(int&, bool);
	void LogStrings();
	void ClearStringUseCounts();
	void Init();
	void Shutdown();
}

#endif
