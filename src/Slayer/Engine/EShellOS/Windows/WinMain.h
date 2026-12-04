#ifndef WINMAIN_H
#define WINMAIN_H

#include <windows.h>
#include "../ShellInclude.h"

struct TString;

namespace startup
{
	namespace win
	{
		enum { DATA_SIZE = 32 };
		typedef char Data[DATA_SIZE];

		HINSTANCE& HInstance(Data& data);
		HWND& HWndApp(Data& data);
		void*& ScriptCreateFunc(Data& data);
	}
}

extern int g_RelaunchGame;
bool Editor_GetMapName(TString& name);
void ShellGetDirectory(char* lpszDir, unsigned int ulDirType);
void ShellAddPanicCondition(const TString& string);
void ShellRelaunch(const TString& parameters);

#endif
