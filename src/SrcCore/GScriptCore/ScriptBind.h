#ifndef SCRIPTBIND_H
#define SCRIPTBIND_H
#include "XMLHeader.h"
#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "StdString.h"

struct TString;
struct TXMLPropertyFormatter;
struct TInteractiveMeshScriptBind {
	TIDString m_idsSequenceName; /* +0x000 */
	TArray<TString> m_dBindName; /* +0x00C */
	TInteractiveMeshScriptBind(); // scriptbind.cpp:621
	void XML_Serialize(TXMLPropertyFormatter& f); // scriptbind.cpp:626
}; // sizeof 0x2C

struct TScriptBind {
	TString m_strBindName; /* +0x000 */
	TString m_strBindType; /* +0x004 */
	TString m_strBindString; /* +0x008 */
	bool m_bExclude; /* +0x00C */
	bool m_bLoadSequence; /* +0x00D */
	int m_lType; /* +0x010 */
	TScriptBind(); // scriptbind.cpp:21
	void XML_Serialize(TXMLPropertyFormatter& formatter); // scriptbind.cpp:29
}; // sizeof 0x14

struct TAnimBind {
	TIDString m_idsAnimName; /* +0x000 */
	int m_refCount; /* +0x00C */
	TAnimBind(); // scriptbind.cpp:236
}; // sizeof 0x10

enum GlobalScriptBindTypes
{
	ScriptBindType_Level = 0,
	ScriptBindType_Character = 1,
	ScriptBindType_IMS = 2,
	ScriptBindType_Weapon = 3,
	GlobalScriptBindType_Count = 4
};

struct TScriptBindList
{
	TArray<TScriptBind> m_Binds;

	void XML_Serialize(TXMLPropertyFormatter& formatter);
	const TScriptBind* FindScriptBind(const char* pszBindName) const;
};

struct TInteractiveMeshScriptBindsXML
{
	TArray<TInteractiveMeshScriptBind> m_dBind;

	TInteractiveMeshScriptBindsXML();
	void XML_Serialize(TXMLPropertyFormatter& f);
	TInteractiveMeshScriptBind* FindScriptBind(const TIDString& idsSequence);
};

struct TScriptBindNameList
{
	void AddName(const char* pszName);
	bool ContainsName(const char* pszName, unsigned int ulTestLength) const;
	void ClearAllNames() { m_NameList.Clear(); }

private:
	TArray<TString> m_NameList;
};

struct TScriptBindNameIDList
{
	void AddName(const TIDString& idName);
	bool ContainsName(const TIDString& idName) const;
	void ClearAllNames() { m_NameList.Clear(); }

private:
	TArray<TIDString> m_NameList;
};

struct TScriptBindInstanceCounter;
namespace scripting { struct TSequence; }

struct TScriptBindSystem
{
	TScriptBindList m_BindList;
	TInteractiveMeshScriptBindsXML m_bindsXML;

	TInteractiveMeshScriptBind* GetIMSScriptBind(const TIDString& idsSequenceName);
	void Deserialize();
	void XML_Serialize(TXMLPropertyFormatter& formatter);
	void LevelInit();
	void FlagScriptBoundResources();
	void ExcludeSequences(TArray<unsigned int>* pCategoryArray);
	void ExcludeAllScriptBindSequences();
	static TScriptBindSystem* GetSingleton() { static TScriptBindSystem sgSingleton; return &sgSingleton; }
	void SetInstanceCounter(TScriptBindInstanceCounter* pCounter) { m_pInstanceCounter = pCounter; }
	TScriptBindInstanceCounter* GetInstanceCounter() { return m_pInstanceCounter; }

private:
	TScriptBindSystem() : m_pInstanceCounter(NULL) {}
	void LevelInitScriptBind(TScriptBind& rBind);
	bool CheckScriptBind(scripting::TSequence* pSequence);

	TScriptBindInstanceCounter* m_pInstanceCounter;
};

struct TScriptBindInstanceCounter
{
	TScriptBindNameList m_CharacterNames;
	TScriptBindNameIDList m_IMSNames;
	virtual void ClearAll() // FUNCTION: SHH 0x10dee150 // Verify the two inline name-list clears.
	{
		m_CharacterNames.ClearAllNames();
		m_IMSNames.ClearAllNames();
	}
};

#endif
