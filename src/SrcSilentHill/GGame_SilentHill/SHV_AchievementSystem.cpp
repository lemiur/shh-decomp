#include "SHV_AchievementSystem.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdGlobalResource.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.hpp"
#include "StdAssert.h"
// include: c:\slayer\PC\Slayer\StdOs
// GLOBAL: SHH 0x11dec370
TSilentHillAchievementsDatabase* ISilentHillAchievement::m_pDatabase = 0;


INSTANCE_IMPLEMENT(ISilentHillAchievement, IEntity) // FUNCTION: SHH 0x10e181b0 // FUNCTION: SHH 0x10e181c0 // FUNCTION: SHH 0x10e181d0 // FUNCTION: SHH 0x10e181e0 // FUNCTION: SHH 0x10e181f0
INSTANCE_IMPLEMENT(ISilentHillCostumeUnlockTrigger, IEntity) // FUNCTION: SHH 0x10e18230 // FUNCTION: SHH 0x10e18240 // FUNCTION: SHH 0x10e18250 // FUNCTION: SHH 0x10e18260 // FUNCTION: SHH 0x10e18270
INSTANCE_IMPLEMENT(ISilentHillCreditsTrigger, IEntity) // FUNCTION: SHH 0x10e182b0 // FUNCTION: SHH 0x10e182c0 // FUNCTION: SHH 0x10e182d0 // FUNCTION: SHH 0x10e182e0 // FUNCTION: SHH 0x10e182f0
INSTANCE_IMPLEMENT(ISilentHillTriggerSavePrompt, IEntity) // FUNCTION: SHH 0x10e18330 // FUNCTION: SHH 0x10e18340 // FUNCTION: SHH 0x10e18350 // FUNCTION: SHH 0x10e18360 // FUNCTION: SHH 0x10e18370
INSTANCE_IMPLEMENT(ISilentHillSubtitleTrigger, IEntity) // FUNCTION: SHH 0x10e183b0 // FUNCTION: SHH 0x10e183c0 // FUNCTION: SHH 0x10e183d0 // FUNCTION: SHH 0x10e183e0 // FUNCTION: SHH 0x10e183f0
TArray<const char*> dDescAchievements; // GLOBAL: SHH 0x11dec754
// GLOBAL: SHH 0x11dec374
ISilentHillCreditsTrigger* ISilentHillCreditsTrigger::m_sCurrentCreditsTrigger = 0;
// GLOBAL: SHH 0x11dec378
ISilentHillTriggerSavePrompt* ISilentHillTriggerSavePrompt::m_sCurrentTriggerSavePrompt = 0;






// Starts with the first achievement of the list selected.
ISilentHillAchievement::ISilentHillAchievement() // FUNCTION: SHH 0x10e18430
{
	m_achievementId = 0;
	m_achievementIdxHack = 0;
}
// Deletes the achievement list that all achievement objects share, even if others still exist.
ISilentHillAchievement::~ISilentHillAchievement() // FUNCTION: SHH 0x10e18470
{
	delete m_pDatabase;
	m_pDatabase = 0;
}



// Loads Achievements.xml into memory ahead of time, as binary XML if that is enabled and exists, otherwise as
// text. Does nothing if neither file exists.
void ISilentHillAchievement::PreCache() // FUNCTION: SHH 0x10e18510
{


	TFileName achievementXMLFile("Achievements.xml");

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(achievementXMLFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(achievementXMLFile, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(achievementXMLFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(achievementXMLFile, RESOURCETYPE_XML, 0);
	}
}



// Loads the shared achievement list if that has not been done yet. A missing list does not make Init() fail.
bool ISilentHillAchievement::Init() // FUNCTION: SHH 0x10e185f0
{
	if (!IEntity::Init())
		return false;

	LoadIfNeeded();
	return true;
}



// Exposes the choice of an achievement from a fixed list of names, and a copy of the chosen index that
// Trigger() uses.
void ISilentHillAchievement::Prop_Serialize() // FUNCTION: SHH 0x10e18620
{
	IObject::Prop_Serialize();

	dDescAchievements.Clear();
	dDescAchievements.Add("ACHIEVEMENT_ACHV_ANGELAS_CHOICE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_FORGIVENESS");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_COMPASSION");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_MERCY");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_LOCK_N_LOAD");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SCIENCE_FICTION");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_RISING_TENSION");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SIGHTSEEING");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_JOSHS_GALLERY");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_ALCHEMILLAS_FINEST");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_EDDIES_LEGACY");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_LURK_NO_MORE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_TO_THE_POINT");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SPLIT_PERSONALITY");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SHADES_OF_JAMES");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_CLEAR_THE_AIR");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_CREEPER_REAPER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_HEAD_ABOVE_WATER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_OUT_OF_ORDER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_CATCH_YOUR_BREATH");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_BLOOD_DONOR");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SIX_FEET_UNDER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_KAUFMANNS_HANDIWORK");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_HEALTH_JUNKIE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_IN_WATER");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_SMILE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_INTENSIVE_CARE");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_JUDGEMENT");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_NO_DOGS_ALLOWED");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_OLD_GODS");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_ABOUT_THOSE_DRINKS");
	dDescAchievements.Add("ACHIEVEMENT_ACHV_NURSERY_RHYMES");

	if (TGO::RunningEditor())
	{






		TScriptDef* pDef = GetClassScriptDef();

		TProperty* pProp = pDef->Prop_AddDrp("Achievement", m_achievementId, 0x44, dDescAchievements);
		pProp->nSlayEdPropType |= 2;

		pProp = pDef->Prop_AddInt("HackAchievementIdx", m_achievementIdxHack, 0x46, INT_MIN, INT_MAX);
	}
	else
	{



		TScriptDef* pDef = GetClassScriptDef();

		pDef->Prop_AddDrp("Achievement", m_achievementId, 0x44, dDescAchievements);

		pDef->Prop_AddInt("HackAchievementIdx", m_achievementIdxHack, 0x46, INT_MIN, INT_MAX);
	}
}
// Reads or writes the choice. Levels saved before the choice was stored only cause a warning.
void ISilentHillAchievement::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e189e0
{
	IObject::Serialize(aArchive);

	if (aArchive.version >= 0xb0034)
	{
		if (!aArchive.IsReading())
		{
			m_achievementIdxHack = m_achievementId;
		}
		aArchive << m_achievementId;
		aArchive << m_achievementIdxHack;
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Achievements for this level may not work correctly.  Please re-export this level."));
	}
}


// Loads the shared achievement list unless it is loaded already.
void ISilentHillAchievement::LoadIfNeeded() // FUNCTION: SHH 0x10e18b10
{
	if (!m_pDatabase)
		LoadXMLFile();
}


// Loads the shared achievement list from gameinfo\Achievements.xml, replacing the old one. If that fails, it
// warns and deletes the list, but leaves the pointer to it dangling.
void ISilentHillAchievement::LoadXMLFile() // FUNCTION: SHH 0x10e18b30
{
	if (m_pDatabase)
	{
		delete m_pDatabase;
		m_pDatabase = 0;
	}

	m_pDatabase = new TSilentHillAchievementsDatabase();

	TFileName xmlFilename(TString("gameinfo\\%s", "Achievements.xml"));
	if (!TXMLDataLoader::XML_Deserialize("Achievements", *m_pDatabase, xmlFilename, true))
	{
		Warning(WARNING_Programming, TString("Achievements Database %s did not deserialize correctly", "Achievements.xml"));
		delete m_pDatabase;
	}
}


// Adds the names of all achievements to the list for the editor. The error message is never used: if the file
// can't be loaded, LoadXMLFile() leaves a dangling pointer, and the deleted list is read instead.
void ISilentHillAchievement::SlayEd_GetNameList(TArray<char const *>& dEntryNameList) // FUNCTION: SHH 0x10e18d80
{
	if (!m_pDatabase)
		LoadXMLFile();

	if (m_pDatabase)
		m_pDatabase->SlayEd_GetNameList(dEntryNameList);
	else
	{
		dEntryNameList.Add("ERROR!");
		dEntryNameList.Add("You");
		dEntryNameList.Add("dont");
		dEntryNameList.Add("have");
		dEntryNameList.Add("the");
		dEntryNameList.Add("achievements");
		dEntryNameList.Add("XML");
		dEntryNameList.Add("file");
	}
}



// Draws an icon in the editor and copies the chosen achievement to the index that Trigger() uses.
void ISilentHillAchievement::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e18e50
{
	dList.Add(new TInstRenderDataSprite("InterestPoints", 32.0f));

	IEntity::SlayEd_QueryDrawInfo(dList);

	m_achievementIdxHack = m_achievementId;
}



// Unlocks the chosen achievement for the player. Does nothing if the achievement list is not loaded. On PC, the
// storage manager ignores the request.
void ISilentHillAchievement::Trigger() // FUNCTION: SHH 0x10e18f80
{
	IObject::Trigger();
	if (m_pDatabase)
	{
		TSilentHillAchievementEntry* pEntry = m_pDatabase->GetEntry(m_achievementIdxHack);
		if (pEntry)
		{
			ASSERTMSG(pEntry->GetId()!=-1, TErrorString("Achievement ID   "));
			Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RegisterAchievement(pEntry->GetId());
		}
	}

}








































































































#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_SHELL_GameScript.h"



















































































// Returns true if the achievement list has an entry with this ID. Loads the list first if necessary.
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
// Starts without a name or a description, with ID 0 and value 0.
TSilentHillAchievementEntry::TSilentHillAchievementEntry() // FUNCTION: SHH 0x10e19100
	: Name(""), Desc(""), Id(0), Value(0)
{
}
// Reads the name, the description, the ID and the value of an achievement.
void TSilentHillAchievementEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e19180 // XML attribute calls agree, but the compiler reserves four additional bytes of stack.
{
	f.XML_Attr("Name", Name);
	f.XML_Attr("Desc", Desc);
	f.XML_Attr("ID", Id);
	f.XML_Attr("Value", Value);
}
// FUNCTION: SHH 0x10e1aee0 ??0?$TArray@UTSilentHillAchievementEntry@@@@QAE@XZ
TSilentHillAchievementsDatabase::TSilentHillAchievementsDatabase() // FUNCTION: SHH 0x10e191e0
{
}
// FUNCTION: SHH 0x10e1af60 ??1?$TArray@UTSilentHillAchievementEntry@@@@UAE@XZ
void TSilentHillAchievementsDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e19210
{
	f.XML_ElementList("Entry", m_dEntries, INT_MAX);
}
// FUNCTION: SHH 0x10e1b060 ?OnHeapSwitch@?$TArray@UTSilentHillAchievementEntry@@@@UAEXXZ
void TSilentHillAchievementsDatabase::SlayEd_GetNameList(TArray<const char*>& dEntryNameList) // FUNCTION: SHH 0x10e19250
{
	for (int i = 0; i < m_dEntries.Length(); ++i)
	{
		dEntryNameList.Add(m_dEntries[i].GetName());
	}
}
// FUNCTION: SHH 0x10e1b0a0 ?OnHeapReset@?$TArray@UTSilentHillAchievementEntry@@@@UAEXXZ
TSilentHillAchievementEntry* TSilentHillAchievementsDatabase::GetEntry(unsigned int index) // FUNCTION: SHH 0x10e192c0
{
	if (index >= static_cast<unsigned int>(m_dEntries.Length()))
		return 0;
// FUNCTION: SHH 0x10e1d210 ??1TSilentHillAchievementEntry@@QAE@XZ
	return &m_dEntries.At(index);
}
// FUNCTION: SHH 0x10e1d920 ??0TSilentHillAchievementEntry@@QAE@ABU0@@Z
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
// FUNCTION: SHH 0x10e1e200 ??4TSilentHillAchievementEntry@@QAEAAU0@ABU0@@Z
	return TIDStringLiteral("");
}
// FUNCTION: SHH 0x10e1ebb0 ??_E?$TScriptDefTemplate@UISilentHillAchievement@@@@UAEPAXI@Z
ISilentHillCostumeUnlockTrigger::ISilentHillCostumeUnlockTrigger() // FUNCTION: SHH 0x10e19420
{
	m_costumeIndexToUnlock = 0;
}
// FUNCTION: SHH 0x10e1ef50 ??_G?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAEPAXI@Z
void ISilentHillCostumeUnlockTrigger::Trigger() // FUNCTION: SHH 0x10e19450
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->UnlockCostume(m_costumeIndexToUnlock);
// FUNCTION: SHH 0x10e1f2f0 ??_G?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAEPAXI@Z
	TPopupMessageData popupMessage;
	popupMessage.activeTime = -1.0f;
	popupMessage.textTag = GetCostumeUnlockMessageFromIndex(m_costumeIndexToUnlock);
	popupMessage.eType = PopupType_Confirmation;
// FUNCTION: SHH 0x10e1f690 ??_G?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAEPAXI@Z
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupMessage, false);
}
// FUNCTION: SHH 0x10e1fa30 ??_E?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAEPAXI@Z
void ISilentHillCostumeUnlockTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e19530
{
	IEntity::Prop_Serialize();
// FUNCTION: SHH 0x10e1e860 ?CreateInstance@?$TScriptDefTemplate@UISilentHillAchievement@@@@UAEPAUIInstance@@XZ
	GetClassScriptDef()->Prop_AddDrp("CostumeIndex", m_costumeIndexToUnlock, 0, UNLOCKABLE_COSTUMES, 6)->SetHelpText("The index of the costume to unlock.");
}
// FUNCTION: SHH 0x10e1e9e0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillAchievement@@@@UAE?AUTTypeInfoPrim@@XZ
#include "SHV_AchievementSystem.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
// FUNCTION: SHH 0x10e1ea10 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillAchievement@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e1ec00 ?CreateInstance@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e1ed80 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
ISilentHillCreditsTrigger::ISilentHillCreditsTrigger() // FUNCTION: SHH 0x10e19580
	: m_pTriggerWhenFinished(0)
{
}
// FUNCTION: SHH 0x10e1edb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillCostumeUnlockTrigger@@@@MAEPAUIInstance@@XZ
void ISilentHillCreditsTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e195c0
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddInstPtr("Trigger When Finished", m_pTriggerWhenFinished, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The object to trigger when the player leaves the save game menu.");
}
// FUNCTION: SHH 0x10e1efa0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAEPAUIInstance@@XZ
bool ISilentHillCreditsTrigger::Init() // FUNCTION: SHH 0x10e19620
{
	if (!IEntity::Init()) return false;
	return true;
}
// FUNCTION: SHH 0x10e1f120 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
void ISilentHillCreditsTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e19640
{
	IEntity::Tick(params);
}
// FUNCTION: SHH 0x10e1f150 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillCreditsTrigger@@@@MAEPAUIInstance@@XZ
void ISilentHillCreditsTrigger::Trigger() // FUNCTION: SHH 0x10e19660
{
	m_sCurrentCreditsTrigger = this;
// FUNCTION: SHH 0x10e1f340 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAEPAUIInstance@@XZ
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("CreditsScreen"));
}
// FUNCTION: SHH 0x10e1f4c0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@UAE?AUTTypeInfoPrim@@XZ
void ISilentHillCreditsTrigger::FinishCredits() // FUNCTION: SHH 0x10e19700
{
	m_sCurrentCreditsTrigger = 0;
// FUNCTION: SHH 0x10e1f4f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTriggerSavePrompt@@@@MAEPAUIInstance@@XZ
	if (m_pTriggerWhenFinished.GetPtr())
		GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, false, 0, false);
}
// FUNCTION: SHH 0x10e1f6e0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAEPAUIInstance@@XZ
ISilentHillTriggerSavePrompt::ISilentHillTriggerSavePrompt() // FUNCTION: SHH 0x10e19750
	: m_pTriggerWhenFinished(0)
{
}
// FUNCTION: SHH 0x10e1f860 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
void ISilentHillTriggerSavePrompt::Prop_Serialize() // FUNCTION: SHH 0x10e19790
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddInstPtr("Trigger When Finished", m_pTriggerWhenFinished, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The object to trigger when the player leaves the save game menu.");
}
// FUNCTION: SHH 0x10e1f890 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillSubtitleTrigger@@@@MAEPAUIInstance@@XZ
// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10e1e430 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
void ISilentHillTriggerSavePrompt::Trigger() // FUNCTION: SHH 0x10e197f0
{
// FUNCTION: SHH 0x10e1c170 ?At@?$TArray@UTSilentHillAchievementEntry@@@@QAEAAUTSilentHillAchievementEntry@@H@Z
// FUNCTION: SHH 0x10e1c260 ??$Destroy@PAUTSilentHillAchievementEntry@@@opt@@YAXPAUTSilentHillAchievementEntry@@0@Z
// FUNCTION: SHH 0x10e1d360 ?SetLength@?$TArray@UTSilentHillAchievementEntry@@@@QAEXHABUTSilentHillAchievementEntry@@@Z
// FUNCTION: SHH 0x10e1d9d0 ?Reset@?$TArray@UTSilentHillAchievementEntry@@@@QAEXXZ
	TGO::OverrideFreezeState(true, true, true, false);
// FUNCTION: SHH 0x10e1db20 ?Add@?$TArray@UTSilentHillAchievementEntry@@@@QAEHABUTSilentHillAchievementEntry@@@Z
	m_sCurrentTriggerSavePrompt = this;
// FUNCTION: SHH 0x10e1dd00 ?Erase@?$TArray@UTSilentHillAchievementEntry@@@@QAEXPAUTSilentHillAchievementEntry@@0@Z
// FUNCTION: SHH 0x10e1ddf0 ?SetAllocLength@?$TArray@UTSilentHillAchievementEntry@@@@QAEXH@Z
	Sessions::TSilentHillLoadSaveInterface::Instance()->SetGameBeaten();
// FUNCTION: SHH 0x10e1df60 ?Expand@?$TArray@UTSilentHillAchievementEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x10e1e260 ?Allocate@?$TArray@UTSilentHillAchievementEntry@@@@CAPAUTSilentHillAchievementEntry@@H@Z
	TVariableDefinition variableDef;
	TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("Got_UFO"), variableDef);
	if (variableDef.m_bValue == true)
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->SetHaveSeenUFOEnding();
	}
// FUNCTION: SHH 0x10e1e2b0 ?MoveToNewBuffer@?$TArray@UTSilentHillAchievementEntry@@@@AAEXXZ
// FUNCTION: SHH 0x10e1e330 ??$Add@PBUTSilentHillAchievementEntry@@@?$TArray@UTSilentHillAchievementEntry@@@@QAEXPBUTSilentHillAchievementEntry@@0@Z
	TPopupMessageData popupMessage;
	popupMessage.activeTime = -1.0f;
	popupMessage.textTag = TIDStringLiteral("IDS_SHELL_END_GAME_SAVE_PROMPT");
	popupMessage.eType = PopupType_Decision;
	popupMessage.eState = PopupState_Confirmed;
	popupMessage.triggerScriptOnConfirmed = TIDStringLiteral("SaveGameScript");
	popupMessage.triggerScriptOnDenied = TIDStringLiteral("SaveGameScript");
	popupMessage.triggerScriptMessageOnConfirmed = TIDStringLiteral("PlayerWantedToSave");
	popupMessage.triggerScriptMessageOnDenied = TIDStringLiteral("PlayerDidntWantToSave");
// FUNCTION: SHH 0x10e1c130 ??_E?$TArray@UTSilentHillAchievementEntry@@@@UAEPAXI@Z
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupMessage, false);
}
// FUNCTION: SHH 0x10e1da90 ?Add@?$TArray@UTSilentHillAchievementEntry@@@@QAEXABU1@@Z
void ISilentHillTriggerSavePrompt::FinishSavePrompt() // FUNCTION: SHH 0x10e19ac0
{
	m_sCurrentTriggerSavePrompt = 0;
// FUNCTION: SHH 0x10e1d280 ??4?$TArray@UTSilentHillAchievementEntry@@@@QAEAAU0@ABU0@@Z
	if (m_pTriggerWhenFinished.GetPtr())
		GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, false, 0, false);
}
// FUNCTION: SHH 0x10e1cd70 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
ISilentHillSubtitleTrigger::ISilentHillSubtitleTrigger() // FUNCTION: SHH 0x10e19b10
{
}
// FUNCTION: SHH 0x10e1cf10 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
void ISilentHillSubtitleTrigger::Prop_Serialize() // FUNCTION: SHH 0x10e19ba0
{
	IEntity::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;
	pProperty = pDef->Prop_AddStr("Subtitle Entry Name", m_subtitleEntryName, 0);
	pProperty->nSlayEdPropType = 2; // SlayEd property type name is unknown.
	pProperty->SetHelpText("The name of the entry in the subtitle file.");
}
// FUNCTION: SHH 0x10e1d040 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
bool ISilentHillSubtitleTrigger::Init() // FUNCTION: SHH 0x10e19c00
{
	if (!IEntity::Init()) return false;
	return true;
}
// FUNCTION: SHH 0x10e1a880 ??_GISilentHillAchievement@@UAEPAXI@Z
void ISilentHillSubtitleTrigger::Trigger() // FUNCTION: SHH 0x10e19c20
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	m_elapsedTime = 0.0f;
	m_currentSubtitle = 0;
	if (IStandard->base.pIF->pMovieSubtitleManager)
		IStandard->base.pIF->pMovieSubtitleManager->Query(m_subtitleEntryName.GetBufPtr(), m_dSubtitleLines);
}
// FUNCTION: SHH 0x10e1aa20 ??_EISilentHillCostumeUnlockTrigger@@UAEPAXI@Z
// Template instances and helpers emitted by this object:
// FUNCTION: SHH 0x10e1ab80 ??_EISilentHillCreditsTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1ace0 ??_GISilentHillTriggerSavePrompt@@UAEPAXI@Z
// FUNCTION: SHH 0x10e1ae40 ??_EISilentHillSubtitleTrigger@@UAEPAXI@Z
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"
// FUNCTION: SHH 0x10e1e370 ??$UninitializedCopy@PAUTSilentHillAchievementEntry@@PAU1@@opt@@YAXPAUTSilentHillAchievementEntry@@00@Z
// FUNCTION: SHH 0x10e1e770 ??$MoveOpt@PAUTSilentHillAchievementEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillAchievementEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e1bf30 ??$XML_ElementList@UTSilentHillAchievementEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillAchievementEntry@@@@H@Z
// FUNCTION: SHH 0x10e1c310 ??$Res_DeserializeBinary@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
void ISilentHillSubtitleTrigger::UnTrigger() // FUNCTION: SHH 0x10e19ca0
{
	IObject::UnTrigger();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}
// FUNCTION: SHH 0x10e1c840 ??$Res_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
// FUNCTION: SHH 0x10e1d4a0 ??$XML_DeserializeBinary@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10e1d6f0 ??$XML_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x10e1d820 ??$XML_SerializeBinary@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10e1e000 ??$Serialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillAchievementsDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10e1e110 ??$XML_DeserializeText@UTSilentHillAchievementsDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillAchievementsDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x10e1e590 ??$Deserialize@UTSilentHillAchievementsDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillAchievementsDatabase@@PBUTXMLPropNodeLink@@@Z
void ISilentHillSubtitleTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e19cd0
{
	if (m_currentSubtitle == m_dSubtitleLines.Length())
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
		return;
	}
// FUNCTION: SHH 0x10e1b170 ??$XML_Deserialize@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillAchievementsDatabase@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10e1c4b0 ??$XML_DeserializeDelegate@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillAchievementsDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
	m_elapsedTime += params.elapsed;
// FUNCTION: SHH 0x10e1ca00 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillAchievementsDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillAchievementsDatabase@@ABUTFileName@@I@Z
	if (m_elapsedTime > m_dSubtitleLines[m_currentSubtitle].m_startTime)
	{
		TMovieSubtitleManager::TLineEntry& thisLine = m_dSubtitleLines[m_currentSubtitle];
		TGCoreInterface::GetGCoreInterface()->DisplayDialogText(0, IStandard->base.pIF->pStringTable->GetLocalText(TIDString(IStandard->base.pIF->pMovieSubtitleManager->String(thisLine.m_speaker)), 0), IStandard->base.pIF->pStringTable->GetLocalText(thisLine.m_stringID, 0), 0, 0, 0, thisLine.m_duration);
		m_currentSubtitle++;
	}
}