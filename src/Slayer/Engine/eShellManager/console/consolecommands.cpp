#include "consolecommands.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdSimple.h"
#include "consolewindows.h"
















static int L_StringSort(const TString* p1, const TString* p2) // FUNCTION: SHH 0x10f5fda0 static L_StringSort
{
	return StrICmp(**p1, **p2);
}

bool TConsoleCommandHelp::Execute(const TArray<TString>& dArgs) // STUB: SHH 0x10f5fbb0 // The original loop count staging and exception state for the command list remain open.
{
	g_lpConsole->printf("");
	g_lpConsole->printf("Available commands:");
	g_lpConsole->printf("___________________");

	TArray<TString> dCommands;
	dCommands.Reserve(g_lpConsole->Commands().Count());
	g_lpConsole->Commands().GetCommandStrings(dCommands);
	dCommands.Sort(L_StringSort);
	for (int i = 0; i < dCommands.Length(); i++)
	{
		Log(dCommands.At(i));
		g_lpConsole->printf(*dCommands.At(i));
	}
	g_lpConsole->printf("");
	return true;



}

bool TConsoleCommandListVars::Execute(const TArray<TString>& args) // STUB: SHH 0x10f5fdd0 // The loop and temporary TErrorString occupy different slots in the PC exception frame.
{
	TArray<TString> varList;
	g_lpConsole->Variables().GetList(varList);
	varList.Sort(L_StringSort);
	for (int i = 0, count = varList.Length(); i < count; i++)


	{
		Log(varList.At(i));
		g_lpConsole->printf(*varList.At(i));
	}
	g_lpConsole->printf("");
	return true;
}







TConsoleCommandSet::TConsoleCommandSet() // FUNCTION: SHH 0x10f5ff30
{
	m_strUsage.Set("set <variable> <value>");
}

bool TConsoleCommandSet::Execute(const TArray<TString>& dArgs) // STUB: SHH 0x10f5ffa0 // The PC variable lookup and parameter collection use different inline helper boundaries.
{
	if (dArgs.Length() > 1)
	{
		TArray<TString> dParameters;
		const char* name = *dArgs.At(1);
		const char* value = dArgs.Length() > 2 ? *dArgs.At(2) : 0;
		if (!value)
		{
			dArgs.At(1).GetMultiDelimited(dParameters, 2, ":=", false);
			if (dParameters.Length() == 2)
			{
				name = *dParameters.At(0);
				value = *dParameters.At(1);
			}
		}
		g_lpConsole->Variables().SetOrPrint(name, value);
	}
	else
	{
		TString strValue;
		TArray<TString> dNames;
		g_lpConsole->Variables().GetSortedList(&dNames);
		g_lpConsole->printf("Current variables:");
		for (int i = 0; i < dNames.Length(); i++)
		{
			g_lpConsole->Variables().GetValue(dNames.At(i), &strValue);
			g_lpConsole->printf(TString("%s = %s", *dNames.At(i), *strValue));
		}
	}
	return true;















}

void TConsoleCommandSet::GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches) // FUNCTION: SHH 0x10f60280
{
	lpdMatches->Clear();
	g_lpConsole->Variables().GetByPattern(lpszCmd, *lpdMatches);
	if (lpdMatches->Length())
		lpdMatches->Sort(AlphaAscendingSortProc);



}






TConsoleCommandShow::TConsoleCommandShow() // FUNCTION: SHH 0x10f602e0
{
	m_strUsage.Set("show <variable>");
}

bool TConsoleCommandShow::Execute(const TArray<TString>& dArgs) // STUB: SHH 0x10f60350 // The PC command argument and window lookup helpers emit different control flow.
{
	if (dArgs.Length() > 1)
	{
		TArray<TString> dParameters;
		const char* value = 0;
		const char* name = *dArgs.At(1);
		g_lpConsole->Variables().SetOrPrint(name, value);
	}
	else
	{
		TString strValue;
		TArray<TString> dNames;
		g_lpConsole->Variables().GetSortedList(&dNames);
		g_lpConsole->printf("Current variables:");
		for (int i = 0; i < dNames.Length(); i++)
		{
			g_lpConsole->Variables().GetValue(dNames.At(i), &strValue);
			g_lpConsole->printf(TString("%s = %s", *dNames.At(i), *strValue));
		}
	}
	return true;









}

void TConsoleCommandShow::GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches) // FUNCTION: SHH 0x10f60590
{
	lpdMatches->Clear();
	g_lpConsole->Variables().GetByPattern(lpszCmd, *lpdMatches);
	if (lpdMatches->Length())
		lpdMatches->Sort(AlphaAscendingSortProc);



}







TConsoleCommandMoveWindow::TConsoleCommandMoveWindow() // FUNCTION: SHH 0x10f605f0
{
	m_strUsage.Set("move_window <window name> <x> <y>");
}

bool TConsoleCommandMoveWindow::Execute(const TArray<TString>& dArgs) // STUB: SHH 0x10f60660 // The PC command stages integer arguments and window offsets differently.
{
	if (dArgs.Length() < 2)
	{
		g_lpConsole->printf(*m_strUsage);
		return false;
	}

	int i = 2;
	TConsoleWindow* window = g_lpConsole->GetDebugWindow(*dArgs.At(1));
	if (!window && dArgs.Length() > 2)
	{
		TString name(*dArgs.At(1));
		while (!window && i < dArgs.Length())
		{
			name.Append(TString(" %s", *dArgs.At(i++)));
			window = g_lpConsole->GetDebugWindow(*name);
		}
	}

	if (!window)
	{
		g_lpConsole->printf(TString("unable to locate window \"%s\"", *dArgs.At(1)));
		return false;
	}

	if (dArgs.Length() > i)
	{
		int x = AToI(*dArgs.At(i));
		int y = AToI(*dArgs.At(i + 1));
		if (**dArgs.At(i) == '+' || **dArgs.At(i) == '-')
			x += window->GetOffset().x;
		if (**dArgs.At(i + 1) == '+' || **dArgs.At(i + 1) == '-')
			y += window->GetOffset().y;
		window->SetOffset(x, y);
	}
	else
	{
		g_lpConsole->SetMovingWindow(window);
	}
	return true;
}


















































TConsoleCommandSizeWindow::TConsoleCommandSizeWindow() // FUNCTION: SHH 0x10f60a10
{
	m_strUsage.Set("size_window <window name> <x> <y>");
}

bool TConsoleCommandSizeWindow::Execute(const TArray<TString>& dArgs) // STUB: SHH 0x10f60a80 // The PC command stages size arguments and the existing extent differently.
{
	if (dArgs.Length() < 2)
	{
		g_lpConsole->printf(*m_strUsage);
		return false;
	}

	TConsoleWindow* window = g_lpConsole->GetDebugWindow(*dArgs.At(1));
	if (!window)
	{
		g_lpConsole->printf(TString("Unable to locate window \"%s\"", *dArgs.At(1)));
		return false;
	}

	if (!(window->GetFlags() & DBGWFLAG_SIZE_INTERACTIVE))
	{
		g_lpConsole->printf(TString("Window \"%s\" cannot be interactively resized", *dArgs.At(1)));
		return false;
	}

	if (dArgs.Length() > 2)
	{
		float x = float(AToI(*dArgs.At(2)));
		float y = float(AToI(*dArgs.At(3)));
		if (**dArgs.At(2) == '+' || **dArgs.At(2) == '-')
			x += window->GetExtent().x;
		if (**dArgs.At(3) == '+' || **dArgs.At(3) == '-')
			y += window->GetExtent().y;
		window->SetExtent(int(x), int(y));
	}
	else
	{
		g_lpConsole->SetSizingWindow(window);
	}
	return true;
}















































bool TConsoleCommandSavePrefs::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f60d80
{
	g_lpConsole->SavePreferences();
	g_lpConsole->printf("Preferences saved");
	return true;
}

bool TConsoleCommandSaveVars::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10f60dc0
{
	g_lpConsole->SaveVariables();
	g_lpConsole->printf("Variables saved");
	return true;
}
