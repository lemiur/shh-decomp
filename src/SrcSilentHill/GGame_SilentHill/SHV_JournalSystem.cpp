#include "SHV_JournalSystem.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "StdFileName.h"
#include "XMLDataLoader.h"
#include "TXMLPropertyFormatter.hpp"
#include "GO.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"

const char* g_JournalStates[2] = { "Locked", "Unlocked" }; // GLOBAL: SHH 0x118f8ab4

const char* g_JournalTypes[5] = { "Clue", "Note", "Combat", "Photo", "Drawing" }; // GLOBAL: SHH 0x118f8abc

TSilentHillJournalDatabase* ISilentHillJournalManager::m_pDatabase; // GLOBAL: SHH 0x11dea428


#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
// include: c:\slayer\PC\Slayer\StdOs






















INSTANCE_IMPLEMENT(ISilentHillJournalTrigger, IEntity) // FUNCTION: SHH 0x10d6f520 // FUNCTION: SHH 0x10d6f530 // FUNCTION: SHH 0x10d6f540 // FUNCTION: SHH 0x10d6f550 // FUNCTION: SHH 0x10d6f560


ISilentHillJournalTrigger::ISilentHillJournalTrigger() : m_eJournalEntryState(JournalEntryState_Locked), m_bShowUIElement(true) // FUNCTION: SHH 0x10d6f5a0
{

}

void ISilentHillJournalTrigger::Prop_Serialize() // FUNCTION: SHH 0x10d6f620
{
	Parent::Prop_Serialize();

	if (TGO::RunningEditor())
	{
		TArray<TIDString> dJournalEntryNameList;
		ISilentHillJournalManager::SlayEd_GetJournalEntryNameList(dJournalEntryNameList);

		GetClassScriptDef()->Prop_AddDrpIDStr("Entry", m_entryName, 0, dJournalEntryNameList);
	}
	else
	{
		GetClassScriptDef()->Prop_AddIDStr("Entry", m_entryName, 0);
	}

	GetClassScriptDef()->Prop_AddDrp("New State", reinterpret_cast<unsigned int&>(m_eJournalEntryState), 0, g_JournalStates, 2);
	GetClassScriptDef()->Prop_AddBool("Show UI Element", m_bShowUIElement, 0)->SetHelpText("Should the UI Animation play when this object is triggered, to let the player know his journal has been updated.");
}

void ISilentHillJournalTrigger::Trigger() // FUNCTION: SHH 0x10d6f750
{
	if (m_bShowUIElement)
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->JournalIcon_Activate();

	static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->GetDatabase()->SetJournalEntryState(m_entryName, m_eJournalEntryState);

}





TSilentHillJournalEntry::TSilentHillJournalEntry() : m_eJournalEntryState(JournalEntryState_Locked), m_eJournalEntryType(JournalEntryType_Note) // FUNCTION: SHH 0x10d6f7c0
{

}

void TSilentHillJournalEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6f830 // Stack reservation differs: ours sub esp 0x64, retail sub esp 0x50 (open, as the objective XML_Serialize).
{
	f.XML_Attr("Name", m_entryName);
	f.XML_Attr("TextTag", m_textTag);
	f.XML_EnumAttr("Type", reinterpret_cast<int&>(m_eJournalEntryType), g_JournalTypes);
}

bool TSilentHillJournalEntry::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d6f880
{
	aArchive << reinterpret_cast<int&>(m_eJournalEntryState);
	return aArchive.errorMessage == 0;
}




TSilentHillJournalDatabase::TSilentHillJournalDatabase() // FUNCTION: SHH 0x10d6f8b0
{

}

void TSilentHillJournalDatabase::SetJournalEntryState(TIDString entryName, EJournalEntryState eState) // FUNCTION: SHH 0x10d6f8e0
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetEntryName() == entryName)
		{
			m_dEntries[i].SetJournalEntryState(eState);

			TriggerJournalAchievements(&m_dEntries[i], eState);
		}
	}
}

EJournalEntryState TSilentHillJournalDatabase::GetJournalEntryState(TIDString entryName) const // FUNCTION: SHH 0x10d6fa30
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetEntryName() == entryName)
		{
			return m_dEntries[i].GetJournalEntryState();
		}
	}

	return JournalEntryState_Locked;
}

int TSilentHillJournalDatabase::GetJournalEntryTypeCount(EJournalEntryType eType, int& nUnlocked) // FUNCTION: SHH 0x10d6fb80
{
	int nCount = 0;
	nUnlocked = 0;
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetJournalEntryType() == eType)
		{
			nCount++;
			if (m_dEntries[i].GetJournalEntryState() == JournalEntryState_Unlocked)
			{
				nUnlocked++;
			}
		}
	}
	return nCount;
}

void TSilentHillJournalDatabase::GetJournalEntryList(TArray<TSilentHillJournalEntry>& dJournalEntryList) // FUNCTION: SHH 0x10d6fc30
{
	dJournalEntryList = m_dEntries; }


void TSilentHillJournalDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d6fc50
{
	f.XML_ElementList<TSilentHillJournalEntry>("Entry", m_dEntries, 0x7fffffff); }


bool TSilentHillJournalDatabase::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d6fc90
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SerializePersistentData(aArchive);
	}

	return aArchive.errorMessage == 0;
}

void TSilentHillJournalDatabase::SlayEd_GetJournalEntryNameList(TArray<TIDString>& dJournalEntryNameList) // FUNCTION: SHH 0x10d6fcf0
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		dJournalEntryNameList.Add(m_dEntries[i].GetEntryName());
	}
}

void TSilentHillJournalDatabase::Reset() // FUNCTION: SHH 0x10d6fd90
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SetJournalEntryState(JournalEntryState_Locked);
	}
}




INSTANCE_IMPLEMENT(ISilentHillJournalManager, IEntity) // FUNCTION: SHH 0x10d6fde0 // FUNCTION: SHH 0x10d6fdf0 // FUNCTION: SHH 0x10d6fe00 // FUNCTION: SHH 0x10d6fe10 // FUNCTION: SHH 0x10d6fe20




ISilentHillJournalManager::ISilentHillJournalManager() : m_bInitialized(false) // FUNCTION: SHH 0x10d6fe60
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}

void ISilentHillJournalManager::PreCache() // FUNCTION: SHH 0x10d6fea0
{


	TFileName journalXMLFile("JournalDatabase.xml", LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(journalXMLFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(journalXMLFile, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(journalXMLFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(journalXMLFile, RESOURCETYPE_XML, 0);
	}
}

bool ISilentHillJournalManager::Init() // FUNCTION: SHH 0x10d6ff80
{
	if (!Parent::Init())
		return false;

	if (m_bInitialized)
		return true;

	LoadXMLFile();
	m_bInitialized = true;

	return true;
}


void ISilentHillJournalManager::ResetDatabase() // FUNCTION: SHH 0x10d6ffd0
{
	if (m_pDatabase) m_pDatabase->Reset();
}


bool ISilentHillJournalManager::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d6fff0
{
	if (!m_pDatabase)
		LoadXMLFile();

	return m_pDatabase->SerializePersistentData(aArchive);
}

void ISilentHillJournalManager::SlayEd_GetJournalEntryNameList(TArray<TIDString>& dJournalEntryNameList) // FUNCTION: SHH 0x10d70020
{
	if (TGO::RunningEditor() && !m_pDatabase)
		LoadXMLFile();

	if (m_pDatabase)
		m_pDatabase->SlayEd_GetJournalEntryNameList(dJournalEntryNameList);
}

void ISilentHillJournalManager::Object_Remove() // FUNCTION: SHH 0x10d70060
{
	delete m_pDatabase;
	m_pDatabase = 0;
}

void ISilentHillJournalManager::LoadXMLFile() // FUNCTION: SHH 0x10d700c0
{
	if (m_pDatabase)
	{
		delete m_pDatabase;
		m_pDatabase = 0;
	}

	m_pDatabase = new TSilentHillJournalDatabase;

	TFileName xmlfile(TString("gameinfo\\%s", "JournalDatabase.xml"), LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize(TSilentHillJournalDatabase::XML_GetName(), *m_pDatabase, xmlfile, true))
	{
		Warning(WARNING_Programming, TString("Journal Database %s did not deserialize correctly", "JournalDatabase.xml"));
		delete m_pDatabase;
	}
}




INSTANCE_IMPLEMENT(ISilentHillTriggerJournalScreen, IEntity) // FUNCTION: SHH 0x10d70310 // FUNCTION: SHH 0x10d70320 // FUNCTION: SHH 0x10d70330 // FUNCTION: SHH 0x10d70340 // FUNCTION: SHH 0x10d70350

ISilentHillTriggerJournalScreen::ISilentHillTriggerJournalScreen() // FUNCTION: SHH 0x10d70390
{

}

void ISilentHillTriggerJournalScreen::Trigger() // FUNCTION: SHH 0x10d703b0
{
	IObject::Trigger();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->JournalScreen_Activate();
}






void TriggerJournalAchievements(TSilentHillJournalEntry* pEntry, EJournalEntryState eState) // FUNCTION: SHH 0x10d703e0
{
	if (pEntry->GetJournalEntryType() == JournalEntryType_Photo && eState == JournalEntryState_Unlocked)
	{
		int nUnlockedPhotos;
		int nTotalPhotos = static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->GetDatabase()->GetJournalEntryTypeCount(JournalEntryType_Photo, nUnlockedPhotos);

		if (nUnlockedPhotos == nTotalPhotos)
			Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RegisterAchievement(17);

		if (nUnlockedPhotos == 1)
			Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RegisterAchievement(16);
	}


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10d70af0 ??_GISilentHillJournalTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10d70d20 ??_GISilentHillJournalManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10d70e80 ??_GISilentHillTriggerJournalScreen@@UAEPAXI@Z
// FUNCTION: SHH 0x10d721f0 ??_G?$TArray@UTSilentHillJournalEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d738b0 ??1TSilentHillJournalEntry@@QAE@XZ
// FUNCTION: SHH 0x10d73920 ??4TSilentHillJournalEntry@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d74d50 ??_G?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d750f0 ??_G?$TScriptDefTemplate@UISilentHillJournalManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d75490 ??_G?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d70ec0 ??0?$TArray@UTSilentHillJournalEntry@@@@QAE@XZ
template TArray<TSilentHillJournalEntry>::TArray();
// FUNCTION: SHH 0x10d70f40 ??1?$TArray@UTSilentHillJournalEntry@@@@UAE@XZ
template TArray<TSilentHillJournalEntry>::~TArray();
// FUNCTION: SHH 0x10d71040 ??4?$TArray@UTSilentHillJournalEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillJournalEntry>& TArray<TSilentHillJournalEntry>::operator=(TArray<TSilentHillJournalEntry> const&);
// FUNCTION: SHH 0x10d71120 ?OnHeapSwitch@?$TArray@UTSilentHillJournalEntry@@@@UAEXXZ
template void TArray<TSilentHillJournalEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10d71160 ?OnHeapReset@?$TArray@UTSilentHillJournalEntry@@@@UAEXXZ
template void TArray<TSilentHillJournalEntry>::OnHeapReset();
// FUNCTION: SHH 0x10d72230 ?Reset@?$TArray@UTSilentHillJournalEntry@@@@QAEXXZ
template void TArray<TSilentHillJournalEntry>::Reset();
// FUNCTION: SHH 0x10d722f0 ?At@?$TArray@UTSilentHillJournalEntry@@@@QAEAAUTSilentHillJournalEntry@@H@Z
template TSilentHillJournalEntry& TArray<TSilentHillJournalEntry>::At(int);
// FUNCTION: SHH 0x10d723e0 ?At@?$TArray@UTSilentHillJournalEntry@@@@QBEABUTSilentHillJournalEntry@@H@Z
template TSilentHillJournalEntry const& TArray<TSilentHillJournalEntry>::At(int)const ;
// FUNCTION: SHH 0x10d724d0 ?Add@?$TArray@UTSilentHillJournalEntry@@@@QAEXABU1@@Z
template void TArray<TSilentHillJournalEntry>::Add(TArray<TSilentHillJournalEntry> const&);
// FUNCTION: SHH 0x10d72560 ?Add@?$TArray@UTSilentHillJournalEntry@@@@QAEHABUTSilentHillJournalEntry@@@Z
template int TArray<TSilentHillJournalEntry>::Add(TSilentHillJournalEntry const&);
// FUNCTION: SHH 0x10d72810 ?Erase@?$TArray@UTSilentHillJournalEntry@@@@QAEXPAUTSilentHillJournalEntry@@0@Z
template void TArray<TSilentHillJournalEntry>::Erase(TSilentHillJournalEntry*, TSilentHillJournalEntry*);
// FUNCTION: SHH 0x10d72900 ??$Destroy@PAUTSilentHillJournalEntry@@@opt@@YAXPAUTSilentHillJournalEntry@@0@Z
template void opt::Destroy<TSilentHillJournalEntry*>(TSilentHillJournalEntry*, TSilentHillJournalEntry*);
// FUNCTION: SHH 0x10d729b0 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillJournalEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillJournalEntry>&, int);
// FUNCTION: SHH 0x10d72b50 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillJournalEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillJournalEntry>&, int);
// FUNCTION: SHH 0x10d72c80 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillJournalEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillJournalEntry>&, int);
// FUNCTION: SHH 0x10d73980 ?SetLength@?$TArray@UTSilentHillJournalEntry@@@@QAEXHABUTSilentHillJournalEntry@@@Z
template void TArray<TSilentHillJournalEntry>::SetLength(int, TSilentHillJournalEntry const&);
// FUNCTION: SHH 0x10d73af0 ?Expand@?$TArray@UTSilentHillJournalEntry@@@@AAEXH@Z
template void TArray<TSilentHillJournalEntry>::Expand(int);
// FUNCTION: SHH 0x10d73b90 ?MoveToNewBuffer@?$TArray@UTSilentHillJournalEntry@@@@AAEXXZ
template void TArray<TSilentHillJournalEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d73c10 ??$Add@PBUTSilentHillJournalEntry@@@?$TArray@UTSilentHillJournalEntry@@@@QAEXPBUTSilentHillJournalEntry@@0@Z
template void TArray<TSilentHillJournalEntry>::Add<TSilentHillJournalEntry const*>(TSilentHillJournalEntry const*, TSilentHillJournalEntry const*);
// FUNCTION: SHH 0x10d740d0 ?SetAllocLength@?$TArray@UTSilentHillJournalEntry@@@@QAEXH@Z
template void TArray<TSilentHillJournalEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10d74240 ?Allocate@?$TArray@UTSilentHillJournalEntry@@@@CAPAUTSilentHillJournalEntry@@H@Z
template TSilentHillJournalEntry* TArray<TSilentHillJournalEntry>::Allocate(int);
// FUNCTION: SHH 0x10d74a00 ?CreateInstance@?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillJournalTrigger>::CreateInstance();
// FUNCTION: SHH 0x10d74b80 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillJournalTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10d74bb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillJournalTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillJournalTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d74da0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillJournalManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillJournalManager>::CreateInstance();
// FUNCTION: SHH 0x10d74f20 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillJournalManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillJournalManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d74f50 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillJournalManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillJournalManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d75140 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillTriggerJournalScreen>::CreateInstance();
// FUNCTION: SHH 0x10d752c0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillTriggerJournalScreen>::GetTypeInfo();
// FUNCTION: SHH 0x10d752f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTriggerJournalScreen@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillTriggerJournalScreen>::CreateDefaultInstance();

// FUNCTION: SHH 0x10d74580 ??$Serialize@UTSilentHillJournalDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TSilentHillJournalDatabase>(TXMLPropertyFormatter&, char const*, TSilentHillJournalDatabase&, TArchive&);
// FUNCTION: SHH 0x10d74290 ??$UninitializedCopy@PAUTSilentHillJournalEntry@@PAU1@@opt@@YAXPAUTSilentHillJournalEntry@@00@Z
// FUNCTION: SHH 0x10d748c0 ??$MoveOpt@PAUTSilentHillJournalEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillJournalEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10d71230 ??$XML_ElementList@UTSilentHillJournalEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillJournalEntry@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TSilentHillJournalEntry>(char const*, TArray<TSilentHillJournalEntry>&, int);
// FUNCTION: SHH 0x10d72e50 ??$Res_DeserializeBinary@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TSilentHillJournalDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d73380 ??$Res_DeserializeText@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TSilentHillJournalDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10d73c50 ??$XML_DeserializeBinary@UTSilentHillJournalDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSilentHillJournalDatabase>(TSilentHillJournalDatabase&, TArchive&);
// FUNCTION: SHH 0x10d73ea0 ??$XML_DeserializeText@UTSilentHillJournalDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillJournalDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillJournalDatabase>(char const*, TSilentHillJournalDatabase&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10d73fd0 ??$XML_SerializeBinary@UTSilentHillJournalDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSilentHillJournalDatabase>(TSilentHillJournalDatabase&, TArchive&);
// FUNCTION: SHH 0x10d74380 ??$Serialize@UTSilentHillJournalDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillJournalDatabase@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TSilentHillJournalDatabase>(char const*, TSilentHillJournalDatabase&, TArchive&);
// FUNCTION: SHH 0x10d74490 ??$XML_DeserializeText@UTSilentHillJournalDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillJournalDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillJournalDatabase>(char const*, TSilentHillJournalDatabase&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10d746e0 ??$Deserialize@UTSilentHillJournalDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillJournalDatabase@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TSilentHillJournalDatabase>(char const*, TSilentHillJournalDatabase&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10d71430 ??$XML_Deserialize@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillJournalDatabase@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10d72ff0 ??$XML_DeserializeDelegate@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillJournalDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10d73540 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillJournalDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillJournalDatabase@@ABUTFileName@@I@Z
