#include "console.h"
#include "consolecommands.h"
#include "consolevariables.h"
#include "../../../../SrcCore/GCore/AIDebugCommands.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdTimer.h"
#include "../../ENet/networkimplement.h"
#include "../../eGraphics/system/RndDeviceManager.h"
#include "../../eGraphics/Helpers/RndFont.h"
#include <ctype.h>
#include <string.h>
#pragma intrinsic(strcpy, strlen)
void TConsoleInterface::OnMapUnload() // FUNCTION: SHH 0x10f59570
{
}

// GLOBAL: SHH 0x11df4d64
TConsoleInterface* g_lpConsole;
// include: c:\slayer\PC\Slayer\standard
#include <stdio.h>

#include "../gamemanager.h"
#include "../gameconstants.h"
#include "../../../Standard/StdTextReader.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "../../../Standard/StdFile.h"
#include "../../../StdOS/PC/pcStdFile.h"
#include "../input/input.h"
#include "consoleascii.h"
#include <dinput.h>



#include "../../eGraphics/Helpers/Rnd2DPrim.h"

































TConsoleInterface* CreateConsole() // FUNCTION: SHH 0x10f4c990
{
	TConsoleBase* pConsole = 0;
	pConsole = new TConsole;
	pConsole->Initialize();
	return pConsole;
}





void DestroyConsole(TConsoleInterface* pConsole) // FUNCTION: SHH 0x10f4ca30
{
	delete static_cast<TConsole*>(pConsole);
}







int AlphaAscendingSortProc(const TString* lpString1, const TString* lpString2) // FUNCTION: SHH 0x10f4ca80
{
	return StrICmp(**lpString1, **lpString2);
}







TConsoleBase::CommandFinalImpl::CommandFinalImpl() // FUNCTION: SHH 0x10f4cab0
{
}

TConsoleBase::CommandFinalImpl::~CommandFinalImpl() // FUNCTION: SHH 0x10f4cb30
{
	m_Commands.ClearAndDelete();
}

void TConsoleBase::CommandFinalImpl::AddCommand(const char* const lpszName, TConsoleCommand* lpCommand) // FUNCTION: SHH 0x10f4cb90
{
	if (!m_Commands.Find(lpszName))
	{
		m_Commands.Insert(lpszName, lpCommand);
	}
}



void TConsoleBase::CommandFinalImpl::AddCommand(const char* const lpszName, TConsoleCommand* lpCommand, const bool Overwrite, const bool DeleteOld) // FUNCTION: SHH 0x10f4cbd0
{
	if (Overwrite)
	{
		TConsoleCommand** lppCommand = 0;
		m_Commands.Find(lppCommand, lpszName);
		if (lppCommand)
		{
			TConsoleCommand* lpOld = *lppCommand;
			*lppCommand = lpCommand;
			if (DeleteOld && lpOld)
			{
				delete lpOld;
			}
		}
		else
		{
			m_Commands.Insert(lpszName, lpCommand);
		}
	}
	else if (!m_Commands.Find(lpszName))
	{
		m_Commands.Insert(lpszName, lpCommand);
	}
}






TConsoleCommand* TConsoleBase::CommandFinalImpl::Get(const char* const lpszName) // FUNCTION: SHH 0x10f4ccc0
{
	return m_Commands.Find(lpszName);
}

void TConsoleBase::CommandFinalImpl::CreateCommands() // FUNCTION: SHH 0x10f4cce0
{
	AddCommand("help", new TConsoleCommandHelp);
	AddCommand("listvars", new TConsoleCommandListVars);
	AddCommand("set", new TConsoleCommandSet);
	AddCommand("move_window", new TConsoleCommandMoveWindow);
	AddCommand("size_window", new TConsoleCommandSizeWindow);
	AddCommand("save_prefs", new TConsoleCommandSavePrefs);
	AddCommand("save_vars", new TConsoleCommandSaveVars);
	AddCommand("aidebugcmd", new TConsoleCommandAIDebug);
}



unsigned int TConsoleBase::CommandFinalImpl::Count() const // FUNCTION: SHH 0x10f4d040
{
	return m_Commands.m_iSize;
}






TConsoleBase::VariableFinalImpl::VariableFinalImpl() // FUNCTION: SHH 0x10f4d060
{
}

TConsoleBase::VariableFinalImpl::~VariableFinalImpl() // FUNCTION: SHH 0x10f4d170
{
	m_Variables.ClearAndDelete();
}


unsigned int TConsoleBase::VariableFinalImpl::Count() const // FUNCTION: SHH 0x10f4d1f0
{
	return m_Variables.m_iSize;
}

const cvar* const TConsoleBase::VariableFinalImpl::Get(const char* const name) const // FUNCTION: SHH 0x10f4d210
{
	return m_Variables.Find(name);
}

bool TConsoleBase::VariableFinalImpl::GetValue(const TString& name, TString* outValue) const // FUNCTION: SHH 0x10f4d230
{
	const cvar* pVariable = m_Variables.Find(*name);
	if (pVariable)
	{
		pVariable->getstring(outValue);
		return true;
	}
	return false;
}


void TConsoleBase::VariableFinalImpl::SetDelayed(const char* const name, const char* const value, const bool addToUnprocessed) // FUNCTION: SHH 0x10f4d280
{
	cvar* variable = m_Variables.Find(name);
	if (variable)
	{
		variable->setstring(TString(value));
	}
	else
	{
		m_Unprocessed.Insert(name, TString(value));
	}
}
void TConsoleBase::VariableFinalImpl::Insert(const char* const name, cvar* value) // FUNCTION: SHH 0x10f4d330
{
	m_Variables.Insert(name, value);
}
bool TConsoleBase::VariableFinalImpl::Exists(const char* const name) const // FUNCTION: SHH 0x10f4d360
{
	return m_Variables.Find(name) != 0;
}
void TConsoleBase::VariableFinalImpl::LateUpdate(const char* const name, cvar* variable) // FUNCTION: SHH 0x10f4d390
{
	TString* str;
	if (m_Unprocessed.Find(str, name))
	{
		variable->setstring(*str);
		m_Unprocessed.Remove(name);
	}
}
void TConsoleBase::VariableFinalImpl::ReportUnprocessed() // FUNCTION: SHH 0x10f4d3e0
{
	TArray<const char*> names;
	m_Unprocessed.AccumulateNames(names);
	if (!names.IsEmpty())
	{
		TArray<TString> values;
		m_Unprocessed.AccumulateData(values);
		
		ASSERTMSG(names.Length()==values.Length(), "This really should not happen!  -KB-");
		Log(TString("You have %d initialization variables that couldn't be parsed:", names.Length()));
		for (int i = 0; i < names.Length(); ++i)
		{
			Log(TString("\t%s:%s", names[i], *values[i]));
		}
		m_Unprocessed.Clear();
	}
}

bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, bool* varRef, const char* const description, void (*onchange)(void*), const bool pack) // FUNCTION: SHH 0x10f4d730
{
	if (Exists(name))
		return false;
	cvbool* variable = new cvbool(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, TString* varRef, const char* const description, void (*onchange)(void*), const bool pack) // FUNCTION: SHH 0x10f4d7f0
{
	if (Exists(name))
		return false;
	cvstring* variable = new cvstring(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, float* varRef, const char* const description, void (*onchange)(void*), const bool pack, const float low, const float high) // FUNCTION: SHH 0x10f4d8b0
{
	if (Exists(name))
		return false;
	cvfloat* variable = new cvfloat(varRef);
	InitCvar(variable, name, description, onchange, pack);
	variable->m_rMin = low;
	variable->m_rMax = high;
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, int* varRef, const char* const description, void (*onchange)(void*), const bool pack, const int low, const int high) // FUNCTION: SHH 0x10f4d9b0
{
	if (Exists(name))
		return false;
	cvint* variable = new cvint(varRef);
	InitCvar(variable, name, description, onchange, pack);
	variable->m_iMin = low;
	variable->m_iMax = high;
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* const name, TColor* varRef, const char* const description, void (*onchange)(void*), const bool pack) // FUNCTION: SHH 0x10f4daa0
{
	if (Exists(name))
		return false;
	cvcolor* variable = new cvcolor(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
void TConsoleBase::VariableFinalImpl::InitCvar(cvar* variable, const char* const name, const char* const description, void (*onchange)(void*), const bool pack) // FUNCTION: SHH 0x10f4db60
{
	variable->m_fPack = pack;
	variable->OnChange = onchange;
	LateUpdate(name, variable);
	Insert(name, variable);
}
void TConsoleBase::VariableFinalImpl::Initialize() // FUNCTION: SHH 0x10f4dba0
{
	AddVariable("stepping", &static_cast<TConsoleBase*>(g_lpConsole)->m_iStepping, 0, 0, false, INT_MIN + 2, INT_MAX);
}






TConsoleBase::TConsoleBase() // FUNCTION: SHH 0x10f4dbe0
	: m_iStepping(1), m_fInFile(false)
{
}
TConsoleBase::~TConsoleBase() // FUNCTION: SHH 0x10f4dc20
{
}

void TConsoleBase::Initialize() // FUNCTION: SHH 0x10f4dc40
{
	static_cast<CommandFinalImpl&>(Commands()).CreateCommands();
	static_cast<VariableFinalImpl&>(Variables()).Initialize();
}


void TConsoleBase::Shutdown() // FUNCTION: SHH 0x10f4dc80
{
}

void TConsoleBase::ExecLine(const char* lpszLine, bool fEcho) // FUNCTION: SHH 0x10f4dc90
{
	TString strCmd;
	TArray<TString> dArgs;
	if (!lpszLine)
		return;
	strCmd.Set(lpszLine);
	strCmd.GetMultiDelimited(dArgs, 2, " \t", false);
	if (!dArgs.Length())
	{
		TArray<TString> dList;
		strCmd.GetMultiDelimited(dList, 2, ":=", false);
		if (dList.Length())
		{
			strCmd.Set("set %s", lpszLine);
			ExecLine(*strCmd, true);
		}
		return;
	}
	if (fEcho)
	{
		printf(TString("%s%s", "> ", lpszLine));
	}
	TConsoleCommand* lpCommand = Commands().Get(*dArgs[0]);
	if (!lpCommand)
	{
		char buffer[2048];
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		ASSERT(dArgs[0].Length() < 2000);
		StrCpy(buffer, *dArgs[0]);
		StrCat(buffer, ": invalid command");
		printf(buffer);
		return;
	}
	lpCommand->Execute(dArgs);
}


bool TConsoleBase::ExecFile(const char* lpszFile, const bool dvdErrorTest) // FUNCTION: SHH 0x10f4dfb0
{
	TString file("%s.cfg", lpszFile);
	TTextReaderParams params("", "", " \t", "#;");
	TTextReader reader(file, params);
	m_fInFile = true;
	char buffer[2048];
	for (int i = 0; i < (int)reader.nLines; ++i)
	{
		char* pStart = buffer;
		buffer[0] = 0;
		TTextReader::TTextLine* pLine = &reader.dLine[i];
		if (pLine->indexStringCount)
		{
			
			
			
			
			
			
			
			
			
			
			ASSERT((Slong)pStart - (Slong)buffer < 1024);
			StrCpy(pStart, reader.GetString(pLine->indexFirstString));
			pStart += StrLen(pStart);
			for (int j = 1; j < (int)pLine->indexStringCount; ++j)
			{
				ASSERT((Slong)pStart - (Slong)buffer < 1024);
				*pStart++ = ' ';
				StrCpy(pStart, reader.GetString(pLine->indexFirstString + j));
				pStart += StrLen(pStart);
			}
			ExecLine(buffer, false);
		}
	}
	m_fInFile = false; return true; }

void TConsoleBase::ScriptShutdown() // FUNCTION: SHH 0x10f4e270
{
	SavePreferences();
	SaveVariables();
}

void TConsoleBase::ReportUnprocessed() // FUNCTION: SHH 0x10f4e2a0 // The original-unit byte and referent check is pending.
{
	TGameManager::Constants().ReportUnprocessed();
	static_cast<VariableFinalImpl&>(Variables()).ReportUnprocessed();
}




void TConsoleBase::ParseCommandLine(const TArray<TString>& dArg) // FUNCTION: SHH 0x10f4e2d0
{
	TGameManager::ParseConstantParams(dArg);
	if (IStandard->base.pIF && IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->execParams.Length())
	{
		TString file;
		Dir_GetCurrent(file);
		file.Append(TString("\\%s", *IStandard->base.pIF->pStaticParams->execParams));
		void* pData;
		int length;
		if (!StdFile::ReadAll(*file, pData, length, 0x2000))
		{
			Warning(WARNING_Programming, TString("Couldn't open file '%s' for command-line parsing!", *IStandard->base.pIF->pStaticParams->execParams));
			return;
		}
		TArray<TString> dAdditionalArgs;
		char* pBuffer = new char[length + 1];
		MemCpy(pBuffer, pData, length);
		pBuffer[length] = 0;
		for (int i = 0; i < length; ++i)
		{
			if (pBuffer[i] == '\n' || pBuffer[i] == '\r')
			{
				pBuffer[i] = 0;
				break;
			}
		}
		TString str(pBuffer);
		str.GetDelimited(dAdditionalArgs, ' ', false);
		TGameManager::ParseConstantParams(dAdditionalArgs);
		delete[] pBuffer;
	}
}















void TConsoleBase::SaveVariables() // FUNCTION: SHH 0x10f4e5b0
{
	TString strBuf;
	TArray<TString> dVars;
	TString strValue;
	int index;
	Variables().GetSortedList(&dVars);
	TFileName fileName(TString("%s%s", *m_relativeVarsPath, "vars_pc.cfg"), LOWERCASE);
	FILE* file = fopen(fileName.GetFullFilePath(), "w+");
	if (!file)
		return;
	for (index = 0; index < dVars.Length(); ++index)
	{
		const cvar* lpcv = Variables().Get(*dVars[index]);
		if (lpcv->m_fPack)
		{
			lpcv->getstring(&strValue);
			fprintf(file, "%s=%s\n", *dVars[index], *strValue);
		}
	}
	fclose(file); }























































































































void TConsoleBase::OnVariableChange(cvar* lpcv) // FUNCTION: SHH 0x10f4e820
{
	if (m_fInFile)
	{
		lpcv->m_fPack = true;
	}
}



void TConsoleBase::LoadVariables() // FUNCTION: SHH 0x10f4e840
{
	TTextReaderParams params(" :=", "", " \t", "#");
	params.bReturnSeparators = false;
	TFileName fileName(TString("%s%s", *m_relativeVarsPath, "vars_pc.cfg"), LOWERCASE);
	TTextReader reader(fileName, params);
	for (int i = 0; i < (int)reader.nStrings - 1; i += 2)
	{
		const char* lpszName = reader.GetString(i);
		const char* lpszVal = reader.GetString(i + 1);
		Variables().SetDelayed(lpszName, lpszVal, true);
	}
}


































































































void TConsoleBase::ReloadVariables() // FUNCTION: SHH 0x10f4e9e0
{
}





































// GLOBAL: SHH 0x11df4d68
static bool done;

void FileCallback() // FUNCTION: SHH 0x10f4e9f0
{
	done = true;
}

void TConsoleBase::SavePreferences() // FUNCTION: SHH 0x10f4ea00
{
	TString strBuf;
	TArray<TString> dPrefs;
	TFileName fileName("windows_pc.cfg", LOWERCASE);
	FILE* fp = fopen(fileName.GetFullFilePath(), "w+");
	if (!fp)
		return;
	SaveWindowSettings(fp, GetConsoleWindow());
	for (int i = 0; i < static_cast<TConsole*>(this)->m_dWindows.Length(); ++i)
	{
		SaveWindowSettings(fp, static_cast<TConsole*>(this)->m_dWindows[i]);
	}
	fclose(fp);
}














void Vars_Sign() // FUNCTION: SHH 0x10f4ebc0
{
}




























bool Vars_Verify() // FUNCTION: SHH 0x10f4ebd0
{
	return true;
}























































void TConsole::CommandImpl::GetCommandStrings(TArray<TString>& outStrings) const // FUNCTION: SHH 0x10f4ece0
{
	for (unsigned int i = 0; i < Count(); ++i)
	{

		TCommandNode* lpNode = m_Commands.m_rglpNodes[i];

		while (lpNode)
		{
			TString cmdHelp("%-18s", lpNode->m_lpszKey);
			const char* desc = lpNode->m_lpData->GetDescription();
			const TString& usage = *lpNode->m_lpData->GetUsage();
			if (desc)
				cmdHelp.Append(TString(" - %s", desc));
			if (!usage.IsEmpty())
				cmdHelp.Append(TString(" : %s", *usage));
			outStrings.Add(cmdHelp);
			lpNode = lpNode->m_lpNext;
		}
	}
}







void TConsole::CommandImpl::GetCompletions(TArray<TString>& outArray) const // FUNCTION: SHH 0x10f4eea0
{
	outArray.Clear();
	TCommandNode* lpNode;
	for (int i = 0; i < m_Commands.m_iSize; ++i)
	{
		lpNode = m_Commands.m_rglpNodes[i];
		while (lpNode)
		{
			const char* testString = static_cast<TConsole*>(g_lpConsole)->m_szCmd;
			unsigned int length = strlen(testString);
			if (!StrNICmp(lpNode->m_lpszKey, testString, length))
			{
				TString str(lpNode->m_lpszKey);
				outArray.Add(str);
			}
			lpNode = lpNode->m_lpNext;
		}
	}

	if (outArray.Length())
		outArray.Sort(AlphaAscendingSortProc);
}






void TConsole::VariableImpl::GetList(TArray<TString>& outList) const // FUNCTION: SHH 0x10f4eff0
{
	outList.Reserve(Count());

	for (int i = 0, len = Count(); i < len; ++i)
	{
		for (const TVariableNode* walk = m_Variables.m_rglpNodes[i]; walk; walk = walk->m_lpNext)
		{
			TString varHelp("%-23s", walk->m_lpszKey);
			if (const char* type = walk->m_lpData->GetType())
				varHelp.Append(TString("%-10s", *TString("[%s]", type)));
			if (const char* desc = walk->m_lpData->m_description)
				varHelp.Append(TString(" - %s", desc));
			outList.Add(varHelp);
		}
	}
}

void TConsole::VariableImpl::GetByPattern(const char* const pattern, TArray<TString>& outList) // FUNCTION: SHH 0x10f4f1b0
{
	for (unsigned int i = 0; i < Count(); ++i)
	{
		const TVariableNode* lpNode = m_Variables.m_rglpNodes[i];
		while (lpNode)
		{
			if (!StrNICmp(lpNode->m_lpszKey, pattern, StrLen(pattern)))
			{
				TString str(lpNode->m_lpszKey);
				outList.Add(str);
			}
			lpNode = lpNode->m_lpNext;
		}
	}
}


bool TConsole::VariableImpl::SetOrPrint(const char* const name, const char* const value) // FUNCTION: SHH 0x10f4f280
{
	cvar* lpVar = m_Variables.Find(name);
	if (!lpVar)
	{
		// The retail diagnostic passes the failed lookup result to the formatter.
		g_lpConsole->printf(TString("Variable \"%s\" not defined", lpVar));
		return false;
	}

	if (value)
	{
		lpVar->setstring(TString(value));
		return true;
	}

	TString strValue;
	lpVar->getstring(&strValue);
	g_lpConsole->printf(TString("%s = %s", name, *strValue));
	return true;
}

void TConsole::VariableImpl::GetSortedList(TArray<TString>* lpdVariables) const // FUNCTION: SHH 0x10f4f3f0
{
	const TVariableNode* lpNode;
	for (int i = 0; i < m_Variables.TableSize(); ++i)
	{
		lpNode = m_Variables[i];
		while (lpNode)
		{
			{
				TString str(lpNode->m_lpszKey);
				lpdVariables->Add(str);
			}
			lpNode = lpNode->m_lpNext;
		}
	}
	lpdVariables->Sort(AlphaAscendingSortProc);
}






























TConsole::TConsole() // FUNCTION: SHH 0x10f4f4f0
	: TConsoleWindow("Console", 0, DBGWFLAG_SIZE_INTERACTIVE, 0, false, false),
	  m_lpszBuf(0), m_iBufLen(0), m_iCurMatch(0), m_lpszStart(0), m_iHiStart(0), m_iHiEnd(0),
	  m_iTotalLines(0), m_iLinesPerPage(0), m_lpszPos(0), m_fOverwrite(false), m_fCompleting(false),
	  m_iHistOffset(0), m_lpMoving(0), m_movingWindowTimer(0), m_fDrawCursor(true), m_ulLastBlinkTime(0),
	  m_lpSizing(0), m_iCmdIndex(0), m_lpszPrintBuf(0), m_iPrintBufLen(0), m_fMini(false), m_printfCount(0)
{
	m_strName.Set("Console");
	g_lpConsole = this;
	m_vTextExtent.x = 0.1f;
	m_vTextExtent.y = 0.1f;
	m_vExtent.x = 1280.0f;
	m_vExtent.y = 720.0f;
	m_vOffset.x = 0.0f;
	m_vOffset.y = 0.0f;
	m_vScale.x = 0.53333336f;
	m_vScale.y = 0.5f;
	MemSet(m_szCmd, 0, sizeof(m_szCmd));
	strcpy(m_szPrompt, "> ");
	m_lpszPos = m_szCmd;
	m_lpszDraw = m_szCmd;
	m_lpDisplay = new TConsoleDebugDisplay;
	m_iPrintBufLen = sizeof(m_szCmd);
	m_lpszPrintBuf = new char[m_iPrintBufLen];
	m_printfTimer = 0;
}




















TConsole::~TConsole() // FUNCTION: SHH 0x10f4f920
{
	ClearAndDelete(m_dWindows);
	delete[] m_lpszPrintBuf;
}




void TConsole::Shutdown() // FUNCTION: SHH 0x10f4faa0
{
	ClearAndDelete(m_dWindows);
	TConsoleBase::Shutdown();
}




void TConsole::BestFitWindow(TConsoleWindow* lpWindow, const TVector2& vCanvasOffset, const TVector2& vCanvasExtent) // FUNCTION: SHH 0x10f4fad0
{

	TVector2 vOffset, vExtent;


	vOffset = lpWindow->GetOffset();
	vExtent = lpWindow->GetExtent();


	if (vExtent.y > vCanvasExtent.y)
		vExtent.y = vCanvasExtent.y;
	if (vExtent.x > vCanvasExtent.x)
		vExtent.x = vCanvasExtent.x;


	if (vOffset.x + vExtent.x > float(vCanvasOffset.x + vCanvasExtent.x) || vOffset.x < vCanvasOffset.x)
		vOffset.x = vCanvasOffset.x;
	if (vOffset.y + vExtent.y > float(vCanvasOffset.y + vCanvasExtent.y) || vOffset.y < vCanvasOffset.y)
		vOffset.y = vCanvasOffset.y;

	lpWindow->SetOffset(int(vOffset.x), int(vOffset.y));
	lpWindow->SetExtent(int(vExtent.x), int(vExtent.y));

}

void TConsole::BestFitWindows() // FUNCTION: SHH 0x10f4fc20
{






	TVector2 vCanvasExtent;
	TVector2 vCanvasOffset(0.0f, 0.0f);


	TRndDeviceManager::GetCanvasResolution(vCanvasExtent.x, vCanvasExtent.y, 0);

	vCanvasOffset.x = float(vCanvasExtent.x * double(0.075f));
	vCanvasOffset.y = float(vCanvasExtent.y * double(0.075f));
	vCanvasExtent.x = float(vCanvasExtent.x * double(0.925f));
	vCanvasExtent.y = float(vCanvasExtent.y * double(0.925f));
	SetExtent(int(vCanvasExtent.x), int(vCanvasExtent.y * double(0.6f)));

	SetOffset(0, int(double(vCanvasExtent.y) - m_vExtent.y));

	BestFitWindow(this, vCanvasOffset, vCanvasExtent);

	for (int i = 0; i < m_dWindows.Length(); ++i)
		BestFitWindow(m_dWindows[i], vCanvasOffset, vCanvasExtent);

}

void TConsole::OnMapUnload() // FUNCTION: SHH 0x10f4fd60
{
	TConsoleWindow* lpWindow;
	for (int i = 0; i < m_dWindows.Length(); ++i)
	{
		lpWindow = m_dWindows[i];
		if (lpWindow && lpWindow->m_lpDisplay)
		{
			lpWindow->m_lpDisplay->OnMapUnload();
		}
	}
	m_iCmdIndex = 0;
	m_dHistory.Reset();
}

void TConsole::ScriptStartup() // FUNCTION: SHH 0x10f4fdf0
{
	BestFitWindows();
	LoadPreferences();
	float width, height;
	TRndDeviceManager::GetCanvasResolution(width, height, 0);
	m_vOffset.x = float(int(width * double(0.075f)));
	m_vOffset.y = float(int(height * double(0.075f)));
	m_vExtent.x = float(int(width * double(0.85f)));
	m_vExtent.y = float(int(height * double(0.85f)));
}









bool TConsole::GetActive() // FUNCTION: SHH 0x10f4fea0
{
	return GetVisible();
}

bool TConsole::GetMini() // FUNCTION: SHH 0x10f4fec0
{
	return m_fMini;
}

void TConsole::SetActive(bool fActive, bool bMini) // FUNCTION: SHH 0x10f4fee0
{
	if (!m_lpSizing && !m_lpMoving)
	{
		m_fMini = bMini;
		SetVisible(fActive);
	}
}

void TConsole::SetExtent(int w, int h) // FUNCTION: SHH 0x10f4ff30
{
	TConsoleWindow::SetExtent(w, h);
	TRectangle rc;
	GetClientRect(&rc);
	for (int i = 0; i < m_dWraps.Length(); ++i)
	{
		m_dWraps[i].SetWidth(int(rc.width));
	}
	m_iHistOffset = 0;
	GetMeasures();
}









void TConsole::GetMeasures() // FUNCTION: SHH 0x10f50020
{
	TRectangle rc;
	GetClientRect(&rc);
	m_vTextExtent.x = TRndFont::GetASCIIStringWidth(0, " ", m_vScale.x);
	m_vTextExtent.y = TRndFont::GetHeight(0, m_vScale.y);
	m_iTotalLines = 0;
	for (int i = 0; i < m_dWraps.Length(); ++i)
	{
		m_iTotalLines += m_dWraps[i].m_dInfo.Length();
	}
	m_iLinesPerPage = int((rc.height - m_vTextExtent.y * 3.0f) / m_vTextExtent.y);
}









void TConsole::SetPreferences(const TArray<TString>& dPrefs) // STUB: SHH 0x10f50130 // Instructions agree; from dPrefs[5] on retail keeps an unused slot before each operator[] temporary, ours after (frame 0x74 vs 0x78). // 8t: X360 _d 1316-1319 store vOffset/vExtent one member per line (12 PPC each: At, ToInt, convert), so no one-line TVector2 Set or ctor applies.
{
	TConsoleWindow* lpWindow = 0;
	if (dPrefs.Length() < 7)
		return;
	TVector2 vOffset;
	vOffset.x = static_cast<float>(dPrefs[1].ToInt());
	vOffset.y = static_cast<float>(dPrefs[2].ToInt());
	TVector2 vExtent;
	vExtent.x = static_cast<float>(dPrefs[3].ToInt());
	vExtent.y = static_cast<float>(dPrefs[4].ToInt());
	bool fVisible = dPrefs[5].ToInt() != 0;
	unsigned int ulDocking = dPrefs[6].ToInt();
	if (EqualsI(*dPrefs[0], "console"))
	{
		lpWindow = this;
		fVisible = lpWindow->GetVisible();
	}
	else
	{
		for (int i = 0; i < m_dWindows.Length(); ++i)
		{
			if (EqualsI(dPrefs[0], m_dWindows[i]->m_strName))
			{
				lpWindow = m_dWindows[i];
				break;
			}
		}
		if (!lpWindow)
			return;
	}
	lpWindow->SetVisible(fVisible);
	lpWindow->SetOffset(static_cast<int>(vOffset.x), static_cast<int>(vOffset.y));
	lpWindow->SetExtent(static_cast<int>(vExtent.x), static_cast<int>(vExtent.y));
	lpWindow->SetDocking(0);
	lpWindow->SetDocking(ulDocking);
}














void TConsole::LoadPreferences() // FUNCTION: SHH 0x10f50360
{
	TArray<TString> dPrefs;
	TTextReader reader("windows_pc.cfg", TTextReaderParams("", "", " \t", "#"));
	for (unsigned int i = 0; i < reader.nStrings; ++i)
	{
		TString entry(reader.GetString(i));
		if (!StrNCmp(*entry, "CollisionTrees", StrLen("CollisionTrees")))
			continue;
		dPrefs.Clear();
		entry.GetDelimited(dPrefs, ',', true);
		SetPreferences(dPrefs);
	}
}





void TConsole::SaveWindowSettings(_iobuf* fp, TConsoleWindow* lpCanvas) // FUNCTION: SHH 0x10f50510
{








	unsigned int ulDocking = 0;
	if (lpCanvas->m_lpDisplay)
		ulDocking = lpCanvas->m_ulFlags & 0x3c0;




	const char* pszName = lpCanvas->m_strName.GetBufPtr();









	fprintf(fp, "%s,%.0f,%.0f,%.0f,%.0f,%d,%d\n", pszName, lpCanvas->GetOffset().x, lpCanvas->GetOffset().y, lpCanvas->GetExtent().x, lpCanvas->GetExtent().y, lpCanvas->GetVisible(), ulDocking);

}




void TConsole::DoCopy() // FUNCTION: SHH 0x10f505e0 // Verify the clipboard text selection and formatter call.
{


	if (m_iHiEnd)
	{
		char cSaved = m_szCmd[m_iHiEnd];
		m_szCmd[m_iHiEnd] = '\0';
		m_strClipboard.Set(&m_szCmd[m_iHiStart]);
		m_szCmd[m_iHiEnd] = cSaved;
	}
}

void TConsole::DoPaste() // FUNCTION: SHH 0x10f50660
{
	TString strCmd;

	if (m_strClipboard.IsEmpty())
	{
		return;
	}



	if (strlen(m_szCmd) + m_strClipboard.Length() - (m_iHiEnd - m_iHiStart) >= sizeof(m_szCmd))
	{
		return;
	}


	if (m_iHiEnd)
	{

		m_szCmd[m_iHiStart] = '\0';
		strCmd.Set("%s%s%s", m_szCmd, m_strClipboard.GetBufPtr(), m_szCmd + m_iHiEnd);

		strcpy(m_szCmd, strCmd.GetBufPtr());

		m_lpszPos = m_szCmd + m_iHiStart + m_strClipboard.Length();
		m_iHiStart = 0;
		m_iHiEnd = 0;
	}
	else
	{
		char c = *m_lpszPos;

		*m_lpszPos = '\0';
		strCmd.Set("%s%s%c%s", m_szCmd, m_strClipboard.GetBufPtr(), c, m_lpszPos + 1);
		strcpy(m_szCmd, strCmd.GetBufPtr());
		m_lpszPos += m_strClipboard.Length();
	}
}


void TConsole::ProcessInput() // FUNCTION: SHH 0x10f50920
{
	unsigned char* lpcKeys;
	TVector2 vOffset;
	TVector2 vExtent;
	TRectangle rect;
	char c;
	unsigned int ulKeys = IStandard->base.pIF->Input()->GetDebugKeys(&lpcKeys);

	if (ulKeys)
	{
		m_fDrawCursor = true;
		m_ulLastBlinkTime = TTimerManager::GetClocks();
	}

	bool bAltPressed = IStandard->base.pIF->Input()->DebugKeyState(DIK_LMENU) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RMENU);
	bool bCtrlPressed = IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL); // R36: never read; the cases test the keys again.

	for (; ulKeys > 0; ulKeys--, lpcKeys++)
	{
		// Modifier keys and the console toggle are never typed.
		switch (*lpcKeys)
		{
		case DIK_LCONTROL:
		case DIK_RCONTROL:
		case DIK_LSHIFT:
		case DIK_RSHIFT:
		case DIK_GRAVE:

			continue;
		}

		// A window being moved or sized takes the arrow keys.
		if (m_lpMoving || m_lpSizing)
		{
			switch (*lpcKeys)
			{
			case DIK_ESCAPE:
			case DIK_RETURN:
				// R36: while the moving timer runs, the key falls through to DIK_UP.
				if (!m_movingWindowTimer)
				{
					m_lpMoving = 0;
					m_lpSizing = 0;
					TConsoleBase::SavePreferences();
					break;
				}

			case DIK_UP:

				if (m_lpMoving)
				{
					vOffset = m_lpMoving->GetOffset();

					if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
					{
						m_lpMoving->SetDocking(DBGWFLAG_DOCK_TOP);
						break;
					}
					else
					{
						m_lpMoving->SetDocking(0);
						vOffset.y -= m_iStepping;
						if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
						{
							vOffset.y -= m_iStepping * 4;
						}
					}

					m_lpMoving->SetOffset(int(vOffset.x), int(vOffset.y));
					break;
				}

				if (m_lpSizing)
				{
					vExtent = m_lpSizing->GetExtent();
					vExtent.y -= m_iStepping;

					m_lpSizing->SetExtent(int(vExtent.x), int(vExtent.y));
					break;
				}
				break;

			case DIK_DOWN:

				if (m_lpMoving)
				{
					vOffset = m_lpMoving->GetOffset();

					if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
					{
						m_lpMoving->SetDocking(DBGWFLAG_DOCK_BOTTOM);
						break;
					}
					else
					{
						m_lpMoving->SetDocking(0);
						vOffset.y += m_iStepping;
						if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
						{
							vOffset.y += m_iStepping * 4;
						}
					}


					m_lpMoving->SetOffset(int(vOffset.x), int(vOffset.y));
					break;
				}

				if (m_lpSizing)
				{
					vExtent = m_lpSizing->GetExtent();
					vExtent.y += m_iStepping;

					m_lpSizing->SetExtent(int(vExtent.x), int(vExtent.y));
					break;
				}
				break;

			case DIK_LEFT:

				if (m_lpMoving)
				{
					vOffset = m_lpMoving->GetOffset();

					if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
					{
						m_lpMoving->SetDocking(DBGWFLAG_DOCK_LEFT);
						break;
					}
					else
					{
						m_lpMoving->SetDocking(0);
						vOffset.x -= m_iStepping;
						if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
						{
							vOffset.x -= m_iStepping * 4;
						}
					}


					m_lpMoving->SetOffset(int(vOffset.x), int(vOffset.y));
					break;
				}

				if (m_lpSizing)
				{
					vExtent = m_lpSizing->GetExtent();
					vExtent.x -= m_iStepping;

					m_lpSizing->SetExtent(int(vExtent.x), int(vExtent.y));
					break;
				}
				break;

			case DIK_RIGHT:

				if (m_lpMoving)
				{
					vOffset = m_lpMoving->GetOffset();

					if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
					{
						m_lpMoving->SetDocking(DBGWFLAG_DOCK_RIGHT);
						break;
					}
					else
					{
						m_lpMoving->SetDocking(0);
						vOffset.x += m_iStepping;
						if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
						{
							vOffset.x += m_iStepping * 4;
						}
					}


					m_lpMoving->SetOffset(int(vOffset.x), int(vOffset.y));
					break;
				}

				if (m_lpSizing)
				{
					vExtent = m_lpSizing->GetExtent();
					vExtent.x += m_iStepping;

					m_lpSizing->SetExtent(int(vExtent.x), int(vExtent.y));
					break;
				}
				break;
			}

			continue;
		}

		// Any key but TAB ends a completion cycle.
		if (*lpcKeys != DIK_TAB)
		{
			m_fCompleting = false;
		}


		switch (*lpcKeys)
		{
		case DIK_ESCAPE:

			m_iHiStart = 0;
			m_iHiEnd = 0;

			MemSet(m_szCmd, 0, sizeof(m_szCmd));
			m_lpszPos = m_szCmd;
			break;

		case DIK_HOME:

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
			{
				m_iHistOffset = m_iTotalLines - m_iLinesPerPage + 1;
				break;
			}
			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
			{
				if (!m_iHiEnd)
					m_iHiEnd = m_lpszPos - m_szCmd;
				m_iHiStart = 0;
			}
			else
			{
				m_iHiStart = 0;
				m_iHiEnd = 0;
			}

			m_lpszPos = m_szCmd;
			break;

		case DIK_END:

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
			{
				m_iHistOffset = 0;
				break;
			}
			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
			{
				if (!m_iHiStart)
					m_iHiStart = m_lpszPos - m_szCmd;
				m_iHiEnd = strlen(m_szCmd);
			}
			else
			{
				m_iHiStart = 0;
				m_iHiEnd = 0;
			}

			m_lpszPos = m_szCmd + strlen(m_szCmd);
			break;

		case DIK_PRIOR:

			m_iHistOffset += m_iLinesPerPage;

			if (m_iHistOffset > m_iTotalLines - m_iLinesPerPage + 1)
			{
				m_iHistOffset = m_iTotalLines - m_iLinesPerPage + 1;
			}
			if (m_iLinesPerPage >= m_iTotalLines)
			{
				m_iHistOffset = 0;
			}
			break;

		case DIK_NEXT:

			m_iHistOffset -= m_iLinesPerPage;

			if (m_iHistOffset < 0)
				m_iHistOffset = 0;
			break;

		case DIK_UP:

			m_iHiStart = 0;
			m_iHiEnd = 0;

			m_iCmdIndex--;

			if (m_iCmdIndex < 0)
			{
				m_iCmdIndex = 0;
			}
			else
			{
				strcpy(m_szCmd, m_dHistory[m_iCmdIndex].GetBufPtr());
				m_lpszPos = m_szCmd + strlen(m_szCmd);
			}
			break;

		case DIK_DOWN:

			m_iHiStart = 0;
			m_iHiEnd = 0;

			m_iCmdIndex++;

			if (m_iCmdIndex >= m_dHistory.Length())
			{
				m_iCmdIndex = m_dHistory.Length();
				MemSet(m_szCmd, 0, sizeof(m_szCmd));
				m_lpszPos = m_szCmd;
			}
			else
			{
				strcpy(m_szCmd, m_dHistory[m_iCmdIndex].GetBufPtr());
				m_lpszPos = m_szCmd + strlen(m_szCmd);
			}
			break;

		case DIK_LEFT:

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
			{
				if (m_iHiEnd)
				{
					if (&m_szCmd[m_iHiEnd] == m_lpszPos)
						m_iHiEnd--;
					else
						m_iHiStart--;

					if (m_iHiEnd < 0)
					{
						m_iHiEnd = 0;
					}
					if (m_iHiStart < 0)
					{
						m_iHiStart = 0;
					}
					if (m_iHiStart == m_iHiEnd)
					{
						m_iHiStart = 0;
						m_iHiEnd = 0;
					}
				}
				else if (m_lpszPos > m_szCmd)
				{
					m_iHiEnd = m_lpszPos - m_szCmd;
					m_iHiStart = m_iHiEnd - 1;
				}
			}
			else
			{
				m_iHiEnd = 0;
				m_iHiStart = 0;
			}

			if (m_lpszPos > m_szCmd)
			{
				m_lpszPos--;
			}
			break;

		case DIK_RIGHT:

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
			{
				int iLen = strlen(m_szCmd);

				if (m_iHiEnd)
				{
					if (&m_szCmd[m_iHiEnd] == m_lpszPos)
						m_iHiEnd++;
					else
						m_iHiStart++;

					if (m_iHiEnd > iLen)
					{
						m_iHiEnd = iLen;
					}
					if (m_iHiStart > iLen)
					{
						m_iHiStart = iLen;
					}
					if (m_iHiStart == m_iHiEnd)
					{
						m_iHiStart = 0;
						m_iHiEnd = 0;
					}
				}

				else if (*m_lpszPos)
				{
					m_iHiStart = m_lpszPos - m_szCmd;
					m_iHiEnd = m_iHiStart + 1;
				}
			}
			else
			{
				m_iHiEnd = 0;
				m_iHiStart = 0;
			}

			if (*m_lpszPos)
			{
				m_lpszPos++;
			}
			break;

		case DIK_BACK:

			if (m_iHiEnd)
			{


				char* lpszDst = &m_szCmd[m_iHiStart];
				char* lpszSrc = &m_szCmd[m_iHiEnd];

				while (*lpszSrc)
				{
					*lpszDst++ = *lpszSrc++;
				}

				*lpszDst = '\0';


				m_lpszPos = &m_szCmd[m_iHiStart];


				m_iHiStart = 0;
				m_iHiEnd = 0;
			}
			else if (m_lpszPos > m_szCmd)
			{


				char* lpszTmp = m_lpszPos;

				do
				{

					lpszTmp[-1] = *lpszTmp;
					lpszTmp++;
				} while (*lpszTmp);


				lpszTmp[-1] = '\0';


				m_lpszPos--;

				if (m_lpszDraw > m_szCmd)
					m_lpszDraw--;
			}
			break;

		case DIK_DELETE:

			if (m_iHiEnd)
			{


				char* lpszDst = &m_szCmd[m_iHiStart];
				char* lpszSrc = &m_szCmd[m_iHiEnd];

				while (*lpszSrc)
				{
					*lpszDst++ = *lpszSrc++;
				}

				*lpszDst = '\0';


				m_lpszPos = &m_szCmd[m_iHiStart];


				m_iHiStart = 0;
				m_iHiEnd = 0;
			}
			else if (m_lpszPos)
			{


				char* lpszTmp = m_lpszPos;

				do
				{

					*lpszTmp = lpszTmp[1];
					lpszTmp++;
				} while (*lpszTmp);

				if (m_lpszDraw > m_szCmd)
					m_lpszDraw--;
			}
			break;

		case DIK_RETURN:

			m_iHiStart = 0;
			m_iHiEnd = 0;


			if (*m_szCmd)
			{

				m_dHistory.Add(m_szCmd);
				m_iCmdIndex = m_dHistory.Length();

				ExecLine(m_szCmd, true);
				MemSet(m_szCmd, 0, sizeof(m_szCmd));
				m_lpszPos = m_szCmd;
			}
			break;

		case DIK_INSERT:

			m_fOverwrite = !m_fOverwrite;
			break;

		case DIK_TAB:

			if (bAltPressed)
				break;


			m_iHiStart = 0;
			m_iHiEnd = 0;

			if (!m_fCompleting)
			{
				m_iCurMatch = -1;
				m_dMatches.Clear();


				m_lpszStart = strchr(m_szCmd, ' ');

				if (!m_lpszStart)
				{
					m_lpszStart = m_szCmd;
					m_Commands.GetCompletions(m_dMatches);
				}
				else if (!strchr(m_lpszStart + 1, ' '))
				{


					*m_lpszStart = '\0';
					TConsoleCommand* lpCommand = m_Commands.Get(m_szCmd);
					*m_lpszStart = ' ';

					if (lpCommand)
					{
						m_lpszStart++;
						lpCommand->GetCompletions(m_lpszStart, &m_dMatches);
					}
				}
				else
				{
					break;
				}

				m_fCompleting = true;
			}


			if (m_dMatches.Length())
			{
				if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT))
				{
					m_iCurMatch--;

					if (m_iCurMatch < 0)
					{
						m_iCurMatch = m_dMatches.Length() - 1;
					}
				}
				else
				{
					m_iCurMatch = (m_iCurMatch + 1) % m_dMatches.Length();
				}


				strcpy(m_lpszStart, m_dMatches[m_iCurMatch].GetBufPtr());
			}

			m_lpszPos = m_szCmd + strlen(m_szCmd);
			// R36: no break; TAB falls through to the default key handling.

		default:



			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LCONTROL) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RCONTROL))
			{
				if (*lpcKeys == DIK_C)
				{
					DoCopy();
					break;
				}
				if (*lpcKeys == DIK_V)
				{
					DoPaste();
					break;
				}
				break;
			}

			if (IStandard->base.pIF->Input()->DebugKeyState(DIK_LSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_RSHIFT) || IStandard->base.pIF->Input()->DebugKeyState(DIK_CAPITAL))
			{
				c = g_rgcASCII_Shifted[*lpcKeys];
			}
			else
			{
				c = g_rgcASCII[*lpcKeys];
			}

			if (c)
			{
				if (m_iHiEnd)
				{


					char* lpszDst = &m_szCmd[m_iHiStart];
					char* lpszSrc = &m_szCmd[m_iHiEnd];
					*lpszDst++ = c;

					while (*lpszSrc)
					{
						*lpszDst++ = *lpszSrc++;
					}

					*lpszDst = '\0';


					m_lpszPos = &m_szCmd[m_iHiStart + 1];


					m_iHiStart = 0;
					m_iHiEnd = 0;

					break;
				}

				if (*m_lpszPos && m_fOverwrite)
				{
					*m_lpszPos++ = c;
				}

				else if (strlen(m_szCmd) < sizeof(m_szCmd))
				{
					char d;
					char* lpszTmp;

					lpszTmp = m_lpszPos;

					do
					{

						d = *lpszTmp;
						*lpszTmp = c;
						c = d;
						lpszTmp++;
					} while (c);


					*lpszTmp = '\0';


					m_lpszPos++;
				}
			}



			break;
		}
	}
	GetClientRect(&rect);

	// Scroll the command line so the cursor stays visible.
	if (m_lpszPos < m_lpszDraw)
	{
		m_lpszDraw = m_lpszPos;
	}
	else if (m_lpszPos != m_lpszDraw)
	{




		int iDiff = m_lpszPos - m_lpszDraw;
		float rWidth = rect.width;
		rWidth -= TRndFont::GetASCIIStringWidth(0, m_szPrompt, m_vScale.x);
		int iNumChars = int(rWidth / m_vTextExtent.x);

		if (iDiff >= iNumChars)
		{
			m_lpszDraw += iDiff - iNumChars;
		}
	}
}

void TConsole::RenderPrompt(TRectangle rcArea) // FUNCTION: SHH 0x10f53cf0
{
	TVector2 vPos(rcArea.x, rcArea.y + rcArea.height - m_vTextExtent.y);
	TRectangle rect = rcArea;
	rect.x = static_cast<float>(static_cast<int>(vPos.x));
	rect.y = static_cast<float>(static_cast<int>(vPos.y));
	rect.height = static_cast<float>(static_cast<int>(TRndFont::GetHeight(0, m_vScale.y)));
	TRnd2DPrim::Rectangle(rect, true, TColor(TRGBA(0.5f, 0.0f, 0.0f, 0.0f)), true, 0.0f, false, -1);
	TRnd2DPrim::Rectangle(rect, false, TColor(TRGBA(0.5f, 1.0f, 1.0f, 1.0f)), true, 0.0f, false, -1);
	TRndFont::DrawASCIIString(rcArea.x, rcArea.y + rcArea.height - m_vTextExtent.y, m_szPrompt, TColor(TRGBA(1.0f, 1.0f, 1.0f, 0.0f)), m_vScale.x, m_vScale.y, -1, -1);
}









void TConsole::RenderCommand(TRectangle rcArea) // FUNCTION: SHH 0x10f53f10
{

	// R36: The original enlarges a copy of the client rectangle and leaves it unused.


	TRectangle bg = rcArea;
	bg.x -= 20.0;
	bg.y -= 20.0;
	bg.width += 20.0;
	bg.height += 20.0;

	RenderPrompt(rcArea);
	int iPromptWidth = int(TRndFont::GetASCIIStringWidth(0, m_szPrompt, m_vScale.x));

	rcArea.x += iPromptWidth;
	rcArea.width -= iPromptWidth;


	rcArea.y += int(rcArea.height - m_vTextExtent.y);








	int iNumChars = MMin(int(strlen(m_lpszDraw)), int(rcArea.width / m_vTextExtent.x));

	TRndFont::DrawASCIIString(rcArea.x, rcArea.y, m_lpszDraw, TColor(TRGBA(1.0f, 1.0f, 1.0f, 0.0f)), m_vScale.x, m_vScale.y, iNumChars, -1);







	if (m_iHiEnd)
	{

		int iDrawStart = int(m_lpszDraw - m_szCmd);

		int iHiStart;
		int iDrawEnd = iDrawStart + iNumChars; // R36: The original computes the last visible character index without using it.

		iHiStart = MMax(0, m_iHiStart - iDrawStart);
		int iHiEnd = MMin(iNumChars, m_iHiEnd - m_iHiStart + iHiStart);




		TRectangle rect;
		rect.x = float(int(rcArea.x + iHiStart * m_vTextExtent.x));
		rect.y = float(int(rcArea.y));
		rect.width = float(int((iHiEnd - iHiStart) * m_vTextExtent.x));
		rect.height = float(int(m_vTextExtent.y));




		TRnd2DPrim::Rectangle(rect, true, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), false, 0.0f, false, -1);


		TRndFont::DrawASCIIString(rcArea.x + iHiStart * m_vTextExtent.x, rect.y, m_lpszDraw + iHiStart, TColor(TRGBA(1.0f, 0.0f, 0.0f, 0.0f)), m_vScale.x, m_vScale.y, iHiEnd - iHiStart, -1);

	}
	rcArea.x += int((m_lpszPos - m_lpszDraw) * m_vTextExtent.x);

	unsigned __int64 ulTime = TTimerManager::GetClocks();


	float deltaTime = TTimerManager::ConvertDeltaClocksToMs(ulTime, m_ulLastBlinkTime);

	if (deltaTime > 500.0)
	{
		m_ulLastBlinkTime = ulTime;
		m_fDrawCursor = !m_fDrawCursor;
	}
	if (m_fDrawCursor) RenderCursor(rcArea);
}

void TConsole::RenderCursor(TRectangle rcArea) // FUNCTION: SHH 0x10f54530
{



	TRectangle rect;
	rect.x = rcArea.x;
	rect.y = rcArea.y;
	rect.width = 1.0f;
	rect.height = float(int(m_vTextExtent.y) - 1);

	TRnd2DPrim::Rectangle(rect, true, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), false, 0.0f, false, -1);

}

void TConsole::RenderSeparator(TRectangle rcArea) // FUNCTION: SHH 0x10f545e0
{
	int iNumChars;
	float rLineHeight = float(m_vTextExtent.y * 1.25); // RULE-EXCEPTION: R17, the original computes this line height without using it.




	if (m_iHistOffset)
	{




		iNumChars = int(float(rcArea.width - 10.0) / m_vTextExtent.x);
		char szTmp[256];
		int i;
		for (i = 0; i < iNumChars; ++i)
			szTmp[i] = (i & 3) ? ' ' : '^';









		szTmp[i] = '\0';

		TRndFont::DrawASCIIString(rcArea.x + 5.0, rcArea.y + rcArea.height - m_vTextExtent.y * 1.5,
			szTmp, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), m_vScale.x, m_vScale.y, -1, -1);
	}
	else
	{
		TRectangle rect;
		rect.x = float(rcArea.x + 5.0);
		rect.y = float(int(rcArea.y + rcArea.height - m_vTextExtent.y - 1.0));
		rect.width = float(rcArea.width - 10.0);
		rect.height = 1.0f;
		TRnd2DPrim::Rectangle(rect, true, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), false, 0.0f, false, -1);
	}
}

void TConsole::RenderHistory(TRectangle rcArea) // FUNCTION: SHH 0x10f54860
{
	TTextWrap::TWrapInfo* lpInfo;
	int iLine = 0;
	float rY = rcArea.height;
	for (int i = m_dWraps.Length() - 1; i >= 0; --i)
	{
		for (int j = m_dWraps[i].m_dInfo.Length() - 1; j >= 0; --j)
		{
			iLine++;
			if (iLine < m_iHistOffset)
				continue;
			lpInfo = &m_dWraps[i].m_dInfo[j];
			rY -= m_vTextExtent.y;
			if (rY >= 0.0f)
			{
				TColor color(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
				TRndFont::DrawASCIIString(rcArea.x, rcArea.y + rY, (*m_dWraps[i].m_strText) + lpInfo->m_iStart, color, m_vScale.x, m_vScale.y, lpInfo->m_iLength, -1);
			}
		}
	}
}















void TConsole::RenderWindows() // FUNCTION: SHH 0x10f54a20
{
	TRectangle rect;
	TConsoleWindow* lpWindow;
	for (int i = 0; i < m_dWindows.Length(); ++i)
	{
		lpWindow = m_dWindows[i];
		if (lpWindow->m_ulKey1 &&
			IStandard->base.pIF->Input()->DebugKeyState(lpWindow->m_ulKey1) == 1 &&
			!IStandard->base.pIF->Input()->DebugKeyState(0x2a) &&
			!IStandard->base.pIF->Input()->DebugKeyState(0x36) &&
			!IStandard->base.pIF->pStaticParams->noControl)
		{
			if (lpWindow->m_fCtrl == (IStandard->base.pIF->Input()->DebugKeyState(0x1d) > 0 || IStandard->base.pIF->Input()->DebugKeyState(0x9d) > 0))
			{
				if (lpWindow->m_fAlt == (IStandard->base.pIF->Input()->DebugKeyState(0x38) || IStandard->base.pIF->Input()->DebugKeyState(0xb8)))
				{
					lpWindow->SetVisible(!lpWindow->GetVisible());
				}
			}
		}
		if (lpWindow->GetVisible() && lpWindow->m_lpDisplay->CanDisplay() && lpWindow != m_lpMoving && lpWindow != m_lpSizing)
		{
			lpWindow->GetClientRect(&rect);
			m_dDebugStrings.Clear();
			m_vDbgWinExtent.Set(0.0f, 0.0f);
			lpWindow->m_lpDisplay->DrawDebugInfo(rect, m_vTextExtent);
			if (lpWindow->m_ulFlags & 2)
			{
				lpWindow->m_lpDisplay->GetExtent(&m_vDbgWinExtent, m_vTextExtent);
				lpWindow->SetClientExtent(m_vDbgWinExtent);
			}
			if (lpWindow->m_ulFlags & 0x3c)
			{
				lpWindow->SetClientExtent(m_vDbgWinExtent);
			}
			lpWindow->Dock();
			lpWindow->Render();
			for (int j = 0; j < m_dDebugStrings.Length(); ++j)
			{
				PositionString(&m_dDebugStrings[j], lpWindow);
			}
			if (lpWindow->m_lpDisplay)
				lpWindow->m_lpDisplay->PostRender();
		}
	}
}






















void TConsole::Render() // FUNCTION: SHH 0x10f54ff0
{
	if (!m_fMini)
		TConsoleWindow::Render();
	TRectangle rcArea;
	GetClientRect(&rcArea);
	RenderCommand(rcArea);
	if (!m_fMini)
	{
		rcArea.height -= static_cast<int>(m_vTextExtent.y);
		RenderSeparator(rcArea);
		rcArea.height -= static_cast<int>(m_vTextExtent.y * 2.0);
		RenderHistory(rcArea);
	}
	else
	{
		if (m_printfTimer && TTimerManager::GetClocksDeltaAndConvertMs(m_printfTimer) < 3000.0)
		{
			int h = static_cast<int>(m_vTextExtent.y) * m_printfCount;
			if (h > rcArea.height)
				h = static_cast<int>(rcArea.height);
			rcArea.y = rcArea.y + rcArea.height - static_cast<int>(m_vTextExtent.y) - h;
			rcArea.height = static_cast<float>(h);
			RenderHistory(rcArea);
		}
		else
		{
			m_printfTimer = 0;
			m_printfCount = 0;
		}
	}
	// Original quirk: checks m_movingWindowTimer but passes m_printfTimer to GetClocksDeltaAndConvertMs.
	if (m_movingWindowTimer && TTimerManager::GetClocksDeltaAndConvertMs(m_printfTimer) > 500.0)
		m_movingWindowTimer = 0;
	TConsoleWindow* lpWindow;
	if (m_lpMoving && m_lpMoving != this)
	{
		lpWindow = m_lpMoving;
		lpWindow->Render();
		lpWindow->GetClientRect(&rcArea);
		lpWindow->m_lpDisplay->DrawDebugInfo(rcArea, m_vTextExtent);
	}
	if (m_lpSizing && m_lpSizing != this)
	{
		lpWindow = m_lpSizing;
		lpWindow->Render();
		lpWindow->GetClientRect(&rcArea);
		lpWindow->m_lpDisplay->DrawDebugInfo(rcArea, m_vTextExtent);
	}
}










void TConsole::printf(const char* buffer) // FUNCTION: SHH 0x10f553a0
{




	int iLen = StrLen(buffer);
	if (iLen >= m_iPrintBufLen)
	{
		m_iPrintBufLen = StrLen(buffer) + 1;
		delete m_lpszPrintBuf; // The original uses scalar delete for its character buffer.
		m_lpszPrintBuf = new char[m_iPrintBufLen];
	}
	StrCpy(m_lpszPrintBuf, buffer);

	TRectangle rect;
	GetClientRect(&rect);

	TTextWrap& tw = m_dWraps[m_dWraps.Add(TTextWrap(0, 0.0f))];
	tw.SetScale(m_vScale.x);
	tw.SetWidth(static_cast<int>(rect.width));
	tw.SetText(m_lpszPrintBuf);

	m_iTotalLines += tw.m_dInfo.Length();

	m_printfCount++;
	m_printfTimer = TTimerManager::GetClocks();

}
void TConsole::printf(const TString& str) // FUNCTION: SHH 0x10f555f0
{
	printf(*str);
	TNetwork::LogToConsole("TConsole", *str);
}






















TConsoleWindow* TConsole::GetDebugWindow(const char* lpszName) // FUNCTION: SHH 0x10f55640
{
	ASSERT(lpszName);
	if (!StrICmp(lpszName, "console"))
		return this;
	for (int i = 0; i < m_dWindows.Length(); ++i)
	{
		if (!StrICmp(lpszName, *m_dWindows[i]->m_strName))
			return m_dWindows[i];
	}
	return 0;
}
TConsoleDebugDisplay* TConsole::GetDebugWindowDisplay(const char* pWindowName) // FUNCTION: SHH 0x10f55710
{
	TConsoleWindow* lpWindow = GetDebugWindow(pWindowName);
	if (lpWindow)
	{
		return lpWindow->GetDisplay();
	}
	return 0;
}
void* TConsole::AddDebugDisplay(char* lpszName, TConsoleDebugDisplay* lpDisplay, unsigned int ulFlags, unsigned int ulKey1, bool fCtrl, bool fAlt) // FUNCTION: SHH 0x10f55750
{
	TConsoleWindow* lpWindow = new TConsoleWindow(lpszName, lpDisplay, ulFlags, ulKey1, fCtrl, fAlt);
	lpDisplay->m_hDbgWnd = lpWindow;
	m_dWindows.Add(lpWindow);
	return lpWindow;
}




bool TConsole::VisibleDebugDisplay(void* wnd) // FUNCTION: SHH 0x10f55800
{
	for (int i = 0; i < m_dWindows.Length(); ++i)
	{
		if (m_dWindows[i]->m_lpDisplay->m_hDbgWnd == wnd)
			return m_dWindows[i]->m_fVisible;
	}
	return false;
}



















void TConsole::ShowDebugDisplay(void* hDbgWnd, bool fShow) // FUNCTION: SHH 0x10f55880
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetVisible(fShow);
}

void TConsole::SizeDebugDisplay(void* hDbgWnd, int lSizeX, int lSizeY) // FUNCTION: SHH 0x10f558d0
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetExtent(lSizeX, lSizeY);
}

void TConsole::MoveDebugDisplay(void* hDbgWnd, int lPosX, int lPosY) // FUNCTION: SHH 0x10f55930
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetOffset(lPosX, lPosY);
}

void TConsole::DockDebugDisplay(void* hDbgWnd, unsigned int ulDocking) // FUNCTION: SHH 0x10f55990
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetDocking(0);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetDocking(ulDocking);
}

void TConsole::SetStyle(void* hDbgWnd, unsigned int style) // FUNCTION: SHH 0x10f559f0
{
	ASSERT(hDbgWnd);
	static_cast<TConsoleWindow*>(hDbgWnd)->SetStyle(style);
}
void TConsole::PositionString(TDebugString* lpdbs, TConsoleWindow* lpWindow) // FUNCTION: SHH 0x10f55a40
{
	TRectangle rcArea; lpWindow->GetClientRect(&rcArea);
	float x, y, w;
	switch (lpdbs->dbga)
	{
	case DBGALIGN_LEFT:
		x = rcArea.x + lpdbs->vOffset.x; y = rcArea.y + lpdbs->vOffset.y;
		break;
	case DBGALIGN_CENTER:
		w = TRndFont::GetASCIIStringWidth(0, lpdbs->string, m_vScale.x);
		x = rcArea.x + lpdbs->vOffset.x + (rcArea.width + w) * 0.5;
		y = rcArea.y + lpdbs->vOffset.y;
		break;
	case DBGALIGN_RIGHT:
		w = TRndFont::GetASCIIStringWidth(0, lpdbs->string, m_vScale.x);
		x = rcArea.x + lpdbs->vOffset.x + (rcArea.width - w);
		y = rcArea.y + lpdbs->vOffset.y;
		break;
	}
	TRndFont::DrawASCIIString(x, y, lpdbs->string, lpdbs->color, m_vScale.x, m_vScale.y, -1, -1); }
void TConsole::SetRelativeVarsPath(const TString& relative) // FUNCTION: SHH 0x10f55be0
{
	m_relativeVarsPath = relative;
}

const TArray<TString>& TConsole::GetHistory() // FUNCTION: SHH 0x10f55c00
{
	return m_dHistory;
}





void TConsole::DrawDebugString(void* hDbgWnd, const char* lpszBuf, const TVector2& vOffset, const TColor& color, DBGALIGN dbga) // FUNCTION: SHH 0x10f55c20
{
	TDebugString* lpdbs = &m_dDebugStrings[m_dDebugStrings.Add(TDebugString())];
	lpdbs->vOffset.x = vOffset.x; lpdbs->vOffset.y = vOffset.y;
	lpdbs->color = color;
	lpdbs->dbga = dbga;
	StrNCpy(lpdbs->string, lpszBuf, 128);
	lpdbs->string[127] = 0;
	m_vDbgWinExtent.x = MMax(m_vDbgWinExtent.x, vOffset.x + m_vTextExtent.x * strlen(lpszBuf));
	m_vDbgWinExtent.y = MMax(m_vDbgWinExtent.y, vOffset.y + m_vTextExtent.y);
}














void TConsole::SetCommandLine(const char* commandLine) // FUNCTION: SHH 0x10f55e30
{
	strcpy(m_szCmd, commandLine);
	int iLength = StrLen(commandLine);
	m_lpszPos = m_szCmd + iLength;
}






int TConsole::GetCommandLength() // FUNCTION: SHH 0x10f55ec0
{
	return strlen(m_szCmd);
}






void TConsole::TTextWrap::WrapText() // FUNCTION: SHH 0x10f55f00
{
	int iStart = 0;
	int iLength = 0;
	const char* pText = m_strText.GetBufPtr();
	int iRemaining = m_strText.Length();
	int iNumChars = int(m_iWidth / TRndFont::GetASCIIStringWidth(0, " ", m_rScale));
	TWrapInfo* lpInfo;

	while (iRemaining > 0)
	{
		while (isspace(*pText) && iRemaining > 0)
		{
			++pText;
			--iRemaining;
			++iStart;
		}

		if (!iRemaining)
			break;

		iLength = MMin(iNumChars, iRemaining);





		lpInfo = &m_dInfo[m_dInfo.Add(TWrapInfo())];
		lpInfo->m_iStart = iStart;

		if (iRemaining > iLength)
		{
			for (const char* pSpace = pText + iLength; pSpace > pText; --pSpace)
			{
				if (*pSpace != ' ')
					continue;
				iLength = pSpace - pText;
				break;
			}
		}

		lpInfo->m_iLength = iLength;
		iRemaining -= iLength;
		iStart += iLength;
		pText += iLength;
	}
}









void TConsole::TTextWrap::SetText(char* lpszBuf) // FUNCTION: SHH 0x10f56060
{
	m_strText.Set(lpszBuf);
	WrapText();
}


void TConsole::SetMovingWindow(TConsoleWindow* lpControl) // FUNCTION: SHH 0x10f56090
{
	if (lpControl->GetVisible())
	{
		m_lpMoving = lpControl;
		m_movingWindowTimer = TTimerManager::GetClocks();
	}
}

void TConsole::RemoveDebugDisplayAndFreeMemoryAndFreeMemory(TConsoleDebugDisplay* lpDisplay) // FUNCTION: SHH 0x10f560e0
{
	if (lpDisplay)
	{
		TConsoleWindow* lpWindow = static_cast<TConsoleWindow*>(lpDisplay->m_hDbgWnd);
		m_dWindows.RemoveItem(lpWindow);
		delete lpWindow;
	}
}

const char* TConsole::GetCommandLine() // FUNCTION: SHH 0x10f55ea0
{
	return m_szCmd;
}

// FUNCTION: SHH 0x10f5fb90 (no PDB evidence: ?OnMapUnload@TConsole@@WFE@AEXXZ)
// FUNCTION: SHH 0x10f5fba0 (no PDB evidence: ?Render@TConsole@@WFE@AEXXZ)

// Compiler-generated in this object:
// FUNCTION: SHH 0x10f58750 ??_GCommandFinalImpl@TConsoleBase@@UAEPAXI@Z
// FUNCTION: SHH 0x10f58850 ??_EVariableFinalImpl@TConsoleBase@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5a4a0 ??_GTConsoleBase@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5a820 ??_GTConsole@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5a860 ??1VariableImpl@TConsole@@UAE@XZ
// FUNCTION: SHH 0x10f5a880 ??1CommandImpl@TConsole@@UAE@XZ
// FUNCTION: SHH 0x10f5a8a0 ??_GVariableImpl@TConsole@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5a8e0 ??_ECommandImpl@TConsole@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5aa10 ??_ETTextWrap@TConsole@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5bb20 ??_E?$THashString@PAUcvar@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5bb60 ??_G?$THashString@PAUTConsoleCommand@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5bba0 ??_G?$THashString@UTString@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5c4e0 ??_E?$THashNode@UTString@@@@QAEPAXI@Z
// FUNCTION: SHH 0x10f5c570 ??1?$THashNode@UTString@@@@QAE@XZ
// FUNCTION: SHH 0x10f5db90 ??_E?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5dbd0 ??_E?$TArray@PAUTConsoleWindow@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5dc10 ??_E?$TArray@UTTextWrap@TConsole@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5dc50 ??0TTextWrap@TConsole@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f5dd00 ??_E?$TArray@UTDebugString@TConsole@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f5fb80 ??_ETConsole@@WFE@AEPAXI@Z
void TConsoleBase::VariableFinalImpl::GetSortedList(TArray<TString>* lpdVariables) const // FUNCTION: SHH 0x10f4ebe0
{
	const TVariableNode* lpNode;
	for (int i = 0; i < m_Variables.TableSize(); ++i)
	{
		lpNode = m_Variables[i];
		while (lpNode)
		{
			{
				TString str(lpNode->m_lpszKey);
				lpdVariables->Add(str);
			}
			lpNode = lpNode->m_lpNext;
		}
	}
	lpdVariables->Sort(AlphaAscendingSortProc);
}
// cvcolor::setstring is defined in consolevariables.h.
// FUNCTION: SHH 0x10f5a4e0 ?GetClientRect@TConsoleWindow@@UAEXPAUTRectangle@@@Z
// FUNCTION: SHH 0x10f5a5c0 ?SetOffset@TConsoleWindow@@UAEXHH@Z
// FUNCTION: SHH 0x10f5a5f0 ?SetStyle@TConsoleWindow@@UAEXI@Z
// FUNCTION: SHH 0x10f5a610 ?GetOffset@TConsoleWindow@@UBEABUTVector2@@XZ
// FUNCTION: SHH 0x10f5a630 ?GetExtent@TConsoleWindow@@UBEABUTVector2@@XZ
// FUNCTION: SHH 0x10f5a650 ?ResizeWindow@TConsoleWindow@@UAEXHHHH@Z
// FUNCTION: SHH 0x10f5a6a0 ?SetVisible@TConsoleWindow@@UAEX_N@Z
// FUNCTION: SHH 0x10f5a700 ?GetVisible@TConsoleWindow@@UAE_NXZ
// FUNCTION: SHH 0x10f5aaa0 ??1?$THashString@PAUcvar@@$0CF@@@UAE@XZ
// FUNCTION: SHH 0x10f5ab60 ?Find@?$THashString@PAUcvar@@$0CF@@@QBEPAUcvar@@PBD@Z
// FUNCTION: SHH 0x10f5ac20 ?Insert@?$THashString@PAUcvar@@$0CF@@@QAEXPBDPAUcvar@@@Z
// FUNCTION: SHH 0x10f5ade0 ??1?$THashString@PAUTConsoleCommand@@$0CF@@@UAE@XZ
// FUNCTION: SHH 0x10f5aea0 ?Find@?$THashString@PAUTConsoleCommand@@$0CF@@@QBEPAUTConsoleCommand@@PBD@Z
// FUNCTION: SHH 0x10f5af60 ?Find@?$THashString@PAUTConsoleCommand@@$0CF@@@QBE_NAAPAPAUTConsoleCommand@@PBD@Z
// FUNCTION: SHH 0x10f5b020 ?Insert@?$THashString@PAUTConsoleCommand@@$0CF@@@QAEXPBDPAUTConsoleCommand@@@Z
// FUNCTION: SHH 0x10f5b1e0 ??1?$THashString@UTString@@$0CF@@@UAE@XZ
// FUNCTION: SHH 0x10f5b2a0 ?AccumulateNames@?$THashString@UTString@@$0CF@@@QBEXAAU?$TArray@PBD@@@Z
// FUNCTION: SHH 0x10f5b310 ?Find@?$THashString@UTString@@$0CF@@@QBE_NAAPAUTString@@PBD@Z
// FUNCTION: SHH 0x10f5b3d0 ?Remove@?$THashString@UTString@@$0CF@@@QAE_NPBD@Z
// FUNCTION: SHH 0x10f5b5a0 ?Insert@?$THashString@UTString@@$0CF@@@QAEXPBDUTString@@@Z
// FUNCTION: SHH 0x10f5b7c0 ?Clear@?$THashString@UTString@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10f5b940 ?setstring@?$cvar_type@M@@UAEXABUTString@@@Z
// FUNCTION: SHH 0x10f5b9a0 ?setstring@?$cvar_type@H@@UAEXABUTString@@@Z
// FUNCTION: SHH 0x10f5ba00 ?setstring@?$cvar_type@_N@@UAEXABUTString@@@Z
// FUNCTION: SHH 0x10f5ba60 ?setstring@?$cvar_type@UTString@@@@UAEXABUTString@@@Z
// FUNCTION: SHH 0x10f5bac0 ?setstring@?$cvar_type@UTColor@@@@UAEXABUTString@@@Z
// FUNCTION: SHH 0x10f5bbe0 ?HashKey@?$THashString@PAUcvar@@$0CF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10f5bcb0 ?Clear@?$THashString@PAUcvar@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10f5be00 ?HashKey@?$THashString@PAUTConsoleCommand@@$0CF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10f5bed0 ?Clear@?$THashString@PAUTConsoleCommand@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10f5c020 ?HashKey@?$THashString@UTString@@$0CF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10f5c0f0 ??1?$THashAllocator@PAUcvar@@@@QAE@XZ
// FUNCTION: SHH 0x10f5c150 ?Allocate@?$THashAllocator@PAUcvar@@@@QAEPAU?$THashNode@PAUcvar@@@@XZ
// FUNCTION: SHH 0x10f5c210 ??1?$THashAllocator@PAUTConsoleCommand@@@@QAE@XZ
// FUNCTION: SHH 0x10f5c270 ?Allocate@?$THashAllocator@PAUTConsoleCommand@@@@QAEPAU?$THashNode@PAUTConsoleCommand@@@@XZ
// FUNCTION: SHH 0x10f5c330 ??1?$THashAllocator@UTString@@@@QAE@XZ
// FUNCTION: SHH 0x10f5c3a0 ?Allocate@?$THashAllocator@UTString@@@@QAEPAU?$THashNode@UTString@@@@XZ
// FUNCTION: SHH 0x10f5c460 ?Free@?$THashAllocator@UTString@@@@QAEPAU?$THashNode@UTString@@@@PAU2@@Z
// FUNCTION: SHH 0x10f5c590 ?Free@?$THashAllocator@PAUcvar@@@@QAEPAU?$THashNode@PAUcvar@@@@PAU2@@Z
// FUNCTION: SHH 0x10f5c610 ?Free@?$THashAllocator@PAUTConsoleCommand@@@@QAEPAU?$THashNode@PAUTConsoleCommand@@@@PAU2@@Z
// FUNCTION: SHH 0x10f5c690 ??0?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAE@XZ
// FUNCTION: SHH 0x10f5c710 ??1?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@UAE@XZ
// FUNCTION: SHH 0x10f5c820 ?Clear@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXXZ
// FUNCTION: SHH 0x10f5c8c0 ?OnHeapSwitch@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@UAEXXZ
// FUNCTION: SHH 0x10f5c900 ?OnHeapReset@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@UAEXXZ
// FUNCTION: SHH 0x10f5c9e0 ?Add@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEHABUTWrapInfo@TTextWrap@TConsole@@@Z
// FUNCTION: SHH 0x10f5cb40 ??0?$TArray@PAUTConsoleWindow@@@@QAE@XZ
// FUNCTION: SHH 0x10f5cbc0 ??1?$TArray@PAUTConsoleWindow@@@@UAE@XZ
// FUNCTION: SHH 0x10f5ccb0 ?OnHeapSwitch@?$TArray@PAUTConsoleWindow@@@@UAEXXZ
// FUNCTION: SHH 0x10f5ccf0 ?OnHeapReset@?$TArray@PAUTConsoleWindow@@@@UAEXXZ
// FUNCTION: SHH 0x10f5cdb0 ?Add@?$TArray@PAUTConsoleWindow@@@@QAEHABQAUTConsoleWindow@@@Z
// FUNCTION: SHH 0x10f5cf10 ??0?$TArray@UTTextWrap@TConsole@@@@QAE@XZ
// FUNCTION: SHH 0x10f5cf90 ??1?$TArray@UTTextWrap@TConsole@@@@UAE@XZ
// FUNCTION: SHH 0x10f5d0c0 ?OnHeapSwitch@?$TArray@UTTextWrap@TConsole@@@@UAEXXZ
// FUNCTION: SHH 0x10f5d100 ?OnHeapReset@?$TArray@UTTextWrap@TConsole@@@@UAEXXZ
// FUNCTION: SHH 0x10f5d200 ?Add@?$TArray@UTTextWrap@TConsole@@@@QAEHABUTTextWrap@TConsole@@@Z
// FUNCTION: SHH 0x10f5d3f0 ??0?$TArray@UTDebugString@TConsole@@@@QAE@XZ
// FUNCTION: SHH 0x10f5d470 ??1?$TArray@UTDebugString@TConsole@@@@UAE@XZ
// FUNCTION: SHH 0x10f5d580 ?Clear@?$TArray@UTDebugString@TConsole@@@@QAEXXZ
// FUNCTION: SHH 0x10f5d620 ?OnHeapSwitch@?$TArray@UTDebugString@TConsole@@@@UAEXXZ
// FUNCTION: SHH 0x10f5d660 ?OnHeapReset@?$TArray@UTDebugString@TConsole@@@@UAEXXZ
// FUNCTION: SHH 0x10f5d740 ?Add@?$TArray@UTDebugString@TConsole@@@@QAEHABUTDebugString@TConsole@@@Z
// FUNCTION: SHH 0x10f5dad0 ??$ClearAndDelete@U?$TArray@PAUTConsoleWindow@@@@@@YAXAAU?$TArray@PAUTConsoleWindow@@@@@Z
// FUNCTION: SHH 0x10f5dd40 ?ClearAndDelete@?$THashString@PAUcvar@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10f5dea0 ?ClearAndDelete@?$THashString@PAUTConsoleCommand@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10f5e090 ??0?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10f5e160 ?At@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEAAUTWrapInfo@TTextWrap@TConsole@@H@Z
// FUNCTION: SHH 0x10f5e250 ?Expand@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@AAEXH@Z
// FUNCTION: SHH 0x10f5e2f0 ?MoveToNewBuffer@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@AAEXXZ
// FUNCTION: SHH 0x10f5e3d0 ?Clear@?$TArray@PAUTConsoleWindow@@@@QAEXXZ
// FUNCTION: SHH 0x10f5e450 ?At@?$TArray@PAUTConsoleWindow@@@@QAEAAPAUTConsoleWindow@@H@Z
// FUNCTION: SHH 0x10f5e540 ?Remove@?$TArray@PAUTConsoleWindow@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f5e5b0 ?Idx@?$TArray@PAUTConsoleWindow@@@@QBEHABQAUTConsoleWindow@@@Z
// FUNCTION: SHH 0x10f5e610 ?Expand@?$TArray@PAUTConsoleWindow@@@@AAEXH@Z
// FUNCTION: SHH 0x10f5e6b0 ?MoveToNewBuffer@?$TArray@PAUTConsoleWindow@@@@AAEXXZ
// FUNCTION: SHH 0x10f5e760 ?At@?$TArray@UTTextWrap@TConsole@@@@QAEAAUTTextWrap@TConsole@@H@Z
// FUNCTION: SHH 0x10f5e850 ?Expand@?$TArray@UTTextWrap@TConsole@@@@AAEXH@Z
// FUNCTION: SHH 0x10f5e8f0 ?MoveToNewBuffer@?$TArray@UTTextWrap@TConsole@@@@AAEXXZ
// FUNCTION: SHH 0x10f5e970 ?At@?$TArray@UTDebugString@TConsole@@@@QAEAAUTDebugString@TConsole@@H@Z
// FUNCTION: SHH 0x10f5ea70 ?Expand@?$TArray@UTDebugString@TConsole@@@@AAEXH@Z
// FUNCTION: SHH 0x10f5eb10 ?MoveToNewBuffer@?$TArray@UTDebugString@TConsole@@@@AAEXXZ
// FUNCTION: SHH 0x10f5ebd0 ?Add@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10f5ec60 ?SetAllocLength@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXH@Z
// FUNCTION: SHH 0x10f5ee90 ?Allocate@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@CAPAUTWrapInfo@TTextWrap@TConsole@@H@Z
// FUNCTION: SHH 0x10f5eee0 ?Erase@?$TArray@PAUTConsoleWindow@@@@QAEXPAPAUTConsoleWindow@@0@Z
// FUNCTION: SHH 0x10f5efc0 ?SetAllocLength@?$TArray@PAUTConsoleWindow@@@@QAEXH@Z
// FUNCTION: SHH 0x10f5f170 ?Allocate@?$TArray@PAUTConsoleWindow@@@@CAPAPAUTConsoleWindow@@H@Z
// FUNCTION: SHH 0x10f5f1c0 ?SetAllocLength@?$TArray@UTTextWrap@TConsole@@@@QAEXH@Z
// FUNCTION: SHH 0x10f5f320 ?Allocate@?$TArray@UTTextWrap@TConsole@@@@CAPAUTTextWrap@TConsole@@H@Z
// FUNCTION: SHH 0x10f5f370 ??$UninitializedCopy@PAUTTextWrap@TConsole@@PAU12@@opt@@YAXPAUTTextWrap@TConsole@@00@Z
// FUNCTION: SHH 0x10f5f430 ?SetAllocLength@?$TArray@UTDebugString@TConsole@@@@QAEXH@Z
// FUNCTION: SHH 0x10f5f630 ?Allocate@?$TArray@UTDebugString@TConsole@@@@CAPAUTDebugString@TConsole@@H@Z
// FUNCTION: SHH 0x10f5f680 ?Erase@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXPAUTWrapInfo@TTextWrap@TConsole@@0@Z
// FUNCTION: SHH 0x10f5f780 ??$Add@PBUTWrapInfo@TTextWrap@TConsole@@@?$TArray@UTWrapInfo@TTextWrap@TConsole@@@@QAEXPBUTWrapInfo@TTextWrap@TConsole@@0@Z
// FUNCTION: SHH 0x10f5f7c0 ?Erase@?$TArray@UTTextWrap@TConsole@@@@QAEXPAUTTextWrap@TConsole@@0@Z
// FUNCTION: SHH 0x10f5f8e0 ??$Move@PAUTTextWrap@TConsole@@PAU12@@opt@@YAXPAUTTextWrap@TConsole@@00@Z
// FUNCTION: SHH 0x10f5f9b0 ?Erase@?$TArray@UTDebugString@TConsole@@@@QAEXPAUTDebugString@TConsole@@0@Z
// FUNCTION: SHH 0x10f5fad0 ??$placement_new@UTDebugString@TConsole@@U12@@@YAPAUTDebugString@TConsole@@PAXABU01@@Z
template TArray<TConsole::TTextWrap::TWrapInfo>::TArray<TConsole::TTextWrap::TWrapInfo>();
template TArray<TConsole::TTextWrap::TWrapInfo>::~TArray<TConsole::TTextWrap::TWrapInfo>();
template void TArray<TConsole::TTextWrap::TWrapInfo>::Clear();
template void TArray<TConsole::TTextWrap::TWrapInfo>::OnHeapSwitch();
template void TArray<TConsole::TTextWrap::TWrapInfo>::OnHeapReset();
template int TArray<TConsole::TTextWrap::TWrapInfo>::Add(const TConsole::TTextWrap::TWrapInfo& value);
template TArray<TConsoleWindow *>::TArray<TConsoleWindow *>();
template TArray<TConsoleWindow *>::~TArray<TConsoleWindow *>();
template void TArray<TConsoleWindow *>::OnHeapSwitch();
template void TArray<TConsoleWindow *>::OnHeapReset();
template int TArray<TConsoleWindow *>::Add(TConsoleWindow* const& value);
template TArray<TConsole::TTextWrap>::TArray<TConsole::TTextWrap>();
template TArray<TConsole::TTextWrap>::~TArray<TConsole::TTextWrap>();
template void TArray<TConsole::TTextWrap>::OnHeapSwitch();
template void TArray<TConsole::TTextWrap>::OnHeapReset();
template int TArray<TConsole::TTextWrap>::Add(const TConsole::TTextWrap& value);
template TArray<TConsole::TDebugString>::TArray<TConsole::TDebugString>();
template TArray<TConsole::TDebugString>::~TArray<TConsole::TDebugString>();
template void TArray<TConsole::TDebugString>::Clear();
template void TArray<TConsole::TDebugString>::OnHeapSwitch();
template void TArray<TConsole::TDebugString>::OnHeapReset();
template int TArray<TConsole::TDebugString>::Add(const TConsole::TDebugString& value);
template void ClearAndDelete<TArray<TConsoleWindow *> >(TArray<TConsoleWindow *>& c);
template TArray<TConsole::TTextWrap::TWrapInfo>::TArray<TConsole::TTextWrap::TWrapInfo>(const TArray<TConsole::TTextWrap::TWrapInfo>& srcArray);
template TConsole::TTextWrap::TWrapInfo& TArray<TConsole::TTextWrap::TWrapInfo>::At(int _idx);
template void TArray<TConsole::TTextWrap::TWrapInfo>::Expand(int newCount);
template void TArray<TConsole::TTextWrap::TWrapInfo>::MoveToNewBuffer();
template void TArray<TConsoleWindow *>::Clear();
template TConsoleWindow*& TArray<TConsoleWindow *>::At(int _idx);
template bool TArray<TConsoleWindow *>::Remove(int i);
template int TArray<TConsoleWindow *>::Idx(TConsoleWindow* const& value) const;
template void TArray<TConsoleWindow *>::Expand(int newCount);
template void TArray<TConsoleWindow *>::MoveToNewBuffer();
template TConsole::TTextWrap& TArray<TConsole::TTextWrap>::At(int _idx);
template void TArray<TConsole::TTextWrap>::Expand(int newCount);
template void TArray<TConsole::TTextWrap>::MoveToNewBuffer();
template TConsole::TDebugString& TArray<TConsole::TDebugString>::At(int _idx);
template void TArray<TConsole::TDebugString>::Expand(int newCount);
template void TArray<TConsole::TDebugString>::MoveToNewBuffer();
template void TArray<TConsole::TTextWrap::TWrapInfo>::Add(const TArray<TConsole::TTextWrap::TWrapInfo>& other);
template void TArray<TConsole::TTextWrap::TWrapInfo>::SetAllocLength(int nElement);
template TConsole::TTextWrap::TWrapInfo* TArray<TConsole::TTextWrap::TWrapInfo>::Allocate(int numElements);
template void TArray<TConsoleWindow *>::Erase(TConsoleWindow** first, TConsoleWindow** last);
template void TArray<TConsoleWindow *>::SetAllocLength(int nElement);
template TConsoleWindow** TArray<TConsoleWindow *>::Allocate(int numElements);
template void TArray<TConsole::TTextWrap>::SetAllocLength(int nElement);
template TConsole::TTextWrap* TArray<TConsole::TTextWrap>::Allocate(int numElements);
template void opt::UninitializedCopy<TConsole::TTextWrap *,TConsole::TTextWrap *>(TConsole::TTextWrap* first, TConsole::TTextWrap* last, TConsole::TTextWrap* where);
template void TArray<TConsole::TDebugString>::SetAllocLength(int nElement);
template TConsole::TDebugString* TArray<TConsole::TDebugString>::Allocate(int numElements);
template void TArray<TConsole::TTextWrap::TWrapInfo>::Erase(TConsole::TTextWrap::TWrapInfo* first, TConsole::TTextWrap::TWrapInfo* last);
template void TArray<TConsole::TTextWrap::TWrapInfo>::Add<TConsole::TTextWrap::TWrapInfo const *>(const TConsole::TTextWrap::TWrapInfo* first, const TConsole::TTextWrap::TWrapInfo* last);
template void TArray<TConsole::TTextWrap>::Erase(TConsole::TTextWrap* first, TConsole::TTextWrap* last);
template void opt::Move<TConsole::TTextWrap *,TConsole::TTextWrap *>(TConsole::TTextWrap* first, TConsole::TTextWrap* last, TConsole::TTextWrap* where);
template void TArray<TConsole::TDebugString>::Erase(TConsole::TDebugString* first, TConsole::TDebugString* last);
template void THashString<TString, 37>::AccumulateNames(TArray<const char*>& dName) const;
