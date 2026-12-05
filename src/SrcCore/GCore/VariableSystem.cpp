#include "VariableSystem.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "StdFileName.h"

#include "XMLDataLoader.h"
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

	const TArray<TVariableDefinition>& dDefinitions = GetInstance()->GetDefinitionList();
	for (int i = 0, count = dDefinitions.Length(); i < count; ++i)
		variableList.m_dVariables.Add(dDefinitions.At(i));




	bool bSaved = TXMLDataLoader::XML_Serialize("VariableDefinitions", variableList, fileName, 0);

	return bSaved;
}













void TVariableSystem::RegisterVariableCallback(const TIDString& idString, void (*pfnCallback)(const TIDString&, int, const TVariableDefinition&, const TVariableDefinition&)) // FUNCTION: SHH 0x10258b90
{
	m_dCallbacks.Set(idString.ToUlong(), pfnCallback);
}










void TVariableSystem::RegisterVariableScript(const TIDString& idString, const TIDString& scriptName) // FUNCTION: SHH 0x10258be0
{
	m_dScripts.Set(idString.ToUlong(), scriptName);
}










// void IToA<unsigned __int64>(unsigned __int64 number, char* pOutputBuffer) // STUB: SHH 0x1025cd00 // The retail body remains to reconstruct.











































// void AToI<unsigned __int64>(const char* pInputBuffer, unsigned __int64& result) // STUB: SHH 0x1025ce20 // The retail body remains to reconstruct.























































// void TVariableSystem::SaveVariablesForRelaunch(TString& SaveData) // STUB: SHH 0x10258c40 // The retail body remains to reconstruct.










































































// void TVariableSystem::LoadVariablesFromRelaunch(const TString& SaveData) // STUB: SHH 0x102594d0 // The retail body remains to reconstruct.















































































































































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
#include "XMLDataLoader.hpp"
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
