#include "SHV_ObjectiveSystem.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "StdFileName.h"
#include "XMLDataLoader.h"
#include "TXMLPropertyFormatter.hpp"
#include "GO.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"

const char* g_ObjectiveStates[4] = { "Off", "On", "Complete", "Failed" }; // GLOBAL: SHH 0x118f8c64

TSilentHillObjectiveDatabase* ISilentHillObjectiveManager::m_pDatabase; // GLOBAL: SHH 0x11deb3d8


#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"















INSTANCE_IMPLEMENT(ISilentHillObjectiveTrigger, IEntity) // FUNCTION: SHH 0x10d7fbd0 // FUNCTION: SHH 0x10d7fbe0 // FUNCTION: SHH 0x10d7fbf0 // FUNCTION: SHH 0x10d7fc00 // FUNCTION: SHH 0x10d7fc10


ISilentHillObjectiveTrigger::ISilentHillObjectiveTrigger() : m_eObjectiveState(ObjectiveState_Off), m_bShowUIElement(true) // FUNCTION: SHH 0x10d7fc50
{

}

void ISilentHillObjectiveTrigger::Prop_Serialize() // FUNCTION: SHH 0x10d7fcd0
{
	Parent::Prop_Serialize();

	if (TGO::RunningEditor())
	{
		TArray<TIDString> dObjectiveNameList;
		ISilentHillObjectiveManager::SlayEd_GetObjectiveNameList(dObjectiveNameList);

		GetClassScriptDef()->Prop_AddDrpIDStr("Entry", m_entryName, 0, dObjectiveNameList);
	}
	else
	{
		GetClassScriptDef()->Prop_AddIDStr("Entry", m_entryName, 0);
	}

	GetClassScriptDef()->Prop_AddDrp("New State", reinterpret_cast<unsigned int&>(m_eObjectiveState), 0, g_ObjectiveStates, 4);
	GetClassScriptDef()->Prop_AddBool("Show UI Element", m_bShowUIElement, 0)->SetHelpText("Should the UI Animation play when this object is triggered, to let the player know his objectives have been updated.");
}

void ISilentHillObjectiveTrigger::Trigger() // FUNCTION: SHH 0x10d7fe00
{
	if (m_bShowUIElement)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->ObjectiveIcon_Activate();

	static_cast<ISilentHillObjectiveManager*>(ISilentHillObjectiveManager::GetSingleton())->GetDatabase()->SetObjectiveState(m_entryName, m_eObjectiveState);
}





TSilentHillObjective::TSilentHillObjective() : m_eObjectiveState(ObjectiveState_Off) // FUNCTION: SHH 0x10d7fe70
{

}


TSilentHillObjective::TSilentHillObjective(const TIDString& entryName, const TIDString& textTag) : m_eObjectiveState(ObjectiveState_Off) // FUNCTION: SHH 0x10d7fee0
{
	m_entryName = entryName;
	m_textTag = textTag;
}

void TSilentHillObjective::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d7ff70 // Stack reservation and this offset differ: retail has 8 more bytes and a zeroed dword (open, as TAssetTree::TFileDirPair::XML_Serialize).
{
	f.XML_Attr("Name", m_entryName);
	f.XML_Attr("TextTag", m_textTag);
}

bool TSilentHillObjective::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d7ffb0
{
	aArchive << reinterpret_cast<int&>(m_eObjectiveState);
	return aArchive.errorMessage == 0;
}




TSilentHillObjectiveDatabase::TSilentHillObjectiveDatabase() // FUNCTION: SHH 0x10d7ffe0
{

}

void TSilentHillObjectiveDatabase::SetObjectiveState(TIDString entryName, EObjectiveState eState) // FUNCTION: SHH 0x10d80010
{
	for (int i = 0; i < m_dObjectiveList.Length(); i++)
	{
		if (m_dObjectiveList[i].GetEntryName() == entryName)
		{
			m_dObjectiveList[i].SetObjectiveState(eState);
		}
	}
}

EObjectiveState TSilentHillObjectiveDatabase::GetObjectiveState(TIDString entryName) const // FUNCTION: SHH 0x10d80150
{
	for (int i = 0; i < m_dObjectiveList.Length(); i++)
	{
		if (m_dObjectiveList[i].GetEntryName() == entryName)
		{
			return m_dObjectiveList[i].GetObjectiveState();
		}
	}

	return ObjectiveState_Off;
}

void TSilentHillObjectiveDatabase::GetObjectiveList(TArray<TSilentHillObjective>& dObjectiveList) // FUNCTION: SHH 0x10d802a0
{
	dObjectiveList = m_dObjectiveList; }


void TSilentHillObjectiveDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d802c0
{
	f.XML_ElementList<TSilentHillObjective>("Entry", m_dObjectiveList, 0x7fffffff); }


bool TSilentHillObjectiveDatabase::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d80300
{
	for (int i = 0; i < m_dObjectiveList.Length(); i++)
	{
		m_dObjectiveList[i].SerializePersistentData(aArchive);
	}

	return aArchive.errorMessage == 0;
}

void TSilentHillObjectiveDatabase::SlayEd_GetObjectiveNameList(TArray<TIDString>& dObjectiveNameList) // FUNCTION: SHH 0x10d80360
{
	for (int i = 0; i < m_dObjectiveList.Length(); i++)
	{
		dObjectiveNameList.Add(m_dObjectiveList[i].GetEntryName());
	}
}

void TSilentHillObjectiveDatabase::Reset() // FUNCTION: SHH 0x10d80400
{
	for (int i = 0; i < m_dObjectiveList.Length(); i++)
	{
		m_dObjectiveList[i].SetObjectiveState(ObjectiveState_Off);
	}
}




INSTANCE_IMPLEMENT(ISilentHillObjectiveManager, IEntity) // FUNCTION: SHH 0x10d80450 // FUNCTION: SHH 0x10d80460 // FUNCTION: SHH 0x10d80470 // FUNCTION: SHH 0x10d80480 // FUNCTION: SHH 0x10d80490



ISilentHillObjectiveManager::ISilentHillObjectiveManager() // FUNCTION: SHH 0x10d804d0
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}

bool ISilentHillObjectiveManager::Init() // FUNCTION: SHH 0x10d80510
{
	if (!Parent::Init())
		return false;

	if (!m_pDatabase)
		LoadXMLFile();

	return true;
}

void ISilentHillObjectiveManager::ResetDatabase() // FUNCTION: SHH 0x10d80540
{
	if (m_pDatabase) m_pDatabase->Reset();
}


bool ISilentHillObjectiveManager::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d80560
{
	if (!m_pDatabase)
		LoadXMLFile();

	return m_pDatabase->SerializePersistentData(aArchive);
}

void ISilentHillObjectiveManager::SlayEd_GetObjectiveNameList(TArray<TIDString>& dObjectiveNameList) // FUNCTION: SHH 0x10d80590
{
	if (TGO::RunningEditor() && !m_pDatabase)
		LoadXMLFile();

	if (m_pDatabase)
		m_pDatabase->SlayEd_GetObjectiveNameList(dObjectiveNameList);
}

void ISilentHillObjectiveManager::PreCache() // FUNCTION: SHH 0x10d805d0
{


	TFileName objectiveXMLFile("ObjectiveDatabase.xml", LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(objectiveXMLFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(objectiveXMLFile, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(objectiveXMLFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(objectiveXMLFile, RESOURCETYPE_XML, 0);
	}
}

void ISilentHillObjectiveManager::Object_Remove() // FUNCTION: SHH 0x10d806b0
{
	delete m_pDatabase;
	m_pDatabase = 0;
}

void ISilentHillObjectiveManager::LoadXMLFile() // FUNCTION: SHH 0x10d80710
{
	if (m_pDatabase)
	{
		delete m_pDatabase;
		m_pDatabase = 0;
	}

	m_pDatabase = new TSilentHillObjectiveDatabase;

	TFileName xmlfile(TString("gameinfo\\%s", "ObjectiveDatabase.xml"), LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize(TSilentHillObjectiveDatabase::XML_GetName(), *m_pDatabase, xmlfile, true))
	{
		Warning(WARNING_Programming, TString("Objective Database %s did not deserialize correctly", "ObjectiveDatabase.xml"));
		delete m_pDatabase;
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10d80f50 ??_GISilentHillObjectiveTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10d81180 ??_GISilentHillObjectiveManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10d824f0 ??_G?$TArray@UTSilentHillObjective@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d83ba0 ??1TSilentHillObjective@@QAE@XZ
// FUNCTION: SHH 0x10d84fb0 ??_G?$TScriptDefTemplate@UISilentHillObjectiveTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d85350 ??_G?$TScriptDefTemplate@UISilentHillObjectiveManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d811c0 ??0?$TArray@UTSilentHillObjective@@@@QAE@XZ
template TArray<TSilentHillObjective>::TArray();
// FUNCTION: SHH 0x10d81240 ??1?$TArray@UTSilentHillObjective@@@@UAE@XZ
template TArray<TSilentHillObjective>::~TArray();
// FUNCTION: SHH 0x10d81340 ??4?$TArray@UTSilentHillObjective@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillObjective>& TArray<TSilentHillObjective>::operator=(TArray<TSilentHillObjective> const&);
// FUNCTION: SHH 0x10d81420 ?OnHeapSwitch@?$TArray@UTSilentHillObjective@@@@UAEXXZ
template void TArray<TSilentHillObjective>::OnHeapSwitch();
// FUNCTION: SHH 0x10d81460 ?OnHeapReset@?$TArray@UTSilentHillObjective@@@@UAEXXZ
template void TArray<TSilentHillObjective>::OnHeapReset();
// FUNCTION: SHH 0x10d82530 ?Reset@?$TArray@UTSilentHillObjective@@@@QAEXXZ
template void TArray<TSilentHillObjective>::Reset();
// FUNCTION: SHH 0x10d825f0 ?At@?$TArray@UTSilentHillObjective@@@@QAEAAUTSilentHillObjective@@H@Z
template TSilentHillObjective& TArray<TSilentHillObjective>::At(int);
// FUNCTION: SHH 0x10d826e0 ?At@?$TArray@UTSilentHillObjective@@@@QBEABUTSilentHillObjective@@H@Z
template TSilentHillObjective const& TArray<TSilentHillObjective>::At(int)const ;
// FUNCTION: SHH 0x10d827d0 ?Add@?$TArray@UTSilentHillObjective@@@@QAEXABU1@@Z
template void TArray<TSilentHillObjective>::Add(TArray<TSilentHillObjective> const&);
// FUNCTION: SHH 0x10d82860 ?Add@?$TArray@UTSilentHillObjective@@@@QAEHABUTSilentHillObjective@@@Z
template int TArray<TSilentHillObjective>::Add(TSilentHillObjective const&);
// FUNCTION: SHH 0x10d82ae0 ?Erase@?$TArray@UTSilentHillObjective@@@@QAEXPAUTSilentHillObjective@@0@Z
template void TArray<TSilentHillObjective>::Erase(TSilentHillObjective*, TSilentHillObjective*);
// FUNCTION: SHH 0x10d82bf0 ??$Destroy@PAUTSilentHillObjective@@@opt@@YAXPAUTSilentHillObjective@@0@Z
template void opt::Destroy<TSilentHillObjective*>(TSilentHillObjective*, TSilentHillObjective*);
// FUNCTION: SHH 0x10d82ca0 ??$XML_ElementList@UTSilentHillObjective@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillObjective@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillObjective>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillObjective>&, int);
// FUNCTION: SHH 0x10d82e40 ??$XML_ElementList@UTSilentHillObjective@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillObjective@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillObjective>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillObjective>&, int);
// FUNCTION: SHH 0x10d82f70 ??$XML_ElementList@UTSilentHillObjective@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillObjective@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillObjective>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillObjective>&, int);
// FUNCTION: SHH 0x10d83c10 ?SetLength@?$TArray@UTSilentHillObjective@@@@QAEXHABUTSilentHillObjective@@@Z
template void TArray<TSilentHillObjective>::SetLength(int, TSilentHillObjective const&);
// FUNCTION: SHH 0x10d83d70 ?Expand@?$TArray@UTSilentHillObjective@@@@AAEXH@Z
template void TArray<TSilentHillObjective>::Expand(int);
// FUNCTION: SHH 0x10d83e10 ?MoveToNewBuffer@?$TArray@UTSilentHillObjective@@@@AAEXXZ
template void TArray<TSilentHillObjective>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d83e90 ??$Add@PBUTSilentHillObjective@@@?$TArray@UTSilentHillObjective@@@@QAEXPBUTSilentHillObjective@@0@Z
template void TArray<TSilentHillObjective>::Add<TSilentHillObjective const*>(TSilentHillObjective const*, TSilentHillObjective const*);
// FUNCTION: SHH 0x10d84350 ?SetAllocLength@?$TArray@UTSilentHillObjective@@@@QAEXH@Z
template void TArray<TSilentHillObjective>::SetAllocLength(int);
// FUNCTION: SHH 0x10d844c0 ?Allocate@?$TArray@UTSilentHillObjective@@@@CAPAUTSilentHillObjective@@H@Z
template TSilentHillObjective* TArray<TSilentHillObjective>::Allocate(int);
// FUNCTION: SHH 0x10d84c60 ?CreateInstance@?$TScriptDefTemplate@UISilentHillObjectiveTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillObjectiveTrigger>::CreateInstance();
// FUNCTION: SHH 0x10d84de0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillObjectiveTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillObjectiveTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10d84e10 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillObjectiveTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillObjectiveTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d85000 ?CreateInstance@?$TScriptDefTemplate@UISilentHillObjectiveManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillObjectiveManager>::CreateInstance();
// FUNCTION: SHH 0x10d85180 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillObjectiveManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillObjectiveManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d851b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillObjectiveManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillObjectiveManager>::CreateDefaultInstance();

// FUNCTION: SHH 0x10d847f0 ??$Serialize@UTSilentHillObjectiveDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillObjectiveDatabase@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TSilentHillObjectiveDatabase>(TXMLPropertyFormatter&, char const*, TSilentHillObjectiveDatabase&, TArchive&);

// Template instances and helpers emitted by this object:
// FUNCTION: SHH 0x10d84510 ??$UninitializedCopy@PAUTSilentHillObjective@@PAU1@@opt@@YAXPAUTSilentHillObjective@@00@Z
// FUNCTION: SHH 0x10d84b30 ??$MoveOpt@PAUTSilentHillObjective@@PAU1@@detail@opt@@YAXPAUTSilentHillObjective@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10d81530 ??$XML_ElementList@UTSilentHillObjective@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillObjective@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TSilentHillObjective>(char const*, TArray<TSilentHillObjective>&, int);
// FUNCTION: SHH 0x10d83140 ??$Res_DeserializeBinary@UTSilentHillObjectiveDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TSilentHillObjectiveDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d83670 ??$Res_DeserializeText@UTSilentHillObjectiveDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TSilentHillObjectiveDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d83ed0 ??$XML_DeserializeBinary@UTSilentHillObjectiveDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillObjectiveDatabase@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSilentHillObjectiveDatabase>(TSilentHillObjectiveDatabase&, TArchive&);
// FUNCTION: SHH 0x10d84120 ??$XML_DeserializeText@UTSilentHillObjectiveDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillObjectiveDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillObjectiveDatabase>(char const*, TSilentHillObjectiveDatabase&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10d84250 ??$XML_SerializeBinary@UTSilentHillObjectiveDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillObjectiveDatabase@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSilentHillObjectiveDatabase>(TSilentHillObjectiveDatabase&, TArchive&);
// FUNCTION: SHH 0x10d845f0 ??$Serialize@UTSilentHillObjectiveDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillObjectiveDatabase@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TSilentHillObjectiveDatabase>(char const*, TSilentHillObjectiveDatabase&, TArchive&);
// FUNCTION: SHH 0x10d84700 ??$XML_DeserializeText@UTSilentHillObjectiveDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillObjectiveDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillObjectiveDatabase>(char const*, TSilentHillObjectiveDatabase&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10d84950 ??$Deserialize@UTSilentHillObjectiveDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillObjectiveDatabase@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TSilentHillObjectiveDatabase>(char const*, TSilentHillObjectiveDatabase&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10d81730 ??$XML_Deserialize@UTSilentHillObjectiveDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillObjectiveDatabase@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10d832e0 ??$XML_DeserializeDelegate@UTSilentHillObjectiveDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillObjectiveDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10d83830 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillObjectiveDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillObjectiveDatabase@@ABUTFileName@@I@Z
