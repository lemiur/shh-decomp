#ifndef STDASSERT_H
#define STDASSERT_H

#include "StdString.h"

bool ___AssertFail(const char* pFile, int line, const TErrorString& msg, const char* pCondition);

// The macro's name is not recorded; ASSERTMSG is invented. ___s_bIgnore is the recorded name of its static.
#define ASSERTMSG(condition, msg) \
	{ \
		static bool ___s_bIgnore = false; \
		if (___s_bIgnore || (condition)) {} else ___s_bIgnore = ___AssertFail(__FILE__, __LINE__, msg, #condition); \
	}

#endif
