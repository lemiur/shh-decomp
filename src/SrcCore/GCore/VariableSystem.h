#ifndef VARIABLESYSTEM_H
#define VARIABLESYSTEM_H

#include "VariableDefinition.h"
#include "StdMap.h"

struct TXMLVariableList;

struct TVariableSystem
{
	TVariableSystem();
	~TVariableSystem();
	static TVariableSystem* GetInstance() { if (!s_pVariableSystem) s_pVariableSystem = new TVariableSystem(); return s_pVariableSystem; }
	static TVariableSystem* GetInstance() { if (!s_pVariableSystem) s_pVariableSystem = new TVariableSystem; return s_pVariableSystem; } // variablesystem.h:49
	static void PreCache(const char* pFilename);
	bool LoadVariableDefinitions(const char* pFilename);
	bool ReloadVariableDefinitions(const char* pFilename);
	bool SaveVariableDefinitions(const char* pFilename);
	bool IsLoaded();
	void UpdateGlobalVariable(const TVariableDefinition& varDef);
	void UpdateCharacterVariable(unsigned int hCharacter, const TVariableDefinition& varDef);
	bool GetVariableDefinition(const TIDString& idString, TVariableDefinition& varDef);
	bool GetVariableDefinition(unsigned __int64 idString, TVariableDefinition& varDef);
	bool GetCharacterVariable(unsigned int hCharacter, const TIDString& idString, TVariableDefinition& varDef);
	const TArray<TVariableDefinition>& GetDefinitionList();
	void Destroy();
	void RegisterVariableCallback(const TIDString& idString, void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&));
	void RegisterVariableScript(const TIDString& idString, const TIDString& scriptName);
	void SaveVariablesForRelaunch(TString& SaveData);
	void LoadVariablesFromRelaunch(const TString& SaveData);

protected:
	void CreateCharacterVariableMap(unsigned int hCharacter);
	void SetCharacterVariable(unsigned int hCharacter, const TVariableDefinition& varDef);
	void CreateVariableMapFromXMLData(TXMLVariableList& xmlVarList);
	void RestoreVariableMapFromXMLData(TXMLVariableList& xmlVarList);
	void ClearAllVariables();

	bool m_bDataLoaded;
	TMap<unsigned __int64, TVariableDefinition> m_dVariableDefinitions;
	TMap<unsigned __int64, void (*)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)> m_dCallbacks;
	TMap<unsigned __int64, TIDString> m_dScripts;
	TMap<unsigned int, TMap<unsigned __int64, TVariableDefinition>*> m_dCharacterVariables;
	static TVariableSystem* s_pVariableSystem;
};

#endif
