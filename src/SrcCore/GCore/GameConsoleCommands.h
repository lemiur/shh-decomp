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

struct TConsoleCommandSetBind : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Create a controller binding"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandAddBind : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Add a controller binding to an existing location"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSetConfig : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Set a custom controller configuration"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandEvent : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Trigger, UnTrigger, Ghost or Unghost an object by id or name"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandDelete : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Delete IType instance"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandRumble : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Controller rumble testing and recording"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandRumbleScale : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Globally scales controller rumble magnitude"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandTestCondition : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Test character dialogue condition"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandKill : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Kill character nearest to the player"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandKillAll : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Kill all visible character"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandChangeMap : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Load a new map"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandNextmap : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Load the next map in sequence"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSay : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Have player say an explicit line"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandVideo : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Execute an FMV"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandWatch : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Watch a specific console variable"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandCutscene : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Trigger a cutscene"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandDie : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Kill the player"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandGod : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Toggle God Mode"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandWarp : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Warp to a certain IPointWarp"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandLogInstances : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Log out all object instances"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandBugsave : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Save map and location to a .bug file"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandBugload : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Jump to location of .bug file"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandLogObjectMem : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Log out memory taken by ghosted/unghosted objects"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandLogMem : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Log out all memory categories"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandLogCharMem : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Log out ghost/active state of all loaded characters"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandLogClass : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Log out all IType classes"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandCrash : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Generate an access violation crash"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandExecuteScript : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Execute a script on player"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandExecuteScriptTarget : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Execute script on nearest enemy"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSetProp : public TConsoleCommand
{
	TConsoleCommandSetProp() { m_strUsage.Set("setprop [-c] <classname> \"<property>\" <value>"); }
	virtual const char* GetDescription() const { return "Sets a property to a value for all instances of a class"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandTrigger : public TConsoleCommand
{
	TConsoleCommandTrigger() { m_strUsage.Set("trigger <object name or id> [-u] [-c [cinematic name]]"); }
	virtual const char* GetDescription() const { return "Trigger an object by name or id"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandStartFunctionProfiler : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Start function profiling"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandNetSimulator : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Network Packetloss and latency simulator"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandNetChat : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Network Chat Command"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandReloadTable : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "reload reaction tables"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandReloadWeapon : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "reload weapon xml"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandReloadCameras : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "reload camera xmls"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandVariableOutput : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Write out the current variables."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandSetCameraFrame : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Set the location of the camera based on the camera log information."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandWound : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Wound a character."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandIMSInterrupt : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Interrupt the Character during an IMS."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandIMSGenScriptBind : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Generates the script bind information for IMS."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandTick : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Enables/Disables an objects Tick flag for testing."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandGhost : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Ghosts/UnGhosts an object for testing."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandReverbPreset : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Set the audio reverb to the specified preset."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandReloadMap : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Fast-reload the map."; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandStartSequenceEditor : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Start the in game sequence editor"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommandAddAmmoToWeapon : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Add Ammo to the in hand weapon if any"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleTrans : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Trans player into a specified sequence"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleTransTarget : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Trans nearest character into a specified sequence"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleDismember : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Dismember a limb on current player"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleProfile : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Profile a timer"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleMoveto : public TConsoleCommand
{
	TConsoleMoveto() { m_strUsage.Set("moveto x y z"); }
	virtual const char* GetDescription() const { return "Move player to location"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleFace : public TConsoleCommand
{
	TConsoleFace() { m_strUsage.Set("face x y z"); }
	virtual const char* GetDescription() const { return "make player face a certain direction"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleLockStream : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Lock an input stream"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

struct TConsoleCommnadPlaycin : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Play a level cinematic by name"; }
	virtual bool Execute(const TArray<TString>& dArgs);
};

bool IsAlpha(char c); // declared here rather than StdMem_Helper.h to avoid /O2 scheduling drift in MXML.cpp
struct TMemoryCategory;
enum TMemoryGroup;
void MainReportMemory(const char* pName);
void Mem_LogCategory(const TMemoryCategory* pCat, bool bShowStacks);
void Mem_LogGroup(TMemoryGroup group, const char* pDisplayName);
void Mem_LogSequenceGroup(int seqNumber);
void Mem_LogRefinementGroup(int seqNumber);
namespace physics { void CreateMemorySnapshot(); }

#endif
