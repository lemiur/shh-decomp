#include "SHV_AchievementSystem.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
// include: c:\slayer\PC\Slayer\StdOs
// GLOBAL: SHH 0x11dec370
TSilentHillAchievementsDatabase* ISilentHillAchievement::m_pDatabase = 0;










INSTANCE_IMPLEMENT(ISilentHillAchievement, IEntity) // FUNCTION: SHH 0x10e181b0 // FUNCTION: SHH 0x10e181c0 // FUNCTION: SHH 0x10e181d0 // FUNCTION: SHH 0x10e181e0 // FUNCTION: SHH 0x10e181f0
INSTANCE_IMPLEMENT(ISilentHillCostumeUnlockTrigger, IEntity) // FUNCTION: SHH 0x10e18230 // FUNCTION: SHH 0x10e18240 // FUNCTION: SHH 0x10e18250 // FUNCTION: SHH 0x10e18260 // FUNCTION: SHH 0x10e18270
INSTANCE_IMPLEMENT(ISilentHillCreditsTrigger, IEntity) // FUNCTION: SHH 0x10e182b0 // FUNCTION: SHH 0x10e182c0 // FUNCTION: SHH 0x10e182d0 // FUNCTION: SHH 0x10e182e0 // FUNCTION: SHH 0x10e182f0
INSTANCE_IMPLEMENT(ISilentHillTriggerSavePrompt, IEntity) // FUNCTION: SHH 0x10e18330 // FUNCTION: SHH 0x10e18340 // FUNCTION: SHH 0x10e18350 // FUNCTION: SHH 0x10e18360 // FUNCTION: SHH 0x10e18370
INSTANCE_IMPLEMENT(ISilentHillSubtitleTrigger, IEntity) // FUNCTION: SHH 0x10e183b0 // FUNCTION: SHH 0x10e183c0 // FUNCTION: SHH 0x10e183d0 // FUNCTION: SHH 0x10e183e0 // FUNCTION: SHH 0x10e183f0
















ISilentHillAchievement::ISilentHillAchievement() // FUNCTION: SHH 0x10e18430
{
	m_achievementId = 0;
	m_achievementIdxHack = 0;
}

ISilentHillAchievement::~ISilentHillAchievement() // FUNCTION: SHH 0x10e18470
{
	delete m_pDatabase;
	m_pDatabase = 0;
}





void ISilentHillAchievement::PreCache() // STUB: SHH 0x10e18510
{


	// statement

	// statement

	// statement

	// statement

	// statement

}




bool ISilentHillAchievement::Init() // FUNCTION: SHH 0x10e185f0
{
	if (!IEntity::Init())
		return false;

	LoadIfNeeded();
	return true;
}





void ISilentHillAchievement::Prop_Serialize() // STUB: SHH 0x10e18620
{
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement








	// statement


	// statement

	// statement






	// statement

	// statement

}

void ISilentHillAchievement::Serialize(TArchive& aArchive) // STUB: SHH 0x10e189e0
{
	// statement







	// statement
	// statement

	// statement

	// statement

}



void ISilentHillAchievement::LoadIfNeeded() // FUNCTION: SHH 0x10e18b10
{
	if (!m_pDatabase)
		LoadXMLFile();
}




void ISilentHillAchievement::LoadXMLFile() // STUB: SHH 0x10e18b30
{
	// statement

	// statement
	// statement


	// statement

	// statement
	// statement

	// statement
	// statement

}




void ISilentHillAchievement::SlayEd_GetNameList(TArray<char const *>& dEntryNameList) // STUB: SHH 0x10e18d80
{
	// statement
	// statement

	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

}




void ISilentHillAchievement::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10e18e50
{
	// statement

	// statement

	// statement
}





void ISilentHillAchievement::Trigger() // STUB: SHH 0x10e18f80
{
	// statement

	// statement

	// statement
	// statement

	// statement
	// statement


}


bool ISilentHillAchievement::VerifyID(unsigned int Id) // FUNCTION: SHH 0x10e19090
{
	LoadIfNeeded();

	if (m_pDatabase)
	{
		unsigned int index = 0;
		TSilentHillAchievementEntry* pEntry = m_pDatabase->GetEntry(index);
		while (pEntry)
		{
			if (pEntry->GetId() == Id)
				return true;

			++index;
			pEntry = m_pDatabase->GetEntry(index);
		}
	}
	return false;
}












TSilentHillAchievementEntry::TSilentHillAchievementEntry() // FUNCTION: SHH 0x10e19100
	: Name(""), Desc(""), Id(0), Value(0)
{
}



void TSilentHillAchievementEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e19180 // XML attribute calls agree, but the compiler reserves four additional bytes of stack.
{
	f.XML_Attr("Name", Name);
	f.XML_Attr("Desc", Desc);
	f.XML_Attr("ID", Id);
	f.XML_Attr("Value", Value);
}







TSilentHillAchievementsDatabase::TSilentHillAchievementsDatabase() // FUNCTION: SHH 0x10e191e0
{
}




void TSilentHillAchievementsDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e19210
{
	f.XML_ElementList("Entry", m_dEntries, INT_MAX);
}




void TSilentHillAchievementsDatabase::SlayEd_GetNameList(TArray<const char*>& dEntryNameList) // FUNCTION: SHH 0x10e19250
{
	for (int i = 0; i < m_dEntries.Length(); ++i)
	{
		dEntryNameList.Add(m_dEntries[i].GetName());
	}
}




TSilentHillAchievementEntry* TSilentHillAchievementsDatabase::GetEntry(unsigned int index) // FUNCTION: SHH 0x10e192c0
{
	if (index >= static_cast<unsigned int>(m_dEntries.Length()))
		return 0;

	return &m_dEntries.At(index);
}



TIDString GetCostumeUnlockMessageFromIndex(int index) // FUNCTION: SHH 0x10e19300
{
	switch (index)
	{
	case 0: return TIDStringLiteral("IDS_SHELL_COSTUME_YOUNG_ALEX_UNLOCK_MESSAGE");
	case 1: return TIDStringLiteral("IDS_SHELL_COSTUME_SHERIFF_UNLOCK_MESSAGE");
	case 2: return TIDStringLiteral("IDS_SHELL_COSTUME_TRUCKER_UNLOCK_MESSAGE");
	case 3: return TIDStringLiteral("IDS_SHELL_COSTUME_ORDERLY_UNLOCK_MESSAGE");
	case 4: return TIDStringLiteral("IDS_SHELL_COSTUME_ORDER_UNLOCK_MESSAGE");
	case 5: return TIDStringLiteral("IDS_SHELL_COSTUME_PYRAMID_UNLOCK_MESSAGE");
	}

	return TIDStringLiteral("");
}
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_SHELL_GameScript.h"
ISilentHillCostumeUnlockTrigger::ISilentHillCostumeUnlockTrigger() // FUNCTION: SHH 0x10e19420
{
	m_costumeIndexToUnlock = 0;
}



void ISilentHillCostumeUnlockTrigger::Trigger() // FUNCTION: SHH 0x10e19450
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->UnlockCostume(m_costumeIndexToUnlock);

	TPopupMessageData popupMessage;
	popupMessage.activeTime = -1.0f;
	popupMessage.textTag = GetCostumeUnlockMessageFromIndex(m_costumeIndexToUnlock);
	popupMessage.eType = PopupType_Confirmation;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupMessage, false);
}



void ISilentHillCostumeUnlockTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e19530
{
	IEntity::Prop_Serialize();

	GetClassScriptDef()->Prop_AddDrp("CostumeIndex", m_costumeIndexToUnlock, 0, UNLOCKABLE_COSTUMES, 6)->SetHelpText("The index of the costume to unlock.");
}






ISilentHillCreditsTrigger::ISilentHillCreditsTrigger() // FUNCTION: SHH 0x10e19580
	: m_pTriggerWhenFinished(0)
{
}

void ISilentHillCreditsTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e195c0
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddInstPtr("Trigger When Finished", m_pTriggerWhenFinished, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The object to trigger when the player leaves the save game menu.");
}




bool ISilentHillCreditsTrigger::Init() // FUNCTION: SHH 0x10e19620
{
	if (!IEntity::Init()) return false;
	return true;
}



void ISilentHillCreditsTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e19640
{
	IEntity::Tick(params);
}


void ISilentHillCreditsTrigger::Trigger() // FUNCTION: SHH 0x10e19660
{
	m_sCurrentCreditsTrigger = this;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("CreditsScreen"));
}

void ISilentHillCreditsTrigger::FinishCredits() // FUNCTION: SHH 0x10e19700
{
	m_sCurrentCreditsTrigger = 0;

	if (m_pTriggerWhenFinished.GetPtr())
		GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, false, 0, false);
}







ISilentHillTriggerSavePrompt::ISilentHillTriggerSavePrompt() // FUNCTION: SHH 0x10e19750
	: m_pTriggerWhenFinished(0)
{
}
void ISilentHillTriggerSavePrompt::Prop_Serialize() // FUNCTION: SHH 0x10e19790
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddInstPtr("Trigger When Finished", m_pTriggerWhenFinished, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The object to trigger when the player leaves the save game menu.");
}





void ISilentHillTriggerSavePrompt::Trigger() // STUB: SHH 0x10e197f0
{




	// statement







	// statement
	// statement
	// statement

	// statement


	// statement

	// statement


	// statement
	// statement
	// statement
	// statement

	// statement
}

void ISilentHillTriggerSavePrompt::FinishSavePrompt() // FUNCTION: SHH 0x10e19ac0
{
	m_sCurrentTriggerSavePrompt = 0;

	if (m_pTriggerWhenFinished.GetPtr())
		GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, false, 0, false);
}





ISilentHillSubtitleTrigger::ISilentHillSubtitleTrigger() // FUNCTION: SHH 0x10e19b10
{
}
void ISilentHillSubtitleTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e19ba0
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddStr("Subtitle Entry Name", m_subtitleEntryName, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The name of the entry in the subtitle file.");
}





bool ISilentHillSubtitleTrigger::Init() // FUNCTION: SHH 0x10e19c00
{
	if (!IEntity::Init()) return false;
	return true;
}

void ISilentHillSubtitleTrigger::UnTrigger() // FUNCTION: SHH 0x10e19ca0
{
	IObject::UnTrigger();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}


#include "SHV_AchievementSystem.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"


// FUNCTION: SHH 0x10e1aee0 ??0?$TArray@UTSilentHillAchievementEntry@@@@QAE@XZ
template TArray<TSilentHillAchievementEntry>::TArray();
// FUNCTION: SHH 0x10e1af60 ??1?$TArray@UTSilentHillAchievementEntry@@@@UAE@XZ
template TArray<TSilentHillAchievementEntry>::~TArray();
// FUNCTION: SHH 0x10e1b060 ?OnHeapSwitch@?$TArray@UTSilentHillAchievementEntry@@@@UAEXXZ
template void TArray<TSilentHillAchievementEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10e1b0a0 ?OnHeapReset@?$TArray@UTSilentHillAchievementEntry@@@@UAEXXZ
template void TArray<TSilentHillAchievementEntry>::OnHeapReset();
void ISilentHillSubtitleTrigger::Tick(const TGTickParams& params) // STUB: SHH 0x10e19cd0
{
	// statement

	// statement





	// statement

	// statement
	// statement
	// statement

}






















// FUNCTION: SHH 0x10e1d210 ??1TSilentHillAchievementEntry@@QAE@XZ
// FUNCTION: SHH 0x10e1d920 ??0TSilentHillAchievementEntry@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e1e200 ??4TSilentHillAchievementEntry@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e1ebb0 ??_E?$TScriptDefTemplate@UISilentHillAchievement@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1ef50 ??_G?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1f2f0 ??_G?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1f690 ??_G?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1fa30 ??_E?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAEPAXI@Z

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10e1e860 ?CreateInstance@?$TScriptDefTemplate@UISilentHillAchievement@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillAchievement>::CreateInstance();
// FUNCTION: SHH 0x10e1e9e0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillAchievement@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillAchievement>::GetTypeInfo();
// FUNCTION: SHH 0x10e1ea10 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillAchievement@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillAchievement>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e1ec00 ?CreateInstance@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillCostumeUnlockTrigger>::CreateInstance();
// FUNCTION: SHH 0x10e1ed80 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillCostumeUnlockTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10e1edb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillCostumeUnlockTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e1efa0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillCreditsTrigger>::CreateInstance();
// FUNCTION: SHH 0x10e1f120 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillCreditsTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10e1f150 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillCreditsTrigger>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e1f340 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillTriggerSavePrompt>::CreateInstance();
// FUNCTION: SHH 0x10e1f4c0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillTriggerSavePrompt>::GetTypeInfo();
// FUNCTION: SHH 0x10e1f4f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillTriggerSavePrompt>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e1f6e0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillSubtitleTrigger>::CreateInstance();
// FUNCTION: SHH 0x10e1f860 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillSubtitleTrigger>::GetTypeInfo();
// FUNCTION: SHH 0x10e1f890 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillSubtitleTrigger>::CreateDefaultInstance();

// FUNCTION: SHH 0x10e1e430 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TSilentHillAchievementsDatabase>(TXMLPropertyFormatter&, char const*, TSilentHillAchievementsDatabase&, TArchive&);

// FUNCTION: SHH 0x10e1c170 ?At@?$TArray@UTSilentHillAchievementEntry@@@@QAEAAUTSilentHillAchievementEntry@@H@Z
template TSilentHillAchievementEntry& TArray<TSilentHillAchievementEntry>::At(int);
// FUNCTION: SHH 0x10e1c260 ??$Destroy@PAUTSilentHillAchievementEntry@@@opt@@YAXPAUTSilentHillAchievementEntry@@0@Z
template void opt::Destroy<TSilentHillAchievementEntry*>(TSilentHillAchievementEntry*, TSilentHillAchievementEntry*);
// FUNCTION: SHH 0x10e1d360 ?SetLength@?$TArray@UTSilentHillAchievementEntry@@@@QAEXHABUTSilentHillAchievementEntry@@@Z
template void TArray<TSilentHillAchievementEntry>::SetLength(int, TSilentHillAchievementEntry const&);
// FUNCTION: SHH 0x10e1d9d0 ?Reset@?$TArray@UTSilentHillAchievementEntry@@@@QAEXXZ
template void TArray<TSilentHillAchievementEntry>::Reset();
// FUNCTION: SHH 0x10e1db20 ?Add@?$TArray@UTSilentHillAchievementEntry@@@@QAEHABUTSilentHillAchievementEntry@@@Z
template int TArray<TSilentHillAchievementEntry>::Add(TSilentHillAchievementEntry const&);
// FUNCTION: SHH 0x10e1dd00 ?Erase@?$TArray@UTSilentHillAchievementEntry@@@@QAEXPAUTSilentHillAchievementEntry@@0@Z
template void TArray<TSilentHillAchievementEntry>::Erase(TSilentHillAchievementEntry*, TSilentHillAchievementEntry*);
// FUNCTION: SHH 0x10e1ddf0 ?SetAllocLength@?$TArray@UTSilentHillAchievementEntry@@@@QAEXH@Z
template void TArray<TSilentHillAchievementEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10e1df60 ?Expand@?$TArray@UTSilentHillAchievementEntry@@@@AAEXH@Z
template void TArray<TSilentHillAchievementEntry>::Expand(int);
// FUNCTION: SHH 0x10e1e260 ?Allocate@?$TArray@UTSilentHillAchievementEntry@@@@CAPAUTSilentHillAchievementEntry@@H@Z
template TSilentHillAchievementEntry* TArray<TSilentHillAchievementEntry>::Allocate(int);
// FUNCTION: SHH 0x10e1e2b0 ?MoveToNewBuffer@?$TArray@UTSilentHillAchievementEntry@@@@AAEXXZ
template void TArray<TSilentHillAchievementEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e1e330 ??$Add@PBUTSilentHillAchievementEntry@@@?$TArray@UTSilentHillAchievementEntry@@@@QAEXPBUTSilentHillAchievementEntry@@0@Z
template void TArray<TSilentHillAchievementEntry>::Add<TSilentHillAchievementEntry const*>(TSilentHillAchievementEntry const*, TSilentHillAchievementEntry const*);
// FUNCTION: SHH 0x10e1c130 ??_E?$TArray@UTSilentHillAchievementEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1da90 ?Add@?$TArray@UTSilentHillAchievementEntry@@@@QAEXABU1@@Z
template void TArray<TSilentHillAchievementEntry>::Add(TArray<TSilentHillAchievementEntry> const&);
// FUNCTION: SHH 0x10e1d280 ??4?$TArray@UTSilentHillAchievementEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillAchievementEntry>& TArray<TSilentHillAchievementEntry>::operator=(TArray<TSilentHillAchievementEntry> const&);
// FUNCTION: SHH 0x10e1cd70 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1cf10 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1d040 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillAchievementEntry>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1a880 ??_GISilentHillAchievement@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1aa20 ??_EISilentHillCostumeUnlockTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1ab80 ??_EISilentHillCreditsTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1ace0 ??_GISilentHillTriggerSavePrompt@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1ae40 ??_EISilentHillSubtitleTrigger@@UAEPAXI@Z

// Template instances and helpers emitted by this object:
// FUNCTION: SHH 0x10e1e370 ??$UninitializedCopy@PAUTSilentHillAchievementEntry@@PAU1@@opt@@YAXPAUTSilentHillAchievementEntry@@00@Z
// FUNCTION: SHH 0x10e1e770 ??$MoveOpt@PAUTSilentHillAchievementEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillAchievementEntry@@00U?$IsPODTag@$0A@@01@@Z

#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"

void ISilentHillSubtitleTrigger::Trigger() // FUNCTION: SHH 0x10e19c20
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	m_elapsedTime = 0.0f;
	m_currentSubtitle = 0;
	if (IStandard->base.pIF->pMovieSubtitleManager)
		IStandard->base.pIF->pMovieSubtitleManager->Query(m_subtitleEntryName.GetBufPtr(), m_dSubtitleLines);
}
// FUNCTION: SHH 0x10e1bf30 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TSilentHillAchievementEntry>(char const*, TArray<TSilentHillAchievementEntry>&, int);
// FUNCTION: SHH 0x10e1c310 ??$Res_DeserializeBinary@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TSilentHillAchievementsDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10e1c840 ??$Res_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TSilentHillAchievementsDatabase>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10e1d4a0 ??$XML_DeserializeBinary@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSilentHillAchievementsDatabase>(TSilentHillAchievementsDatabase&, TArchive&);
// FUNCTION: SHH 0x10e1d6f0 ??$XML_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillAchievementsDatabase>(char const*, TSilentHillAchievementsDatabase&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10e1d820 ??$XML_SerializeBinary@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSilentHillAchievementsDatabase>(TSilentHillAchievementsDatabase&, TArchive&);
// FUNCTION: SHH 0x10e1e000 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TSilentHillAchievementsDatabase>(char const*, TSilentHillAchievementsDatabase&, TArchive&);
// FUNCTION: SHH 0x10e1e110 ??$XML_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillAchievementsDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSilentHillAchievementsDatabase>(char const*, TSilentHillAchievementsDatabase&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10e1e590 ??$Deserialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillAchievementsDatabase@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TSilentHillAchievementsDatabase>(char const*, TSilentHillAchievementsDatabase&, TXMLPropNodeLink const*);
