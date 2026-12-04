#ifndef INSTANCEMANAGERLOG_H
#define INSTANCEMANAGERLOG_H

struct TScriptDef;

struct TTrackScriptDef
{
	TScriptDef* pDef;
	int depth;
	int usage;
};

struct TInstanceManagerLog
{
	static void Execute();
protected:
	static bool ScriptDefCallback(TScriptDef* pDef, int depth, void* pAppData);
};

#endif
