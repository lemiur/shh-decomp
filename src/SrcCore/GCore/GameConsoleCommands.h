#ifndef GAMECONSOLECOMMANDS_H
#define GAMECONSOLECOMMANDS_H

#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"

struct TConsoleCommandSpawn : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Spawn an instance of an IType"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandQuit : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Quit the game"; }
	virtual bool Execute(const TArray<TString>& dArgs); // override, gameconsolecommands.cpp:304
};

struct TConsoleCommandReload : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Reload the current map"; }
	virtual bool Execute(const TArray<TString>& dArgs); // override, gameconsolecommands.cpp:1066
};

struct TConsoleCommandReportMem : public TConsoleCommand
{
	virtual const char* GetDescription() const; // override
	virtual bool Execute(const TArray<TString>& dArgs); // override, gameconsolecommands.cpp:1597
};

struct TConsoleLogStrings : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Log out all registered strings"; }
	virtual bool Execute(const TArray<TString>& dArguments); // override, gameconsolecommands.cpp:1816
};

struct TConsoleCommandMessageBox : public TConsoleCommand
{
	virtual const char* GetDescription() const; // override
	virtual bool Execute(const TArray<TString>& dArguments); // override, gameconsolecommands.cpp:2161
};

struct TConsoleCommandAnimState : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Log out player anim state"; }
	virtual bool Execute(const TArray<TString>& dArguments); // override, gameconsolecommands.cpp:2244
};

struct TConsoleCommandFastCAP : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Allow FastCAP to begin"; }
	virtual bool Execute(const TArray<TString>& args); // override, gameconsolecommands.cpp:2282
};

struct TConsoleCommandReloadAI : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "reload AI database"; }
	virtual bool Execute(const TArray<TString>& __formal); // override, gameconsolecommands.cpp:2332
};

struct TConsoleCommandReloadPackage : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Reload a script package"; }
	virtual bool Execute(const TArray<TString>& params); // override, gameconsolecommands.cpp:2533
};

struct TConsoleCommandStartFunctionProfiler : public TConsoleCommand
{
	virtual const char* GetDescription() const;
	virtual bool Execute(const TArray<TString>& args);
};

struct TConsoleCommandReloadCameras : public TConsoleCommand
{
	virtual const char* GetDescription() const;
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandNetSimulator : public TConsoleCommand
{
	virtual const char* GetDescription() const;
	virtual bool Execute(const TArray<TString>& args);
};

struct TConsoleCommandVariableOutput : public TConsoleCommand
{
	virtual const char* GetDescription() const;
	virtual bool Execute(const TArray<TString>& dParams);
};

#endif
