#ifndef SHV_SILENTHILLCONSOLECOMMANDS_H
#define SHV_SILENTHILLCONSOLECOMMANDS_H

#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"

struct TConsoleCommandPhysicsSnapshot : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Takes a snapshot of all the physics bodies and their state in the world."; } // FUNCTION: SHH 0x10dee3a0
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandEmo : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Changes a character to a different emotion (i.e. \"emo ALX SadPain\")"; } // FUNCTION: SHH 0x10dee3c0
	virtual bool Execute(const TArray<TString>& args);
};

struct TConsoleCommandResetDialogueTrees : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Resets the state of all dialogue trees in a level"; } // FUNCTION: SHH 0x10dee3e0
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandCreateMapScreenshots : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Takes screenshots of all ICurrentMaps in the level."; } // FUNCTION: SHH 0x10dee400
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSetMomKilled : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Sets MomKilled stats to true"; } // FUNCTION: SHH 0x10dee420
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSetDadForgiven : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Sets ForgaveDad stats to true"; } // FUNCTION: SHH 0x10dee440
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSetWheelerSaved : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Sets WheelerSaved stats to true"; } // FUNCTION: SHH 0x10dee460
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandShowEndingVars : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Shows the status of the ending selection variables"; } // FUNCTION: SHH 0x10dee480
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandLoadCinematic : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Loads a cin by index"; } // FUNCTION: SHH 0x10dee4a0
	virtual bool Execute(const TArray<TString>& dArgs);
};

#endif
