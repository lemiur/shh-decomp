#include "VariableSystem.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "StdFileName.h"

#include "XMLDataLoader.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

TVariableSystem* TVariableSystem::s_pVariableSystem;

#include "GObjects/GO.h"
#include "GObjects/ICharacter.h"
#include "AITools.h"

struct TScriptData_VarChange
{
	const TVariableDefinition* pOldVar;
	const TVariableDefinition* pNewVar;
};



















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









void TVariableSystem::CreateVariableMapFromXMLData(TXMLVariableList& xmlVarList) // FUNCTION: SHH 0x102579b0
{
	m_dVariableDefinitions.Clear();

	for (unsigned int i = 0; i < xmlVarList.m_dVariables.Length(); ++i)
	{
		TVariableDefinition& varDef = xmlVarList.m_dVariables[i];
		m_dVariableDefinitions.Add(varDef.m_name.ToUlong(), varDef);
	}
}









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









void TVariableSystem::RestoreVariableMapFromXMLData(TXMLVariableList& xmlVarList) // FUNCTION: SHH 0x10257ba0
{
	for (unsigned int i = 0; i < xmlVarList.m_dVariables.Length(); ++i)
	{
		TVariableDefinition& varDef = xmlVarList.m_dVariables.At(i);
		UpdateGlobalVariable(varDef);
	}
}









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








bool TVariableSystem::GetVariableDefinition(const TIDString& idString, TVariableDefinition& varDef) // FUNCTION: SHH 0x10257fb0
{
	if (m_dVariableDefinitions.Get(idString.ToUlong(), varDef))
		return true;

	return false;

}

















bool TVariableSystem::GetVariableDefinition(unsigned __int64 idString, TVariableDefinition& varDef) // FUNCTION: SHH 0x10258010
{
	if (m_dVariableDefinitions.Get(idString, varDef))
		return true;

	return false;

}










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





void TVariableSystem::CreateCharacterVariableMap(unsigned int hCharacter) // FUNCTION: SHH 0x102582f0
{
	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;
	bool bExists = m_dCharacterVariables.Get(hCharacter, pCharacterVars);
	ASSERTMSG(!bExists, "The character's variable map already exists.");

	pCharacterVars = new TMap<unsigned __int64, TVariableDefinition>;

	m_dCharacterVariables.Set(hCharacter, pCharacterVars);
}

void TVariableSystem::SetCharacterVariable(unsigned int hCharacter, const TVariableDefinition& varDef) // FUNCTION: SHH 0x10258430
{
	ASSERTMSG(varDef.IsValid(), "Invalid variable definition.");
	TMap<unsigned __int64, TVariableDefinition>* pCharacterVars = 0;
	bool bExists = m_dCharacterVariables.Get(hCharacter, pCharacterVars);
	ASSERTMSG(bExists, "The character's variable map doesn't exist.");

	pCharacterVars->Set(varDef.m_name.ToUlong(), varDef);
}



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























const TArray<TVariableDefinition>& TVariableSystem::GetDefinitionList() // FUNCTION: SHH 0x102589e0
{
	return m_dVariableDefinitions.EnumerateData();
}










bool TVariableSystem::SaveVariableDefinitions(const char* pFilename) // STUB: SHH 0x10258a00 // The XML-list constructor and serializer visibility change the unwind frame.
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













void TVariableSystem::RegisterVariableCallback(const TIDString& idString, void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)) // FUNCTION: SHH 0x10258b90
{
	m_dCallbacks.Set(idString.ToUlong(), pfnCallback);
}










void TVariableSystem::RegisterVariableScript(const TIDString& idString, const TIDString& scriptName) // FUNCTION: SHH 0x10258be0
{
	m_dScripts.Set(idString.ToUlong(), scriptName);
}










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























































void TVariableSystem::SaveVariablesForRelaunch(TString& SaveData) // STUB: SHH 0x10258c40
{
	char szId[256];
	const TArray<TVariableDefinition>& dVariables = GetInstance()->GetDefinitionList();
	for (int i = 0, Count = dVariables.Length(); i < Count; ++i)
	{
		const TVariableDefinition& varDef = dVariables.At(i);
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

// STUB: SHH 0x1025acf0 ??0TXMLVariableList@@QAE@XZ // The original caller or body that emits this symbol remains open.



// FUNCTION: SHH 0x1025b1e0 ?Get@?$TMap@_KUTVariableDefinition@@@@QBE_NAB_KAAUTVariableDefinition@@@Z
template bool TMap<unsigned __int64, TVariableDefinition>::Get(const unsigned __int64&, TVariableDefinition&) const;
// FUNCTION: SHH 0x1025b2a0 ?Set@?$TMap@_KUTVariableDefinition@@@@QAEXAB_KABUTVariableDefinition@@@Z
template void TMap<unsigned __int64, TVariableDefinition>::Set(const unsigned __int64&, const TVariableDefinition&);

// FUNCTION: SHH 0x1025b370 ??0?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAE@XZ
// FUNCTION: SHH 0x1025b3f0 ??1?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAE@XZ
// FUNCTION: SHH 0x1025b4e0 ?OnHeapSwitch@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEXXZ
// FUNCTION: SHH 0x1025b520 ?OnHeapReset@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEXXZ
// FUNCTION: SHH 0x1025d0d0 ??_G?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@UAEPAXI@Z
// FUNCTION: SHH 0x1025d150 ?Clear@?$TArray@_K@@QAEXXZ
// FUNCTION: SHH 0x1025f1f0 ?Expand@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@AAEXH@Z
// FUNCTION: SHH 0x1025f290 ?MoveToNewBuffer@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@AAEXXZ
// FUNCTION: SHH 0x1025fed0 ?SetAllocLength@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEXH@Z
template TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::TArray();
template TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::~TArray();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::OnHeapSwitch();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::OnHeapReset();
template void TArray<unsigned __int64>::Clear();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::Expand(int);
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::MoveToNewBuffer();
template void TArray<void (__cdecl*)(TIDString const&, int, TVariableDefinition const&, TVariableDefinition const&)>::SetAllocLength(int);

// FUNCTION: SHH 0x1025ad20 ??0?$TArray@UTVariableDefinition@@@@QAE@XZ
template TArray<TVariableDefinition>::TArray();
// FUNCTION: SHH 0x1025ada0 ??1?$TArray@UTVariableDefinition@@@@UAE@XZ
template TArray<TVariableDefinition>::~TArray();
// FUNCTION: SHH 0x1025aec0 ?OnHeapSwitch@?$TArray@UTVariableDefinition@@@@UAEXXZ
template void TArray<TVariableDefinition>::OnHeapSwitch();
// FUNCTION: SHH 0x1025af00 ?OnHeapReset@?$TArray@UTVariableDefinition@@@@UAEXXZ
template void TArray<TVariableDefinition>::OnHeapReset();
// FUNCTION: SHH 0x1025aff0 ?Add@?$TArray@UTVariableDefinition@@@@QAEHABUTVariableDefinition@@@Z
template int TArray<TVariableDefinition>::Add(TVariableDefinition const&);
// FUNCTION: SHH 0x1025b900 ??0?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAE@XZ
template TArray<TMap<unsigned __int64, TVariableDefinition>*>::TArray();
// FUNCTION: SHH 0x1025b980 ??1?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAE@XZ
template TArray<TMap<unsigned __int64, TVariableDefinition>*>::~TArray();
// FUNCTION: SHH 0x1025ba70 ?OnHeapSwitch@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAEXXZ
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::OnHeapSwitch();
// FUNCTION: SHH 0x1025bab0 ?OnHeapReset@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@UAEXXZ
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::OnHeapReset();
// FUNCTION: SHH 0x1025d1f0 ?Clear@?$TArray@UTVariableDefinition@@@@QAEXXZ
template void TArray<TVariableDefinition>::Clear();
// FUNCTION: SHH 0x1025d2a0 ?At@?$TArray@UTVariableDefinition@@@@QAEAAUTVariableDefinition@@H@Z
template TVariableDefinition& TArray<TVariableDefinition>::At(int);
// FUNCTION: SHH 0x1025d390 ?Expand@?$TArray@UTVariableDefinition@@@@AAEXH@Z
template void TArray<TVariableDefinition>::Expand(int);
// FUNCTION: SHH 0x1025d430 ?MoveToNewBuffer@?$TArray@UTVariableDefinition@@@@AAEXXZ
template void TArray<TVariableDefinition>::MoveToNewBuffer();
// FUNCTION: SHH 0x1025d610 ?Clear@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXXZ
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::Clear();
// FUNCTION: SHH 0x1025d690 ?Add@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEHABQAU?$TMap@_KUTVariableDefinition@@@@@Z
template int TArray<TMap<unsigned __int64, TVariableDefinition>*>::Add(TMap<unsigned __int64, TVariableDefinition>* const&);
// FUNCTION: SHH 0x1025d7f0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TVariableDefinition>(TXMLPropertyFormatter&, char const*, TArray<TVariableDefinition>&, int);
// FUNCTION: SHH 0x1025d9a0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TVariableDefinition>(TXMLPropertyFormatter&, char const*, TArray<TVariableDefinition>&, int);
// FUNCTION: SHH 0x1025dae0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariableDefinition@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TVariableDefinition>(TXMLPropertyFormatter&, char const*, TArray<TVariableDefinition>&, int);
// FUNCTION: SHH 0x1025eb80 ??4?$TArray@UTVariableDefinition@@@@QAEAAU0@ABU0@@Z
template TArray<TVariableDefinition>& TArray<TVariableDefinition>::operator=(TArray<TVariableDefinition> const&);
// FUNCTION: SHH 0x1025ec60 ?SetLength@?$TArray@UTVariableDefinition@@@@QAEXHABUTVariableDefinition@@@Z
template void TArray<TVariableDefinition>::SetLength(int, TVariableDefinition const&);
// FUNCTION: SHH 0x1025eda0 ?SetAllocLength@?$TArray@UTVariableDefinition@@@@QAEXH@Z
template void TArray<TVariableDefinition>::SetAllocLength(int);
// FUNCTION: SHH 0x1025ef00 ?Allocate@?$TArray@UTVariableDefinition@@@@CAPAUTVariableDefinition@@H@Z
template TVariableDefinition* TArray<TVariableDefinition>::Allocate(int);
// FUNCTION: SHH 0x1025f340 ?At@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEAAPAU?$TMap@_KUTVariableDefinition@@@@H@Z
template TMap<unsigned __int64, TVariableDefinition>*& TArray<TMap<unsigned __int64, TVariableDefinition>*>::At(int);
// FUNCTION: SHH 0x1025f430 ?At@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QBEABQAU?$TMap@_KUTVariableDefinition@@@@H@Z
template TMap<unsigned __int64, TVariableDefinition>* const& TArray<TMap<unsigned __int64, TVariableDefinition>*>::At(int)const ;
// FUNCTION: SHH 0x1025f520 ?Expand@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@AAEXH@Z
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::Expand(int);
// FUNCTION: SHH 0x1025f5c0 ?MoveToNewBuffer@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@AAEXXZ
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::MoveToNewBuffer();
// FUNCTION: SHH 0x1025fb80 ?Reset@?$TArray@UTVariableDefinition@@@@QAEXXZ
template void TArray<TVariableDefinition>::Reset();
// FUNCTION: SHH 0x1025fc60 ?Add@?$TArray@UTVariableDefinition@@@@QAEXABU1@@Z
template void TArray<TVariableDefinition>::Add(TArray<TVariableDefinition> const&);
// FUNCTION: SHH 0x1025fcf0 ?Erase@?$TArray@UTVariableDefinition@@@@QAEXPAUTVariableDefinition@@0@Z
template void TArray<TVariableDefinition>::Erase(TVariableDefinition*, TVariableDefinition*);
// FUNCTION: SHH 0x102600d0 ?SetAllocLength@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXH@Z
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::SetAllocLength(int);
// FUNCTION: SHH 0x10260280 ?Allocate@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@CAPAPAU?$TMap@_KUTVariableDefinition@@@@H@Z
template TMap<unsigned __int64, TVariableDefinition>** TArray<TMap<unsigned __int64, TVariableDefinition>*>::Allocate(int);
// FUNCTION: SHH 0x102606e0 ??$Add@PBUTVariableDefinition@@@?$TArray@UTVariableDefinition@@@@QAEXPBUTVariableDefinition@@0@Z
template void TArray<TVariableDefinition>::Add<TVariableDefinition const*>(TVariableDefinition const*, TVariableDefinition const*);
// FUNCTION: SHH 0x10260800 ?Erase@?$TArray@PAU?$TMap@_KUTVariableDefinition@@@@@@QAEXPAPAU?$TMap@_KUTVariableDefinition@@@@0@Z
template void TArray<TMap<unsigned __int64, TVariableDefinition>*>::Erase(TMap<unsigned __int64, TVariableDefinition>**, TMap<unsigned __int64, TVariableDefinition>**);



// FUNCTION: SHH 0x1025b5e0 ?Get@?$TMap@_KP6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QBE_NAB_KAAP6AXABUTIDString@@HABUTVariableDefinition@@2@Z@Z
template bool TMap<unsigned __int64, void (*)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)>::Get(const unsigned __int64&, void (*&)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)) const;
// FUNCTION: SHH 0x1025b6a0
template void TMap<unsigned __int64, void (*)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)>::Set(const unsigned __int64&, void (*const&)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&));
// FUNCTION: SHH 0x1025b770 ?Get@?$TMap@_KUTIDString@@@@QBE_NAB_KAAUTIDString@@@Z
template bool TMap<unsigned __int64, TIDString>::Get(const unsigned __int64&, TIDString&) const;
// FUNCTION: SHH 0x1025b830
template void TMap<unsigned __int64, TIDString>::Set(const unsigned __int64&, const TIDString&);
// FUNCTION: SHH 0x1025bb70 ?Get@?$TMap@IPAU?$TMap@_KUTVariableDefinition@@@@@@QBE_NABIAAPAU?$TMap@_KUTVariableDefinition@@@@@Z
template bool TMap<unsigned int, TMap<unsigned __int64, TVariableDefinition>*>::Get(const unsigned int&, TMap<unsigned __int64, TVariableDefinition>*&) const;
// FUNCTION: SHH 0x1025bc00
template void TMap<unsigned int, TMap<unsigned __int64, TVariableDefinition>*>::Set(const unsigned int&, TMap<unsigned __int64, TVariableDefinition>* const&);

// FUNCTION: SHH 0x1025bcb0 ??$XML_ElementList@UTVariableDefinition@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTVariableDefinition@@@@H@Z
// FUNCTION: SHH 0x1025d4b0 ?Add@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEHABQ6AXABUTIDString@@HABUTVariableDefinition@@1@Z@Z
// FUNCTION: SHH 0x1025ef50 ??$UninitializedCopy@PAUTVariableDefinition@@PAU1@@opt@@YAXPAUTVariableDefinition@@00@Z
// FUNCTION: SHH 0x1025f010 ?At@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEAAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z
// FUNCTION: SHH 0x1025f100 ?At@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QBEABQ6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z
// FUNCTION: SHH 0x1025fe00 ??$Move@PAUTVariableDefinition@@PAU1@@opt@@YAXPAUTVariableDefinition@@00@Z
// FUNCTION: SHH 0x10260080 ?Allocate@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@CAPAP6AXABUTIDString@@HABUTVariableDefinition@@1@ZH@Z
// FUNCTION: SHH 0x10260720 ?Erase@?$TArray@P6AXABUTIDString@@HABUTVariableDefinition@@1@Z@@QAEXPAP6AXABUTIDString@@HABUTVariableDefinition@@1@Z2@Z

template void (__cdecl* const& TArray<void (__cdecl*)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)>::At(int) const)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&);

// FUNCTION: SHH 0x102608e0 ??$Serialize@UTXMLVariableList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLVariableList@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TXMLVariableList>(TXMLPropertyFormatter&, const char*, TXMLVariableList&, TArchive&);
// FUNCTION: SHH 0x1025dcb0 ??$Res_DeserializeBinary@UTXMLVariableList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TXMLVariableList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1025e1e0 ??$Res_DeserializeText@UTXMLVariableList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TXMLVariableList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1025e710 ??$XML_SerializeBinary@UTXMLVariableList@@@TXMLDataLoader@@SA_NAAUTXMLVariableList@@ABUTFileName@@@Z
template bool TXMLDataLoader::XML_SerializeBinary<TXMLVariableList>(TXMLVariableList&, TFileName const&);
// FUNCTION: SHH 0x1025e900 ??$XML_SerializeText@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@PAX@Z
template bool TXMLDataLoader::XML_SerializeText<TXMLVariableList>(char const*, TXMLVariableList&, TFileName const&, void*);
// FUNCTION: SHH 0x1025f670 ??$XML_DeserializeBinary@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLVariableList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TXMLVariableList>(TXMLVariableList&, TArchive&);
// FUNCTION: SHH 0x1025f8c0 ??$XML_DeserializeText@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLVariableList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLVariableList>(char const*, TXMLVariableList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x1025f9f0 ??$XML_SerializeBinary@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLVariableList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TXMLVariableList>(TXMLVariableList&, TArchive&);
// FUNCTION: SHH 0x102602d0 ??$Serialize@UTXMLVariableList@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLVariableList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TXMLVariableList>(char const*, TXMLVariableList&, TArchive&);
// FUNCTION: SHH 0x102603f0 ??$XML_DeserializeText@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLVariableList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLVariableList>(char const*, TXMLVariableList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x102604e0 ??$SerializeMain@UTXMLVariableList@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTXMLVariableList@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::SerializeMain<TXMLVariableList>(char const*, TXMLVariableList&, TString const&, TFileName const&, TSaxParserInterface*);
// FUNCTION: SHH 0x10260a40 ??$Deserialize@UTXMLVariableList@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLVariableList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TXMLVariableList>(char const*, TXMLVariableList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1025beb0 ??$XML_Deserialize@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x1025cc70 ??$XML_Serialize@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@PAX@Z
// FUNCTION: SHH 0x1025de50 ??$XML_DeserializeDelegate@UTXMLVariableList@@@TXMLDataLoader@@SA_NPBDAAUTXMLVariableList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1025e3a0 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLVariableList@@@TXMLDataLoader@@SAXAAUTXMLVariableList@@ABUTFileName@@I@Z
