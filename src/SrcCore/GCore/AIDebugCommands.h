#ifndef AIDEBUGCOMMANDS_H
#define AIDEBUGCOMMANDS_H

#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"

struct TConsoleCommandAIDebug : public TConsoleCommand
{
	typedef bool (*AIDebugCommandHandler)(const TArray<TString>&);
	struct TAIDebugCommandHandlerDef
	{
		const char* szCmd;
		bool (*pfnHandler)(const TArray<TString>&);
	};
	virtual const char* GetDescription() const;
	TConsoleCommandAIDebug();
	virtual bool Execute(const TArray<TString>& dArgs);
	static void PrintUsage(const char* szMsg);
	static bool ExecuteCommand_AddPrim(const TArray<TString>& dArgs);
	static bool ExecuteCommand_ClearPrim(const TArray<TString>& dArgs);
	static bool ExecuteCommand_WarpCam(const TArray<TString>& dArgs);
	static bool ExecuteCommand_TriggerHint(const TArray<TString>& dArgs);
	static bool UseDefaultArgValue(const TString& arg);
	static bool ParsePosition(const TString& arg, TVector& vPos, int& hAttachTo);
};

#endif
