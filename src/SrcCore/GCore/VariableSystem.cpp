#include "VariableSystem.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "StdFileName.h"

#include "XMLDataLoader.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdGlobalResource.h"
#include "VariableOperationNames.h"
TVariableSystem* TVariableSystem::s_pVariableSystem;

#include "GObjects/GO.h"
#include "ICharacter.h"
#include "AITools.h"

#include "../GScriptCore/ScriptAPIDefs.h"






















// Starts without any variables. The definitions are loaded later from an XML file.
TVariableSystem::TVariableSystem() : m_bDataLoaded(false) // FUNCTION: SHH 0x10257400
{


}
TVariableSystem::~TVariableSystem() // FUNCTION: SHH 0x102574e0
{


}
void TVariableSystem::Destroy() // FUNCTION: SHH 0x102575f0
{
	ClearAllVariables();
}
// Deletes all definitions and all character variables. The registered callbacks and scripts stay.
void TVariableSystem::ClearAllVariables() // FUNCTION: SHH 0x10257610
{

	m_dVariableDefinitions.Clear();


	const TArray<unsigned int>& dKeys = m_dCharacterVariables.EnumerateKeys();
	for (unsigned int i = 0; i < dKeys.Length(); ++i)
	{
		unsigned int hCharacter = dKeys.At(i);

		TMap<unsigned __int64, TVariableDefinition>* pCharMap = 0;

		if (m_dCharacterVariables.Get(hCharacter, pCharMap))
			delete pCharMap;
	}

	m_dCharacterVariables.Clear();
}








// Precaches the file with the variable definitions, GameInfo/Variables.xml unless another name is given. Takes
// the binary version if binary XML is on and there is one.
void TVariableSystem::PreCache(const char* pFilename) // FUNCTION: SHH 0x10257760
{

	TFileName fileName;
	if (pFilename)
		fileName.SetFile(pFilename);
	else
		fileName.SetFile(TString("%s/%s", "GameInfo", "Variables.xml"));


	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_XML, 0);
}







// Loads the variable definitions from a file, GameInfo/Variables.xml by default. This replaces all definitions
// and values, but character variables that already exist stay. Returns false if the file cannot be read.
bool TVariableSystem::LoadVariableDefinitions(const char* pFilename) // FUNCTION: SHH 0x10257880
{
	TXMLVariableList variableList;


	TFileName fileName;
	if (pFilename)
		fileName.SetFile(pFilename);
	else

		fileName.SetFile(TString("%s/%s", "GameInfo", "Variables.xml"));



	m_bDataLoaded = false;
	if (TXMLDataLoader::XML_Deserialize("VariableDefinitions", variableList, fileName, true))
	{
		CreateVariableMapFromXMLData(variableList);
		m_bDataLoaded = true;
	}

	return m_bDataLoaded;
}








// Replaces all definitions with those from the file. Callbacks and scripts are not run.
void TVariableSystem::CreateVariableMapFromXMLData(TXMLVariableList& xmlVarList) // FUNCTION: SHH 0x102579b0
{
	m_dVariableDefinitions.Clear();

	for (unsigned int i = 0; i < xmlVarList.m_dVariables.Length(); ++i)
	{
		TVariableDefinition& varDef = xmlVarList.m_dVariables[i];
		m_dVariableDefinitions.Add(varDef.m_name.ToUlong(), varDef);
	}
}







// Sets the variables back to the values in the file, GameInfo/Variables.xml by default, and runs their
// callbacks and scripts. Used when a checkpoint is cleared. Returns false if the file cannot be read.
bool TVariableSystem::ReloadVariableDefinitions(const char* pFilename) // FUNCTION: SHH 0x10257a70
{
	TXMLVariableList variableList;


	TFileName fileName;
	if (pFilename)
		fileName.SetFile(pFilename);
	else

		fileName.SetFile(TString("%s/%s", "GameInfo", "Variables.xml"));



	m_bDataLoaded = false;
	if (TXMLDataLoader::XML_Deserialize("VariableDefinitions", variableList, fileName, true))
	{
		RestoreVariableMapFromXMLData(variableList);
		m_bDataLoaded = true;
	}

	return m_bDataLoaded;
}







// Gives each variable in the file its value from there, and runs its callback and script. Asserts on a variable
// that is not defined yet and skips it.
void TVariableSystem::RestoreVariableMapFromXMLData(TXMLVariableList& xmlVarList) // FUNCTION: SHH 0x10257ba0
{
	for (unsigned int i = 0; i < xmlVarList.m_dVariables.Length(); ++i)
	{
		TVariableDefinition& varDef = xmlVarList.m_dVariables.At(i);
		UpdateGlobalVariable(varDef);
	}
}







// Changes a variable that is already defined, then runs its callback and has the player run its script. Both
// also run if the value stays the same. Asserts if there is no such variable.
void TVariableSystem::UpdateGlobalVariable(const TVariableDefinition& varDef) // FUNCTION: SHH 0x10257c00
{
	ASSERTMSG(varDef.IsValid(), "Invalid variable definition.");



	TVariableDefinition globalVarDef;
	if (!m_dVariableDefinitions.Get(varDef.m_name.ToUlong(), globalVarDef))
	{
		ASSERTMSG(0, TErrorString("The variable %s is not in the definition list.", varDef.m_name.ToCharPtr()));
		return;
	}

	TVariableDefinition varOrig(globalVarDef);
	m_dVariableDefinitions.Set(varDef.m_name.ToUlong(), varDef);



	void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&);
	if (m_dCallbacks.Get(varDef.m_name.ToUlong(), pfnCallback) && pfnCallback)
	{
		pfnCallback(varDef.m_name, 0, varOrig, varDef);
	}



	TIDString scriptName;
	if (m_dScripts.Get(varDef.m_name.ToUlong(), scriptName))
	{
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
		if (pPlayer)
		{
			TScriptData_VarChange varChangeInfo;
			varChangeInfo.pNewVar = &varDef;
			varChangeInfo.pOldVar = &varOrig;
			pPlayer->m_script->Script_ExecuteScript(scriptName, &varChangeInfo);
		}
	}
}






// Copies a variable's definition with its current value into varDef. Returns false if there is no variable with
// that name. For a character variable, this gives the default value.
bool TVariableSystem::GetVariableDefinition(const TIDString& idString, TVariableDefinition& varDef) // FUNCTION: SHH 0x10257fb0
{
	if (m_dVariableDefinitions.Get(idString.ToUlong(), varDef))
		return true;

	return false;

}
















// Finds a variable by the number of its name instead of the name itself. Returns false if there is none.
bool TVariableSystem::GetVariableDefinition(unsigned __int64 idString, TVariableDefinition& varDef) // FUNCTION: SHH 0x10258010
{
	if (m_dVariableDefinitions.Get(idString, varDef))
		return true;

	return false;

}







// Gets a character's own copy of a variable. If the character has none yet, it is created from what the caller
// passes in varDef, so that must hold the variable's definition. Returns false only if the variable is not
// defined.
bool TVariableSystem::GetCharacterVariable(unsigned int hCharacter, const TIDString& idString, TVariableDefinition& varDef) // FUNCTION: SHH 0x10258040
{

	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;

	TVariableDefinition globalVarDef;

	if (!m_dVariableDefinitions.Get(idString.ToUlong(), globalVarDef))
	{
		ASSERTMSG(0, TErrorString("The variable %s is not in the definition list.", idString.ToCharPtr()));
		return false;
	}
	ASSERTMSG(!varDef.m_bGlobal, TErrorString("The variable %s is global, but is being associated with a character.", idString.ToCharPtr()));

	if (!m_dCharacterVariables.Get(hCharacter, pCharacterVars))
	{
		CreateCharacterVariableMap(hCharacter);
		SetCharacterVariable(hCharacter, varDef);
		return true;
	}

	if (!pCharacterVars->Get(idString.ToUlong(), varDef))
	{
		SetCharacterVariable(hCharacter, varDef);
	}

	return true;
}




// Creates an empty set of variables for a character that does not have one yet.
void TVariableSystem::CreateCharacterVariableMap(unsigned int hCharacter) // FUNCTION: SHH 0x102582f0
{
	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;
	bool bExists = m_dCharacterVariables.Get(hCharacter, pCharacterVars);
	ASSERTMSG(!bExists, "The character's variable map already exists.");

	pCharacterVars = new TMap<unsigned __int64, TVariableDefinition>;

	m_dCharacterVariables.Set(hCharacter, pCharacterVars);
}
// Stores a character's copy of a variable. The character must already have a set of variables.
void TVariableSystem::SetCharacterVariable(unsigned int hCharacter, const TVariableDefinition& varDef) // FUNCTION: SHH 0x10258430
{
	ASSERTMSG(varDef.IsValid(), "Invalid variable definition.");
	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;
	bool bExists = m_dCharacterVariables.Get(hCharacter, pCharacterVars);
	ASSERTMSG(bExists, "The character's variable map doesn't exist.");

	pCharacterVars->Set(varDef.m_name.ToUlong(), varDef);
}

// Changes a character's copy of a variable, then runs its callback and the character's script for it. On the
// first change the old value is empty. Always asserts, as it reads the old value into a global definition.
void TVariableSystem::UpdateCharacterVariable(unsigned int hCharacter, const TVariableDefinition& varDef) // FUNCTION: SHH 0x102585b0
{
	TVariableDefinition globalVarDef;
	if (!m_dVariableDefinitions.Get(varDef.m_name.ToUlong(), globalVarDef))
	{
		ASSERTMSG(0, TErrorString("The variable %s is not in the definition list.", varDef.m_name.ToCharPtr()));
		return;
	}
	ASSERTMSG(!varDef.m_bGlobal, TErrorString("The variable %s is global, but is being associated with a character.", varDef.m_name.ToCharPtr()));

	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;
	if (!m_dCharacterVariables.Get(hCharacter, pCharacterVars))
		CreateCharacterVariableMap(hCharacter);

	TVariableDefinition varOrig;
	TVariableDefinition varNew;
	GetCharacterVariable(hCharacter, varDef.m_name, varOrig);
	SetCharacterVariable(hCharacter, varDef);
	GetCharacterVariable(hCharacter, varDef.m_name, varNew);

	void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&);
	if (m_dCallbacks.Get(varDef.m_name.ToUlong(), pfnCallback) && pfnCallback)
		pfnCallback(varDef.m_name, hCharacter, varOrig, varNew);

	TIDString scriptName;
	if (m_dScripts.Get(varDef.m_name.ToUlong(), scriptName))
	{
		ICharacter* pChar = TAITools::FastCharacterCast(hCharacter);
		if (pChar)
		{
			TScriptData_VarChange varChangeInfo;
			varChangeInfo.pNewVar = &varNew;
			varChangeInfo.pOldVar = &varOrig;
			pChar->m_script->Script_ExecuteScript(scriptName, &varChangeInfo);
		}
	}
}






















// Returns all variables with their current values, including the defaults of the character variables.
const TArray<TVariableDefinition>& TVariableSystem::GetDefinitionList() // FUNCTION: SHH 0x102589e0
{
	return m_dVariableDefinitions.EnumerateData();
}








// Writes all variables with their current values to an XML file in GameInfo, Variables_Current.xml by default.
// Returns false if that fails.
bool TVariableSystem::SaveVariableDefinitions(const char* pFilename) // FUNCTION: SHH 0x10258a00
{
	TXMLVariableList variableList;



	TFileName fileName;
	if (pFilename)
		fileName.SetFile(TString("%s/%s.xml", "GameInfo", pFilename));
	else
		fileName.SetFile(TString("%s/%s", "GameInfo", "Variables_Current.xml"));

	const TArray<TVariableDefinition>& dVariables = GetInstance()->GetDefinitionList();
	for (int i = 0, Count = dVariables.Length(); i < Count; ++i)
		variableList.m_dVariables.Add(dVariables.At(i));




	bool bSuccess = TXMLDataLoader::XML_Serialize("VariableDefinitions", variableList, fileName, 0);

	return bSuccess;
}











// Sets the function to call when the variable changes. There is one per variable, so it replaces an earlier
// one. The function gets 0 as the character for a global variable.
void TVariableSystem::RegisterVariableCallback(const TIDString& idString, void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)) // FUNCTION: SHH 0x10258b90
{
	m_dCallbacks.Set(idString.ToUlong(), pfnCallback);
}








// Sets the script to run when the variable changes. The player runs it for a global variable, and the character
// itself for a character variable.
void TVariableSystem::RegisterVariableScript(const TIDString& idString, const TIDString& scriptName) // FUNCTION: SHH 0x10258be0
{
	m_dScripts.Set(idString.ToUlong(), scriptName);
}









// Writes a whole number as decimal digits. Zero gives an empty string, and negative numbers do not work.
template <class T>
void IToA(T number, char* pOutputBuffer) // FUNCTION: SHH 0x1025cd00
{
	char* p;
	T n = number;
	char* pEnd = pOutputBuffer;
	*pEnd = '0';
	while (n)
	{
		T s = n / 10;
		T q = s * 10;
		T r = n - q;
		n = s;
		*pEnd = static_cast<char>(r + '0');
		pEnd++;
	}
	*pEnd = '\0';
	p = pOutputBuffer;
	pEnd--;
	while (p < pEnd)
	{
		char tmp = *p;
		*p = *pEnd;
		*pEnd = tmp;
		p++;
		pEnd--;
	}
}








































// Reads the first whole number in a text. Spaces between the digits are skipped, and any other character ends
// the number. Everything before the first digit is skipped as well, including a minus sign, so the result is
// never negative.
template <class T>
void AToI(const char* pInputBuffer, T& result) // FUNCTION: SHH 0x1025ce20
{
	const char* p = pInputBuffer;
	while (*p)
	{
		if (*p >= '0' && *p <= '9')
			break;
		p++;
	}
	T sign = 1;
	if (*p == '-')
	{
		sign = static_cast<T>(-1);
		p++;
	}
	else if (*p == '+')
	{
		sign = 1;
		p++;
	}
	result = 0;
	while (*p)
	{
		if (*p >= '0' && *p <= '9')
		{
			result = result * 10 + *p - '0';
		}
		else if (*p != ' ')
		{
			result *= sign;
			return;
		}
		p++;
	}
	result *= sign;
}




















































// Appends all global variables to a string as "id:value," pairs, which the saved game then stores. Object
// pointers and character variables are left out. A string value must not contain a comma: loading cuts it off
// there and overruns a buffer at the next entry.
void TVariableSystem::SaveVariablesForRelaunch(TString& SaveData) // FUNCTION: SHH 0x10258c40
{
	char szId[256];
	const TArray<TVariableDefinition>& dVariables = GetInstance()->GetDefinitionList();
	for (int i = 0, Count = dVariables.Length(); i < Count; ++i)
	{
		const TVariableDefinition& varDef = dVariables[i];
		if (varDef.m_bGlobal)
		{
			IToA(varDef.m_name.ToUlong(), szId);

			switch (varDef.m_eType)
			{
			case VARTYPE_Bool:
				SaveData.Append(TString("%s%c%d,", szId, ':', varDef.m_bValue));
				Log(TString("TVariableSystem: Saving %s value %s.", *varDef.m_name.ToString(), varDef.m_bValue ? "TRUE" : "FALSE"));
				break;
			case VARTYPE_Int:
				SaveData.Append(TString("%s%c%d,", szId, ':', varDef.m_nValue));
				Log(TString("TVariableSystem: Saving %s value %d.", *varDef.m_name.ToString(), varDef.m_nValue));
				break;
			case VARTYPE_Float:
				SaveData.Append(TString("%s%c%f,", szId, ':', varDef.m_fValue));
				Log(TString("TVariableSystem: Saving %s value %.3f.", *varDef.m_name.ToString(), varDef.m_fValue));
				break;
			case VARTYPE_String:
				SaveData.Append(TString("%s%c%s,", szId, ':', *varDef.m_sValue));
				Log(TString("TVariableSystem: Saving %s value \"%s\".", *varDef.m_name.ToString(), *varDef.m_sValue));
				break;
			case VARTYPE_InstanceID:
				SaveData.Append(TString("%s%c%d,", szId, ':', varDef.m_nInstanceIDValue));
				Log(TString("TVariableSystem: Saving %s value %d.", *varDef.m_name.ToString(), varDef.m_nInstanceIDValue));
				break;
			}
		}
	}
}








































































// Sets the global variables from a string written by SaveVariablesForRelaunch(), and runs their callbacks and
// scripts. Warns about variables that no longer exist, and stops at an entry without a colon.
void TVariableSystem::LoadVariablesFromRelaunch(const TString& SaveData) // FUNCTION: SHH 0x102594d0
{
	if (SaveData.IsEmpty())
		return;

	char szBuffer[256];
	const char* szCur = *SaveData;
	TVariableDefinition def;

	while (szCur)
	{
		const char* pStart = szCur;
		pStart = strpbrk(szCur, "0123456789");
		if (!pStart)
			break;

		const char* pColon = StrChr(szCur, ':');
		if (!pColon)
		{
			Warning(WARNING_Programming, TString("VariableSystem: Variable %s was not saved properly and is missing a '%c'.", pStart, ':'));
			break;
		}

		int len = pColon - pStart;
		StrNCpy(szBuffer, pStart, len);
		szBuffer[len] = '\0';

		unsigned __int64 idString = 0;
		AToI(szBuffer, idString);

		const char* pVal = pColon + 1;
		if (!pVal)
		{
			Warning(WARNING_Programming, TString("VariableSystem: Variable %s was not saved properly and is missing a value.", pStart));
			break;
		}

		const char* pComma = StrChr(szCur, ',');
		if (!pComma)
		{
			StrCpy(szBuffer, pVal);
			szCur = 0;
		}
		else
		{
			len = pComma - pVal;
			StrNCpy(szBuffer, pVal, len);
			szBuffer[len] = '\0';
			szCur = pComma + 1;
		}

		if (GetInstance()->GetVariableDefinition(idString, def))
		{
			switch (def.m_eType)
			{
			case VARTYPE_Bool:
				def.m_bValue = AToI(szBuffer) != 0;
				Log(TString("TVariableSystem: Loading %s value %s.", *def.m_name.ToString(), def.m_bValue ? "TRUE" : "FALSE"));
				break;
			case VARTYPE_Int:
				def.m_nValue = AToI(szBuffer);
				Log(TString("TVariableSystem: Loading %s value %d.", *def.m_name.ToString(), def.m_nValue));
				break;
			case VARTYPE_Float:
				def.m_fValue = AToF(szBuffer);
				Log(TString("TVariableSystem: Loading %s value %.3f.", *def.m_name.ToString(), def.m_fValue));
				break;
			case VARTYPE_String:
				def.m_sValue = szBuffer;
				Log(TString("TVariableSystem: Loading %s value \"%s\".", *def.m_name.ToString(), *def.m_sValue));
				break;
			case VARTYPE_InstanceID:
				def.m_nInstanceIDValue = AToI(szBuffer);
				Log(TString("TVariableSystem: Loading %s value %d.", *def.m_name.ToString(), def.m_nInstanceIDValue));
				break;
			}
			GetInstance()->UpdateGlobalVariable(def);
		}
		else
		{
			Warning(WARNING_Programming, TString("VariableSystem: Variable %s was not found during LoadVariablesFromRelaunch.", pStart));
		}
	}
}















































































































































// Compiler-generated in this object:
// FUNCTION: SHH 0x1025aa50 ??1?$TMap@_KUTVariableDefinition@@@@QAE@XZ
// FUNCTION: SHH 0x1025aab0 ??1?$TMap@_KP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAE@XZ
// FUNCTION: SHH 0x1025ab10 ??1?$TMap@_KUTIDString@@@@QAE@XZ

// FUNCTION: SHH 0x1025abe0 ??0TVariableDefinition@@QAE@ABU0@@Z

// FUNCTION: SHH 0x1025cfd0 ??_G?$TArray@UTVariableDefinition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1025d010 ??4TVariableDefinition@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1025d110 ??_G?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1025faf0 ??_GTVariableDefinition@@QAEPAXI@Z









// FUNCTION: SHH 0x1025abc0 ??1TXMLVariableList@@QAE@XZ

// FUNCTION: SHH 0x1025acf0 ??0TXMLVariableList@@QAE@XZ // The original caller or body that emits this symbol remains open.



// FUNCTION: SHH 0x1025b1e0 ?Get@?$TMap@_KUTVariableDefinition@@@@QBE_NAB_KAAUTVariableDefinition@@@Z

// FUNCTION: SHH 0x1025b2a0 ?Set@?$TMap@_KUTVariableDefinition@@@@QAEXAB_KABUTVariableDefinition@@@Z


// FUNCTION: SHH 0x1025b370 ??0?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAE@XZ
// FUNCTION: SHH 0x1025b3f0 ??1?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAE@XZ
// FUNCTION: SHH 0x1025b4e0 ?OnHeapSwitch@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEXXZ
// FUNCTION: SHH 0x1025b520 ?OnHeapReset@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEXXZ
// FUNCTION: SHH 0x1025d0d0 ??_G?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEPAXI@Z
// FUNCTION: SHH 0x1025d150 ?Clear@?$TArray@_K@@QAEXXZ
// FUNCTION: SHH 0x1025f1f0 ?Expand@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@AAEXH@Z
// FUNCTION: SHH 0x1025f290 ?MoveToNewBuffer@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@AAEXXZ
// FUNCTION: SHH 0x1025fed0 ?SetAllocLength@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEXH@Z









// FUNCTION: SHH 0x1025ad20 ??0?$TArray@UTVariableDefinition@@@@QAE@XZ

// FUNCTION: SHH 0x1025ada0 ??1?$TArray@UTVariableDefinition@@@@UAE@XZ

// FUNCTION: SHH 0x1025aec0 ?OnHeapSwitch@?$TArray@UTVariableDefinition@@@@UAEXXZ

// FUNCTION: SHH 0x1025af00 ?OnHeapReset@?$TArray@UTVariableDefinition@@@@UAEXXZ

// FUNCTION: SHH 0x1025aff0 ?Add@?$TArray@UTVariableDefinition@@@@QAEHABUTVariableDefinition@@@Z

// FUNCTION: SHH 0x1025b900 ??0?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAE@XZ

// FUNCTION: SHH 0x1025b980 ??1?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAE@XZ

// FUNCTION: SHH 0x1025ba70 ?OnHeapSwitch@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAEXXZ

// FUNCTION: SHH 0x1025bab0 ?OnHeapReset@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAEXXZ

// FUNCTION: SHH 0x1025d1f0 ?Clear@?$TArray@UTVariableDefinition@@@@QAEXXZ

// FUNCTION: SHH 0x1025d2a0 ?At@?$TArray@UTVariableDefinition@@@@QAEAAUTVariableDefinition@@H@Z

// FUNCTION: SHH 0x1025d390 ?Expand@?$TArray@UTVariableDefinition@@@@AAEXH@Z

// FUNCTION: SHH 0x1025d430 ?MoveToNewBuffer@?$TArray@UTVariableDefinition@@@@AAEXXZ

// FUNCTION: SHH 0x1025d610 ?Clear@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXXZ

// FUNCTION: SHH 0x1025d690 ?Add@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEHABQAU?$TMap@_KUTVariableDefinition@@@@@Z

// FUNCTION: SHH 0x1025d7f0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z

// FUNCTION: SHH 0x1025d9a0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z

// FUNCTION: SHH 0x1025dae0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z

// FUNCTION: SHH 0x1025eb80 ??4?$TArray@UTVariableDefinition@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1025ec60 ?SetLength@?$TArray@UTVariableDefinition@@@@QAEXHABUTVariableDefinition@@@Z

// FUNCTION: SHH 0x1025eda0 ?SetAllocLength@?$TArray@UTVariableDefinition@@@@QAEXH@Z

// FUNCTION: SHH 0x1025ef00 ?Allocate@?$TArray@UTVariableDefinition@@@@CAPAUTVariableDefinition@@H@Z

// FUNCTION: SHH 0x1025f340 ?At@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEAAPAU?$TMap@_KUTVariableDefinition@@@@H@Z

// FUNCTION: SHH 0x1025f430 ?At@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QBEABQAU?$TMap@_KUTVariableDefinition@@@@H@Z

// FUNCTION: SHH 0x1025f520 ?Expand@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@AAEXH@Z

// FUNCTION: SHH 0x1025f5c0 ?MoveToNewBuffer@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@AAEXXZ

// FUNCTION: SHH 0x1025fb80 ?Reset@?$TArray@UTVariableDefinition@@@@QAEXXZ

// FUNCTION: SHH 0x1025fc60 ?Add@?$TArray@UTVariableDefinition@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1025fcf0 ?Erase@?$TArray@UTVariableDefinition@@@@QAEXPAUTVariableDefinition@@0@Z

// FUNCTION: SHH 0x102600d0 ?SetAllocLength@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXH@Z

// FUNCTION: SHH 0x10260280 ?Allocate@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@CAPAPAU?$TMap@_KUTVariableDefinition@@@@H@Z

// FUNCTION: SHH 0x102606e0 ??$Add@PBUTVariableDefinition@@@?$TArray@UTVariableDefinition@@@@QAEXPBUTVariableDefinition@@0@Z

// FUNCTION: SHH 0x10260800 ?Erase@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXPAPAU?$TMap@_KUTVariableDefinition@@@@0@Z




// FUNCTION: SHH 0x1025b5e0 ?Get@?$TMap@_KP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QBE_NAB_KAAP6AXABUTIDString@@HABUTVariableDefinition@@2@Z@Z

// FUNCTION: SHH 0x1025b6a0

// FUNCTION: SHH 0x1025b770 ?Get@?$TMap@_KUTIDString@@@@QBE_NAB_KAAUTIDString@@@Z

// FUNCTION: SHH 0x1025b830

// FUNCTION: SHH 0x1025bb70 ?Get@?$TMap@IPAU?$TMap@_KUTVariableDefinition@@@@@@QBE_NABIAAPAU?$TMap@_KUTVariableDefinition@@@@@Z

// FUNCTION: SHH 0x1025bc00


// FUNCTION: SHH 0x1025bcb0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTVariableDefinition@@@@H@Z
// FUNCTION: SHH 0x1025d4b0 ?Add@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEHABQ6AXABUTIDString@@HABUTVariableDefinition@@1@Z@Z
// FUNCTION: SHH 0x1025ef50 ??$UninitializedCopy@PAUTVariableDefinition@@PAU1@@opt@@YAXPAUTVariableDefinition@@00@Z
// FUNCTION: SHH 0x1025f010 ?At@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEAAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z
// FUNCTION: SHH 0x1025f100 ?At@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QBEABQ6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z
// FUNCTION: SHH 0x1025fe00 ??$Move@PAUTVariableDefinition@@PAU1@@opt@@YAXPAUTVariableDefinition@@00@Z
// FUNCTION: SHH 0x10260080 ?Allocate@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@CAPAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z
// FUNCTION: SHH 0x10260720 ?Erase@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z2@Z



// FUNCTION: SHH 0x102608e0 ??$Serialize@UTXMLVariableList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1025dcb0 ??$Res_DeserializeBinary@UTXMLVariableList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1025e1e0 ??$Res_DeserializeText@UTXMLVariableList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1025e710 ??$XML_SerializeBinary@UTXMLVariableList@@@TXMLDataLoader@@SA_NAAUTXMLVariableList@@ABUTFileName@@@Z

// FUNCTION: SHH 0x1025e900 ??$XML_SerializeText@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1025f670 ??$XML_DeserializeBinary@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLVariableList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1025f8c0 ??$XML_DeserializeText@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLVariableList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x1025f9f0 ??$XML_SerializeBinary@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLVariableList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x102602d0 ??$Serialize@UTXMLVariableList@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLVariableList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x102603f0 ??$XML_DeserializeText@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLVariableList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x102604e0 ??$SerializeMain@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTXMLVariableList@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10260a40 ??$Deserialize@UTXMLVariableList@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLVariableList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1025beb0 ??$XML_Deserialize@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x1025cc70 ??$XML_Serialize@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@PAX@Z
// FUNCTION: SHH 0x1025de50 ??$XML_DeserializeDelegate@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1025e3a0 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLVariableList@@@TXMLDataLoader@@SAXAAUTXMLVariableList@@ABUTFileName@@I@Z
