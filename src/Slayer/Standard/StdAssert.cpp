// flags: /O2 /Ob2

#include "StdAssert.h"
#include "StdSimple.h"
#include <exception>
int g_numEngineWarnings; // GLOBAL: SHH 0x119f6298










// Reports a fatal error if terminateAfter is set. Otherwise it does nothing; it does not even stop in a
// debugger.
void StdBreakpoint(bool terminateAfter) // FUNCTION: SHH 0x10094ce0
{











	if (terminateAfter)
		Abort("Terminating after user breakpoint");
}

// Reports a failed ASSERTMSG as a fatal error with file, line, condition and message. If the result is true,
// that assert is not checked again.
bool ___AssertFail(const char* pFile, int line, const TErrorString& msg, const char* pCondition) // FUNCTION: SHH 0x10094d80
{

	bool bIgnore = Abort(TErrorString("(Assert fail) (file %s, line %d, condition \"%s\")\r\n\t%s", pFile, line, pCondition, msg.GetBuffer()));


	return bIgnore;
}
// Reports a failed ASSERT, which has no message. If the result is true, it is not checked again.
bool ___AssertAutoFail(const char* pFile, int line, const char* pCondition) // FUNCTION: SHH 0x10094e20
{





	bool bIgnore = Abort(TErrorString("(Assert fail) (file %s, line %d, condition \"%s\")\r\n\t<no message>", pFile, line, pCondition));







	return bIgnore;
}
