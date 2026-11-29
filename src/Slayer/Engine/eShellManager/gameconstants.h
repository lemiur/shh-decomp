#ifndef GAMECONSTANTS_H
#define GAMECONSTANTS_H

#include "../../Standard/StdHashString.h"

struct cvar;

struct TConstantContainer
{
	static const unsigned int THashSize = 37;

	TConstantContainer();
	~TConstantContainer();
	bool AddConstant(const char* const name, bool* varRef);
	bool AddConstant(const char* const name, TString* varRef);
	bool AddConstant(const char* const name, float* varRef, const float low, const float high);
	bool AddConstant(const char* const name, int* varRef, const int low, const int high);
	bool Exists(const char* const name);
	void Add(const char* const name, const char* const value);
	void SetValue(const char* const name, const char* const value);
	void SetDelayed(const char* const name, cvar* constant);
	void ReportUnprocessed();

protected:
	THashString<cvar*, THashSize> m_Constants;
	THashString<TString, THashSize> m_Unprocessed;
};

#endif
