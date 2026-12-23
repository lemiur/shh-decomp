#include "consolecommands.h"
#include "StdDynArray.hpp"
#include "../../../Standard/StdSimple.h"
#include "consolewindows.h"
#include <exception>














// Sort callback that orders strings from A to Z, ignoring case.
static int L_StringSort(const TString* p1, const TString* p2) // FUNCTION: SHH 0x10f5fda0 static L_StringSort
{
	return StrICmp(**p1, **p2);
}
// Prints all commands with their descriptions to the console and the log, from A to Z.
bool TConsoleCommandHelp::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f5fbb0
{
	g_lpConsole->printf("");
	g_lpConsole->printf("Available commands:");
	g_lpConsole->printf("___________________");

	TArray<TString> dCommands;
	dCommands.Reserve(g_lpConsole->Commands().Count());
	g_lpConsole->Commands().GetCommandStrings(dCommands);
	dCommands.Sort(L_StringSort);
	for (int i = 0, len = dCommands.Length(); i < len; i++)
	{
		Log(dCommands[i]);
		g_lpConsole->printf(*dCommands[i]);
	}
	g_lpConsole->printf("");
	return true;



}
// Prints all variables with their types to the console and the log, from A to Z.
bool TConsoleCommandListVars::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x10f5fdd0
{
	TArray<TString> varList;
	g_lpConsole->Variables().GetList(varList);
	varList.Sort(L_StringSort);
	for (int i = 0, len = varList.Length(); i < len; i++)


	{
		Log(varList[i]);
		g_lpConsole->printf(*varList[i]);
	}
	g_lpConsole->printf("");
	return true;
}






// Sets the usage text that the help command shows for "set".
TConsoleCommandSet::TConsoleCommandSet() // FUNCTION: SHH 0x10f5ff30
{
	m_strUsage.Set("set <variable> <value>");
}
// Sets a variable, prints it if no value is given, or prints all variables without any argument.
bool TConsoleCommandSet::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f5ffa0
{
	if (dArgs.Length() > 1)
	{
		TArray<TString> dVariables;
		const char* lpszVal = 0;
		const char* lpszVar = dArgs[1].GetBufPtr();
		if (dArgs.Length() > 2)
		{
			lpszVal = dArgs[2].GetBufPtr();
		}
		else
		{
			dArgs[1].GetMultiDelimited(dVariables, 2, ":=", false);
			if (dVariables.Length() == 2)
			{
				lpszVar = dVariables[0].GetBufPtr();
				lpszVal = dVariables[1].GetBufPtr();
			}
		}
		g_lpConsole->Variables().SetOrPrint(lpszVar, lpszVal);
	}
	else
	{
		TString strValue;
		TArray<TString> dList;
		g_lpConsole->Variables().GetSortedList(&dList);
		g_lpConsole->printf("Current variables:");
		for (int i = 0; i < dList.Length(); i++)
		{
			g_lpConsole->Variables().GetValue(dList[i], &strValue);
			g_lpConsole->printf(TString("%s = %s", *dList[i], *strValue));
		}
	}
	return true;















}
// Offers the names of the variables that begin with lpszCmd when TAB is pressed after "set".
void TConsoleCommandSet::GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches) // FUNCTION: SHH 0x10f60280
{
	lpdMatches->Clear();
	g_lpConsole->Variables().GetByPattern(lpszCmd, *lpdMatches);
	if (lpdMatches->Length())
		lpdMatches->Sort(AlphaAscendingSortProc);



}





// Sets the usage text of "show". The console does not register this command.
TConsoleCommandShow::TConsoleCommandShow() // FUNCTION: SHH 0x10f602e0
{
	m_strUsage.Set("show <variable>");
}
// Prints the value of the named variable, or those of all variables if none is named.
bool TConsoleCommandShow::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f60350
{
	if (dArgs.Length() > 1)
	{
		TArray<TString> dVariables;
		const char* lpszVal = 0;
		const char* lpszVar = dArgs[1].GetBufPtr();
		g_lpConsole->Variables().SetOrPrint(lpszVar, lpszVal);
	}
	else
	{
		TString strValue;
		TArray<TString> dList;
		g_lpConsole->Variables().GetSortedList(&dList);
		g_lpConsole->printf("Current variables:");
		for (int i = 0; i < dList.Length(); i++)
		{
			g_lpConsole->Variables().GetValue(dList[i], &strValue);
			g_lpConsole->printf(TString("%s = %s", *dList[i], *strValue));
		}
	}
	return true;









}
// Offers the names of the variables that begin with lpszCmd, from A to Z.
void TConsoleCommandShow::GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches) // FUNCTION: SHH 0x10f60590
{
	lpdMatches->Clear();
	g_lpConsole->Variables().GetByPattern(lpszCmd, *lpdMatches);
	if (lpdMatches->Length())
		lpdMatches->Sort(AlphaAscendingSortProc);



}






// Sets the usage text that the help command shows for "move_window".
TConsoleCommandMoveWindow::TConsoleCommandMoveWindow() // FUNCTION: SHH 0x10f605f0
{
	m_strUsage.Set("move_window <window name> <x> <y>");
}
// Moves a window to x, y; a sign makes that relative. Without numbers the arrow keys move it.
bool TConsoleCommandMoveWindow::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f60660
{
	if (dArgs.Length() < 2)
	{
		g_lpConsole->printf(*m_strUsage);
		return false;
	}

	int i = 2;
	TConsoleWindow* lpWindow = g_lpConsole->GetDebugWindow(*dArgs[1]);
	if (!lpWindow && dArgs.Length() > 2)
	{
		lpWindow = 0;
		TString str(*dArgs[1]);
		while (!lpWindow && i < dArgs.Length())
		{
			str.Append(TString(" %s", dArgs[i++].GetBufPtr()));
			lpWindow = g_lpConsole->GetDebugWindow(*str);
		}
	}

	if (!lpWindow)
	{
		g_lpConsole->printf(TString("unable to locate window \"%s\"", *dArgs[1]));
		return false;
	}

	if (dArgs.Length() > i + 1)
	{
		int x = AToI(*dArgs[i]);
		int y = AToI(*dArgs[i + 1]);
		if (dArgs[i][0] == '+' || dArgs[i][0] == '-')
			x += lpWindow->GetOffset().x;
		if (dArgs[i + 1][0] == '+' || dArgs[i + 1][0] == '-')
			y += lpWindow->GetOffset().y;
		lpWindow->SetOffset(x, y);
	}
	else
	{
		g_lpConsole->SetMovingWindow(lpWindow);
	}
	return true;
}

















































// Sets the usage text that the help command shows for "size_window".
TConsoleCommandSizeWindow::TConsoleCommandSizeWindow() // FUNCTION: SHH 0x10f60a10
{
	m_strUsage.Set("size_window <window name> <x> <y>");
}
// Resizes a window to x, y; a sign makes that relative. Without numbers the arrow keys resize it.
bool TConsoleCommandSizeWindow::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f60a80
{
	if (dArgs.Length() < 2)
	{
		g_lpConsole->printf(*m_strUsage);
		return false;
	}

	float x, y;
	TConsoleWindow* pWnd = g_lpConsole->GetDebugWindow(*dArgs[1]);
	if (!pWnd)
	{
		g_lpConsole->printf(TString("Unable to locate window \"%s\"", *dArgs[1]));
		return false;
	}

	if (!(pWnd->m_ulFlags & DBGWFLAG_SIZE_INTERACTIVE))
	{
		g_lpConsole->printf(TString("Window \"%s\" cannot be interactively resized", *dArgs[1]));
		return false;
	}

	if (dArgs.Length() > 2)
	{
		x = float(AToI(*dArgs[2]));
		y = float(AToI(*dArgs[3]));
		if (dArgs[2][0] == '+' || dArgs[2][0] == '-')
			x += pWnd->GetExtent().x;
		if (dArgs[3][0] == '+' || dArgs[3][0] == '-')
			y += pWnd->GetExtent().y;
		pWnd->SetExtent(int(x), int(y));
	}
	else
	{
		g_lpConsole->SetSizingWindow(pWnd);
	}
	return true;
}














































// Saves the position, size and visibility of the console windows to disk.
bool TConsoleCommandSavePrefs::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f60d80
{
	g_lpConsole->SavePreferences();
	g_lpConsole->printf("Preferences saved");
	return true;
}
// Saves the variables that are marked for saving to disk.
bool TConsoleCommandSaveVars::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f60dc0
{
	g_lpConsole->SaveVariables();
	g_lpConsole->printf("Variables saved");
	return true;
}
