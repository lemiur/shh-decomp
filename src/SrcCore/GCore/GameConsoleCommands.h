#ifndef GAMECONSOLECOMMANDS_H
#define GAMECONSOLECOMMANDS_H

#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"

struct TConsoleCommandSpawn : public TConsoleCommand
{
	virtual const char* GetDescription() const;
	virtual bool Execute(const TArray<TString>& dArgs);
};

#endif
