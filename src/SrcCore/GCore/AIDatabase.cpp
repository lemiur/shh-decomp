#include "AIDatabase.h"
#include "AIDebug.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TGCoreInterface.h"
#include "StdFileName.h"
#include "StdSimple.h"
#include "XMLDataLoader.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdGlobalResource.h"
#include "StdMem_Helper.h"
// GLOBAL: SHH 0x11a9d670
bool TAIDatabaseMgr::m_bResourceCallbackCalled = false;

// GLOBAL: SHH 0x11a9d674
TAIDatabaseMgr* TAIDatabaseMgr::s_pDBMGR = 0;

// GLOBAL: SHH 0x11a9d678
TArray<TAIObjectBase*> TAIDatabaseMgr::s_dNotifyOnRefresh;
#include "AIMgr.h"
#include "AI.h"
#include "AIAttributes.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }


































// Loads one AI data file. Its folder decides what it holds: constants, sensors, action sets, goal sets,
// actions, goals, stimuli, attributes, activities or activity sets. In any other folder, only a file with
// "NavProps" in its name is loaded, for the nav mesh flags. pAppData is the database.
void TAIDatabaseMgr::ResourceCallback(const char* pRootDir, const char* pDirectory, const char* pName, void* pAppData) // FUNCTION: SHH 0x1062a700
{
	m_bResourceCallbackCalled = true;





	TAIDatabaseMgr* pDBMgr = static_cast<TAIDatabaseMgr*>(pAppData);
	if (!pRootDir || !pDirectory || !pName)
		return;


	if (!StrICmp(pRootDir, "ai\\constants"))
	{
		if (!pDBMgr->LoadConstantsData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: Failed to load constants from \"%s\".", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\sensors"))
	{
		if (!pDBMgr->LoadSensorData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The sensor record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\actionsets"))
	{
		if (!pDBMgr->LoadActionSetData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The action set record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\goalsets"))
	{
		if (!pDBMgr->LoadGoalSetData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The goal set record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\actions"))
	{
		if (!pDBMgr->LoadActionData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The action record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\goals"))
	{
		if (!pDBMgr->LoadGoalData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The goal record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\stimuli"))
	{
		if (!pDBMgr->LoadStimulusData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The stimulus record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\attributes"))
	{
		if (!pDBMgr->LoadAttributeSetData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The attribute set record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\activities"))
	{
		if (!pDBMgr->LoadActivityData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The activity record \"%s\" could not be loaded.", pName));
		}
	}
	else if (!StrICmp(pRootDir, "ai\\activitysets"))
	{
		if (!pDBMgr->LoadActivitySetData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The activity set record \"%s\" could not be loaded.", pName));
		}
	}
	else if (StrIStr(pName, "NavProps"))
	{
		if (!pDBMgr->LoadNavMeshFlagData(pName))
		{
			ASSERTMSG(0, TErrorString("AIDB: The nav mesh flag record \"%s\" could not be loaded.", pName));
		}
	}
}













// Makes this object the global database. The tables stay empty until LoadAIData().
TAIDatabaseMgr::TAIDatabaseMgr() // FUNCTION: SHH 0x1062adb0
	: m_bTablesInitialized(false), m_pConstantsRecord(0), m_pNavMeshFlagsRecord(0)
{
	s_pDBMGR = this;

}
// Deletes all records, forgets who wanted refresh notices and clears the global pointer.
TAIDatabaseMgr::~TAIDatabaseMgr() // FUNCTION: SHH 0x1062b0a0
{


	DeleteAllData();


	s_dNotifyOnRefresh.Clear();
	s_pDBMGR = 0;


}
// Reloads all AI data, updates all AIs. False if a table is empty; action sets, goals, goal sets unchecked.
bool TAIDatabaseMgr::LoadAIData() // FUNCTION: SHH 0x1062b370 // The shared PC static-parameter layout still places the binary XML flags at the X360 offsets.
{

	bool bDebugLock = IEngine()->Res()->IsDebugLockEnabled();
	if (!bDebugLock)
		IEngine()->Res()->BeginDebugLock();



	DeleteAllData();

	enum { AI_DATABASE_HASH_DIVISOR = 101 };
	Mem_PushCategory("AIDatabaseHashes", MEMORYGROUP_PROGRAMMING);
	if (!m_dActionRecords.GetDivisor())
	{
		m_dActionRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dStimulusRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dSensorRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dActionSetRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dGoalRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dGoalSetRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dAttributeSetRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dActivitySetRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
		m_dActivityRecords.SetDivisor(AI_DATABASE_HASH_DIVISOR);
	}
	Mem_PopCategory("AIDatabaseHashes");



	m_nNumActions = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfActions();
	m_nNumGoals = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfGoals();
	m_nNumSensors = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfSensors();
	m_nNumCharClasses = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfCharacterClasses();
	m_nNumActivities = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfActivities();


	if (IStandard->base.pIF->pStaticParams && (IStandard->base.pIF->pStaticParams->genBinaryXML || IStandard->base.pIF->pStaticParams->forceGenBinaryXML))
	{
		IStandard->base.pIF->Res()->ForEachResourceOfType_DirAndNameOnly(RESOURCETYPE_XML, ResourceCallback, this);
	}
	else if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		IStandard->base.pIF->Res()->ForEachResourceOfType_DirAndNameOnly(RESOURCETYPE_BINARY_XML, ResourceCallback, this);
		if (!m_bResourceCallbackCalled)
			IStandard->base.pIF->Res()->ForEachResourceOfType_DirAndNameOnly(RESOURCETYPE_XML, ResourceCallback, this);
	}
	else
	{
		IStandard->base.pIF->Res()->ForEachResourceOfType_DirAndNameOnly(RESOURCETYPE_XML, ResourceCallback, this);
	}

	if (!bDebugLock)
		IEngine()->Res()->EndDebugLock();

	SendRefreshNotifications();














	// Retail repeats the sensor check for the action sets, goals and goal sets.
	if (!m_dActionRecords.Length() || !m_dStimulusRecords.Length() || !m_dSensorRecords.Length() ||
		!m_dSensorRecords.Length() || !m_dSensorRecords.Length() || !m_dSensorRecords.Length() ||
		!m_dAttributeSetRecords.Length() || !m_dActivityRecords.Length() || !m_dActivitySetRecords.Length() ||
		!m_pConstantsRecord || !m_pNavMeshFlagsRecord)
		return false;



	return true;
}
// Deletes every record of the database, including the constants and the nav mesh flags. Always succeeds.
bool TAIDatabaseMgr::DeleteAllData() // FUNCTION: SHH 0x1062b7c0
{

	bool bSuccess = true;
	if (!DeleteAllActionData())
		bSuccess = false;

	if (!DeleteAllGoalData())
		bSuccess = false;

	if (!DeleteAllStimulusData())
		bSuccess = false;

	if (!DeleteAllSensorData())
		bSuccess = false;

	if (!DeleteAllActionSetData())
		bSuccess = false;

	if (!DeleteAllGoalSetData())
		bSuccess = false;

	if (!DeleteAllAttributeSetData())
		bSuccess = false;

	if (!DeleteAllActivityData())
		bSuccess = false;

	if (!DeleteAllActivitySetData())
		bSuccess = false;

	if (m_pConstantsRecord)
	{
		delete m_pConstantsRecord;
		m_pConstantsRecord = 0;
	}

	if (m_pNavMeshFlagsRecord)
	{
		delete m_pNavMeshFlagsRecord;
		m_pNavMeshFlagsRecord = 0;
	}

	return bSuccess;
}
// Deletes the activity sets. Always returns true.
bool TAIDatabaseMgr::DeleteAllActivitySetData() // FUNCTION: SHH 0x1062b980
{
	for (THash<TAIDB_ActivitySetRecord*>::iterator it = m_dActivitySetRecords.begin(); it != m_dActivitySetRecords.end(); it++)
	{


		TAIDB_ActivitySetRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dActivitySetRecords.Clear();

	return true;
}
// Deletes the records with the priority, update rate and timeout of each activity. Always returns true.
bool TAIDatabaseMgr::DeleteAllActivityData() // FUNCTION: SHH 0x1062bab0
{
	for (THash<TAIDB_ActivityRecord*>::iterator it = m_dActivityRecords.begin(); it != m_dActivityRecords.end(); it++)
	{


		TAIDB_ActivityRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dActivityRecords.Clear();

	return true;
}
// Deletes the settings of the AI actions. Always returns true.
bool TAIDatabaseMgr::DeleteAllActionData() // FUNCTION: SHH 0x1062bba0
{
	for (THash<TAIDB_ActionRecord*>::iterator it = m_dActionRecords.begin(); it != m_dActionRecords.end(); it++)
	{


		TAIDB_ActionRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dActionRecords.Clear();

	return true;
}
// Deletes the stimulus types that AIs can sense. Always returns true.
bool TAIDatabaseMgr::DeleteAllStimulusData() // FUNCTION: SHH 0x1062bc90
{
	for (THash<TAIDB_StimulusRecord*>::iterator it = m_dStimulusRecords.begin(); it != m_dStimulusRecords.end(); it++)
	{


		TAIDB_StimulusRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dStimulusRecords.Clear();

	return true;
}
// Deletes the sensor records. Always returns true.
bool TAIDatabaseMgr::DeleteAllSensorData() // FUNCTION: SHH 0x1062bd70
{
	for (THash<TAIDB_SensorRecord*>::iterator it = m_dSensorRecords.begin(); it != m_dSensorRecords.end(); it++)
	{


		TAIDB_SensorRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dSensorRecords.Clear();

	return true;
}
// Deletes the action sets, the named lists of actions. Always returns true.
bool TAIDatabaseMgr::DeleteAllActionSetData() // FUNCTION: SHH 0x1062be60
{
	for (THash<TAIDB_ActionSetRecord*>::iterator it = m_dActionSetRecords.begin(); it != m_dActionSetRecords.end(); it++)
	{


		TAIDB_ActionSetRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dActionSetRecords.Clear();

	return true;
}
bool TAIDatabaseMgr::DeleteAllGoalSetData() // FUNCTION: SHH 0x1062bf90
{
	for (THash<TAIDB_GoalSetRecord*>::iterator it = m_dGoalSetRecords.begin(); it != m_dGoalSetRecords.end(); it++)
	{


		TAIDB_GoalSetRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dGoalSetRecords.Clear();

	return true;
}
bool TAIDatabaseMgr::DeleteAllGoalData() // FUNCTION: SHH 0x1062c0c0
{
	for (THash<TAIDB_GoalRecord*>::iterator it = m_dGoalRecords.begin(); it != m_dGoalRecords.end(); it++)
	{


		TAIDB_GoalRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}




	m_dGoalRecords.Clear();

	return true;
}
// Deletes the attribute sets. Characters keep their own copy of the values. Always returns true.
bool TAIDatabaseMgr::DeleteAllAttributeSetData() // FUNCTION: SHH 0x1062c1b0
{
	for (THash<TAIDB_AttributeSetRecord*>::iterator it = m_dAttributeSetRecords.begin(); it != m_dAttributeSetRecords.end(); it++)
	{



		TAIDB_AttributeSetRecord* pRecord = it.second();
		if (pRecord)
			delete pRecord;
	}



	m_dAttributeSetRecords.Clear();

	return true;
}

// Loads the activity sets of a file from ai\activitysets. A set whose name is already known is dropped.
bool TAIDatabaseMgr::LoadActivitySetData(const char* filename) // FUNCTION: SHH 0x1062c2a0
{
	TAIXMLActivitySetList activitySetList;
	bool bSuccess = DeserializeRecords(filename, "ai\\activitysets", "ActivitySetList", activitySetList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int iActivitySet = 0; iActivitySet < activitySetList.dActivitySets.Length(); iActivitySet++)
		{
			TAIXMLActivitySet& activitySet = activitySetList.dActivitySets[iActivitySet];
			TAIDB_ActivitySetRecord* pExisting = GetActivitySetRecord(*activitySet.setName);








			ASSERTMSG(!pExisting, TString("TAIDatabaseMgr::LoadActivitySetData(): The activity set \"%s\" already exists.", *activitySet.setName));

			TAIDB_ActivitySetRecord* pNewRec = new TAIDB_ActivitySetRecord(activitySet);
			ASSERTMSG(pNewRec, "AI: The activity set record could not be allocated.");

			pNewRec->activitySetID = TAITools::GetStringHash(*pNewRec->activitySetName);
			TAIDB_ActivitySetRecord* pTmp;
			if (!m_dActivitySetRecords.Find(pTmp, pNewRec->activitySetID))
				m_dActivitySetRecords.Insert(pNewRec->activitySetID, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;












}

// Loads the action sets of a file from ai\actionsets. A set whose name is already known is dropped.
bool TAIDatabaseMgr::LoadActionSetData(const char* filename) // FUNCTION: SHH 0x1062c5c0
{
	TAIXMLActionSetList actionSetList;
	bool bSuccess = DeserializeRecords(filename, "ai\\actionsets", "ActionSetList", actionSetList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int iActionSet = 0; iActionSet < actionSetList.dActionSets.Length(); iActionSet++)
		{
			TAIXMLActionSet& actionSet = actionSetList.dActionSets[iActionSet];
			unsigned int nHash = TAITools::GetStringHash(*actionSet.setName);
			TAIDB_ActionSetRecord* pExisting = GetActionSetRecord(nHash);










			ASSERTMSG(!pExisting, TString("TAIDatabaseMgr::LoadActionSetData(): The action set \"%s\" already exists.", *actionSet.setName));

			TAIDB_ActionSetRecord* pNewRec = new TAIDB_ActionSetRecord(actionSet);
			ASSERTMSG(pNewRec, "AI: The action set record could not be allocated.");

			pNewRec->actionSetID = nHash;
			TAIDB_ActionSetRecord* pTmp;
			if (!m_dActionSetRecords.Find(pTmp, pNewRec->actionSetID))
				m_dActionSetRecords.Insert(pNewRec->actionSetID, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;












}
// Loads the goal sets of a file from ai\goalsets. A set whose name is already known is silently dropped.
bool TAIDatabaseMgr::LoadGoalSetData(const char* filename) // FUNCTION: SHH 0x1062c8f0
{
	TAIXMLGoalSetList goalSetList;
	bool bSuccess = DeserializeRecords(filename, "ai\\goalsets", "GoalSetList", goalSetList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int iGoalSet = 0; iGoalSet < goalSetList.dGoalSets.Length(); iGoalSet++)
		{
			TAIXMLGoalSet& goalSet = goalSetList.dGoalSets[iGoalSet];






			TAIDB_GoalSetRecord* pNewRec = new TAIDB_GoalSetRecord(goalSet);
			ASSERTMSG(pNewRec, "AI: The goal set record could not be allocated.");

			pNewRec->goalSetID = TAITools::GetStringHash(*pNewRec->goalSetName);
			TAIDB_GoalSetRecord* pTmp;
			if (!m_dGoalSetRecords.Find(pTmp, pNewRec->goalSetID))
				m_dGoalSetRecords.Insert(pNewRec->goalSetID, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;













}

// Loads activity settings from ai\activities. The first record for an activity type wins.
bool TAIDatabaseMgr::LoadActivityData(const char* filename) // FUNCTION: SHH 0x1062cb50
{



	TAIXMLActivityList activityList;
	bool bSuccess = DeserializeRecords(filename, "ai\\activities", "ActivityList", activityList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);

	if (bSuccess)
	{


		for (int i = 0; i < activityList.dActivities.Length(); i++)
		{
			TAIXMLActivity& xmlData = activityList.dActivities.At(i);
			TAIDB_ActivityRecord* pNewRec = new TAIDB_ActivityRecord(xmlData);

			ASSERTMSG(pNewRec, "AI: The activity record could not be allocated.");



			TAIDB_ActivityRecord* pOldRec;
			if (!m_dActivityRecords.Find(pOldRec, pNewRec->eActivity))

				m_dActivityRecords.Insert(pNewRec->eActivity, pNewRec);

			else



				delete pNewRec;

		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");

	return bSuccess;
}
// Loads goal settings from ai\goals. The first record for a goal type wins.
bool TAIDatabaseMgr::LoadGoalData(const char* filename) // FUNCTION: SHH 0x1062cdc0
{
	TAIXMLGoalList goalList;
	bool bSuccess = DeserializeRecords(filename, "ai\\goals", "GoalList", goalList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int i = 0; i < goalList.dGoals.Length(); i++)
		{
			TAIXMLGoal& xmlRecord = goalList.dGoals.At(i);






			TAIDB_GoalRecord* pNewRec = new TAIDB_GoalRecord(xmlRecord);
			ASSERTMSG(pNewRec, "AI: The goal record could not be allocated.");

			TAIDB_GoalRecord* pOldRec;
			if (!m_dGoalRecords.Find(pOldRec, pNewRec->eGoalType))
				m_dGoalRecords.Insert(pNewRec->eGoalType, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;









}
// Loads the AI constants, such as the aggression levels, from ai\constants. Only one such file is expected.
bool TAIDatabaseMgr::LoadConstantsData(const char* filename) // FUNCTION: SHH 0x1062d000
{


	ASSERTMSG(!m_pConstantsRecord, "TAIDatabase: The constants record has already been created.");

	m_pConstantsRecord = TGCoreInterface::GetGCoreInterface()->AI_AllocateConstantsRecord();
	ASSERTMSG(m_pConstantsRecord, "TAIDatabase: The constants record could not be allocated.");



	bool bSuccess = DeserializeRecords(filename, "ai\\constants", "Constants", *m_pConstantsRecord);

	return bSuccess;
}
// Loads action settings from ai\actions. The first record for an action type wins.
bool TAIDatabaseMgr::LoadActionData(const char* filename) // FUNCTION: SHH 0x1062d160
{
	TAIXMLActionList actionList;
	bool bSuccess = DeserializeRecords(filename, "ai\\actions", "ActionList", actionList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int i = 0; i < actionList.dActions.Length(); i++)
		{
			TAIXMLAction& xmlData = actionList.dActions.At(i);






			TAIDB_ActionRecord* pNewRec = new TAIDB_ActionRecord(xmlData);
			ASSERTMSG(pNewRec, "AI: The action record could not be allocated.");

			TAIDB_ActionRecord* pOldRec;
			if (!m_dActionRecords.Find(pOldRec, pNewRec->eActionType))
				m_dActionRecords.Insert(pNewRec->eActionType, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;









}
// Loads character attribute sets from ai\attributes. A set whose name is already known is dropped.
bool TAIDatabaseMgr::LoadAttributeSetData(const char* filename) // FUNCTION: SHH 0x1062d390
{


	TAIXMLAttributeSetList* pAttribSetList = TGCoreInterface::GetGCoreInterface()->AI_AllocateAttributeXmlTemplate();
	if (!pAttribSetList)
	{
		ASSERTMSG(0, "TAIDatabaseMgr::LoadAttributeSetData(): Failed to allocate AttributeSet XML .");
		return false;
	}





	TAIXMLActionList actionList; // R36: unused local retained in retail frame
	bool bSuccess = DeserializeRecords(filename, "ai\\attributes", "AttributeSetList", *pAttribSetList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);

	if (bSuccess)
	{


		for (int iAttribSet = 0; iAttribSet < pAttribSetList->GetNumAttribSets(); iAttribSet++)
		{
			TAIDB_AttributeSetRecord* pNewRec = TGCoreInterface::GetGCoreInterface()->AI_AllocateAttributeDBRecord();
			TAIDB_AttributeSetRecord* pRec = pAttribSetList->GetRecordByIndex(iAttribSet);
			if (pRec)
			{
				pNewRec->CopyFrom(*pRec);
			}


			pNewRec->attribSetID = TAITools::GetStringHash(pNewRec->attribSetName.GetBufPtr());
			ASSERTMSG(pNewRec, "AI: The attribute set record could not be allocated.");







			TAIDB_AttributeSetRecord* pTmp;
			if (!m_dAttributeSetRecords.Find(pTmp, pNewRec->attribSetID))
			{
				m_dAttributeSetRecords.Insert(pNewRec->attribSetID, pNewRec);
			}
			else
			{
				delete pNewRec;
			}
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	delete pAttribSetList;
	return bSuccess;
}
// Loads stimulus settings from ai\stimuli. The first record for a stimulus type wins.
bool TAIDatabaseMgr::LoadStimulusData(const char* filename) // FUNCTION: SHH 0x1062d6a0
{
	TAIXMLStimulusList stimulusList;
	bool bSuccess = DeserializeRecords(filename, "ai\\stimuli", "StimulusList", stimulusList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int i = 0; i < stimulusList.dStimuli.Length(); i++)
		{
			TAIXMLStimulusType& xmlData = stimulusList.dStimuli.At(i);






			TAIDB_StimulusRecord* pNewRec = new TAIDB_StimulusRecord(xmlData);
			ASSERTMSG(pNewRec, "AI: The stimulus record could not be allocated.");

			TAIDB_StimulusRecord* pOldRec;
			if (!m_dStimulusRecords.Find(pOldRec, pNewRec->eStimulusType))
				m_dStimulusRecords.Insert(pNewRec->eStimulusType, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;









}
// Loads sensor settings from ai\sensors. The first record for a sensor type wins.
bool TAIDatabaseMgr::LoadSensorData(const char* filename) // FUNCTION: SHH 0x1062d8c0
{
	TAIXMLSensorList sensorList;
	bool bSuccess = DeserializeRecords(filename, "ai\\sensors", "SensorList", sensorList);

	Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
	if (bSuccess)
	{
		for (int i = 0; i < sensorList.dSensors.Length(); i++)
		{
			TAIXMLSensor& xmlData = sensorList.dSensors.At(i);






			TAIDB_SensorRecord* pNewRec = new TAIDB_SensorRecord(xmlData);
			ASSERTMSG(pNewRec, "AI: The sensor record could not be allocated.");

			TAIDB_SensorRecord* pOldRec = 0;
			if (!m_dSensorRecords.Find(pOldRec, pNewRec->eSensorType))
				m_dSensorRecords.Insert(pNewRec->eSensorType, pNewRec);
			else
				delete pNewRec;
		}
	}

	Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	return bSuccess;









}
// Loads the nav mesh flags from the surface property manager, or from the gameinfo file if there is none.
bool TAIDatabaseMgr::LoadNavMeshFlagData(const char* filename) // FUNCTION: SHH 0x1062db00
{


	ASSERTMSG(!m_pNavMeshFlagsRecord, "TAIDatabase: The navmesh flags record has already been created.");
	m_pNavMeshFlagsRecord = new TAIDB_NavMeshFlagsRecord;
	ASSERTMSG(m_pNavMeshFlagsRecord, "TAIDatabase: The constants record could not be allocated.");




	bool bSuccess = false;
	if (TSurfaceEdgePropertyManager::GetInstance())
	{

		const TSurfaceEdgePropertyManager::TPropertyGroupList& groupList = TSurfaceEdgePropertyManager::GetInstance()->GetNavMeshProps();

		bSuccess = m_pNavMeshFlagsRecord->LoadFromGroupList(groupList);
	}
	else
	{
		bSuccess = DeserializeRecords(filename, "gameinfo", "NavPropList", *m_pNavMeshFlagsRecord);
	}

	return bSuccess;
}
// Takes over the face and edge flags and the barred character classes. Barring any class also bars class 0.
bool TAIDB_NavMeshFlagsRecord::LoadFromGroupList(const TSurfaceEdgePropertyManager::TPropertyGroupList& groupList) // FUNCTION: SHH 0x1062dcc0
{
	TXMLNavmeshFacePropGroup propGroupFaces;
	TXMLNavmeshFacePropGroup propGroupChars;
	TXMLNavmeshEdgePropGroup propGroupEdges;


	for (unsigned int iGrp = 0, n = groupList.m_dGroups.Length(); iGrp < n; ++iGrp)
	{
		if (!groupList.m_dGroups[iGrp])
			continue;

		const TBasePropertyGroup& group = *groupList.m_dGroups[iGrp];

		if (group.m_name == TIDStringLiteral("Nav Face Properties"))
		{
			for (unsigned int iProp = 0, nProp = group.m_properties.Length(); iProp < nProp; ++iProp)
			{
				TXMLNavmeshFacePropFlag& facePropFlag = propGroupFaces.dFaceFlags.AddAndGet(TXMLNavmeshFacePropFlag());
				facePropFlag.flagName = group.m_properties[iProp]->m_name;
			}
		}
		else if (group.m_name == TIDStringLiteral("Disallow Characters"))
		{
			for (unsigned int iProp = 0, nProp = group.m_properties.Length(); iProp < nProp; ++iProp)
			{
				TXMLNavmeshFacePropFlag& facePropFlag = propGroupChars.dFaceFlags.AddAndGet(TXMLNavmeshFacePropFlag());
				facePropFlag.flagName = group.m_properties[iProp]->m_name;
			}
		}
		else if (group.m_name == TIDStringLiteral("Nav Edge Properties"))
		{
			for (unsigned int iProp = 0, nProp = group.m_properties.Length(); iProp < nProp; ++iProp)
			{
				TXMLNavmeshEdgePropFlag& edgePropFlag = propGroupEdges.dEdgeFlags.AddAndGet(TXMLNavmeshEdgePropFlag());
				edgePropFlag.flagName = group.m_properties[iProp]->m_name;
			}
		}
	}



	for (unsigned int iFlag = 0; iFlag < (unsigned int)propGroupFaces.dFaceFlags.Length(); ++iFlag)
	{
		m_dFaceFlagNames.Add(propGroupFaces.dFaceFlags.At(iFlag).flagName);
	}

	for (unsigned int iFlag = 0; iFlag < (unsigned int)propGroupChars.dFaceFlags.Length(); ++iFlag)
	{
		for (unsigned int iTestClass = 0; iTestClass < (unsigned int)TAITools::GetNumCharacterClasses(); ++iTestClass)
		{
			TIDString idCharClass(TAITools::CharClassNameFromEnum((EAICharClass)iTestClass));
			if (idCharClass == propGroupChars.dFaceFlags[iFlag].flagName)
			{
				m_dDisallowCharacterBits.Set(iTestClass, 0);

				break;
			}
		}
	}

	for (unsigned int iFlag = 0; iFlag < (unsigned int)propGroupEdges.dEdgeFlags.Length(); ++iFlag)
	{
		m_dEdgeFlagNames.Add(propGroupEdges.dEdgeFlags.At(iFlag).flagName);
	}

	return true;
}
// Returns the settings of a stimulus type, or NULL if none were loaded.
TAIDB_StimulusRecord* TAIDatabaseMgr::GetStimulusRecord(EAIStimulusType eStimType) // FUNCTION: SHH 0x1062e560
{


	TAIDB_StimulusRecord* pStimRec;
	if (m_dStimulusRecords.Find(pStimRec, eStimType))
	{
		return pStimRec;
	}



	return 0;
}
// Returns the settings of an action type, or NULL if none were loaded.
TAIDB_ActionRecord* TAIDatabaseMgr::GetActionRecord(EAIActionType eAction) // FUNCTION: SHH 0x1062e590
{


	TAIDB_ActionRecord* pActionRec;
	if (m_dActionRecords.Find(pActionRec, eAction))
	{
		return pActionRec;
	}



	return 0;
}

// Returns the settings of a sensor type, or NULL if none were loaded.
TAIDB_SensorRecord* TAIDatabaseMgr::GetSensorRecord(EAISensorType eSensorType) // FUNCTION: SHH 0x1062e5c0
{


	TAIDB_SensorRecord* pSensorRec;
	if (m_dSensorRecords.Find(pSensorRec, eSensorType))
	{
		return pSensorRec;
	}



	return 0;
}
// Returns the action set with this name hash, or NULL if there is none.
TAIDB_ActionSetRecord* TAIDatabaseMgr::GetActionSetRecord(unsigned int actionSetID) // FUNCTION: SHH 0x1062e5f0
{


	TAIDB_ActionSetRecord* pActionSetRec;
	if (m_dActionSetRecords.Find(pActionSetRec, actionSetID))
	{
		return pActionSetRec;
	}



	return 0;
}
// Returns the activity set with this name hash, or NULL if there is none.
TAIDB_ActivitySetRecord* TAIDatabaseMgr::GetActivitySetRecord(unsigned int activitySetID) // FUNCTION: SHH 0x1062e620
{


	TAIDB_ActivitySetRecord* pActivitySetRec;
	if (m_dActivitySetRecords.Find(pActivitySetRec, activitySetID))
	{
		return pActivitySetRec;
	}



	return 0;
}

// Returns the settings of a goal type, or NULL if none were loaded.
TAIDB_GoalRecord* TAIDatabaseMgr::GetGoalRecord(EAIGoalType eGoalType) // FUNCTION: SHH 0x1062e660
{


	TAIDB_GoalRecord* pGoalRec;
	if (m_dGoalRecords.Find(pGoalRec, eGoalType))
	{
		return pGoalRec;
	}



	return 0;
}
// Returns the settings of an activity type, or NULL if none were loaded.
TAIDB_ActivityRecord* TAIDatabaseMgr::GetActivityRecord(EAIActivityType eActivityType) // FUNCTION: SHH 0x1062e6a0
{


	TAIDB_ActivityRecord* pActivityRec;
	if (m_dActivityRecords.Find(pActivityRec, eActivityType))
	{
		return pActivityRec;
	}



	return 0;
}

// Returns the goal set with this name hash, or NULL if there is none.
TAIDB_GoalSetRecord* TAIDatabaseMgr::GetGoalSetRecord(unsigned int goalSetID) // FUNCTION: SHH 0x1062e6e0
{


	TAIDB_GoalSetRecord* pRecord;
	if (m_dGoalSetRecords.Find(pRecord, goalSetID))
	{
		return pRecord;
	}



	return 0;
}
// Returns the attribute set with this name hash, or NULL if there is none.
TAIDB_AttributeSetRecord* TAIDatabaseMgr::GetAttributeSetRecord(unsigned int attribSetID) // FUNCTION: SHH 0x1062e720
{


	TAIDB_AttributeSetRecord* pRecord;
	if (m_dAttributeSetRecords.Find(pRecord, attribSetID))
	{
		return pRecord;
	}



	return 0;
}
// Returns the attribute set with this name, or NULL if there is none.
TAIDB_AttributeSetRecord* TAIDatabaseMgr::GetAttributeSetRecord(const char* attribSetName) // FUNCTION: SHH 0x1062e760
{
	return GetAttributeSetRecord(TAITools::GetStringHash(attribSetName));


}
// Returns the action set with this name, or NULL if there is none.
TAIDB_ActionSetRecord* TAIDatabaseMgr::GetActionSetRecord(const char* actionSetName) // FUNCTION: SHH 0x1062e790
{
	return GetActionSetRecord(TAITools::GetStringHash(actionSetName));


}
// Returns the goal set with this name, or NULL if there is none.
TAIDB_GoalSetRecord* TAIDatabaseMgr::GetGoalSetRecord(const char* goalSetName) // FUNCTION: SHH 0x1062e7c0
{
	return GetGoalSetRecord(TAITools::GetStringHash(goalSetName));


}
// Returns the activity set with this name, or NULL if there is none.
TAIDB_ActivitySetRecord* TAIDatabaseMgr::GetActivitySetRecord(const char* activitySetName) // FUNCTION: SHH 0x1062e7f0
{
	return GetActivitySetRecord(TAITools::GetStringHash(activitySetName));


}
// Adds an object to tell when the AI data has been reloaded. Adding it twice has no effect.
void TAIDatabaseMgr::RegisterNotifyOnRefresh(TAIObjectBase* pObjectBase) // FUNCTION: SHH 0x1062e820
{

	if (!s_dNotifyOnRefresh.Contains(pObjectBase))
	{
		s_dNotifyOnRefresh.Add(pObjectBase);
	}

}
// Stops telling an object about reloads of the AI data. An object that is not on the list is ignored.
void TAIDatabaseMgr::UnRegisterNotifyOnRefresh(TAIObjectBase* pObjectBase) // FUNCTION: SHH 0x1062e850
{

	int iIndex;
	if (s_dNotifyOnRefresh.FindItem(pObjectBase, iIndex))
	{

		s_dNotifyOnRefresh.Erase(s_dNotifyOnRefresh.Begin() + iIndex);
	}
}
// After a reload: gives each AI the new values of its attribute set, then notifies the registered objects.
void TAIDatabaseMgr::SendRefreshNotifications() // FUNCTION: SHH 0x1062e8a0
{



	TArray<TAI*>* pdList = TAIMgr::GetRegisteredAIList();
	if (pdList)
	{
		for (unsigned int iAI = 0; iAI < (unsigned int)pdList->Length(); ++iAI)
		{
			TAI* pAI = pdList->At(iAI);


			TAIDB_AttributeSetRecord* pAttribsDB = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(pAI->GetAttributes()->Get_AttributeSetID());

			if (pAttribsDB)
			{
				pAI->GetAttributes()->SynchToAttribRecord(pAttribsDB);
			}
		}
	}




	for (unsigned int iNotify = 0; iNotify < (unsigned int)s_dNotifyOnRefresh.Length(); ++iNotify)
	{
		TAIObjectBase* pObject = s_dNotifyOnRefresh.At(iNotify);
		if (pObject)
		{
			pObject->NotifyDatabaseRefreshed();
		}
	}

}




// Reads one XML file of the AI database into xmlData. Uses the binary version if binary XML is enabled and the
// file exists. Returns false if there is no such file or it cannot be parsed.
template <class T>
bool TAIDatabaseMgr::DeserializeRecords(const char* szFilename, const char* szDirName, const char* szRootName, T& xmlData)
{
	TString path("%s\\%s", szDirName, szFilename);
	TFileName fullFilename(path, LOWERCASE);
	fullFilename.SetExt("xml");

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(fullFilename, RESOURCETYPE_BINARY_XML))
	{

		IStandard->base.pIF->pRes->PreCache(fullFilename, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(fullFilename, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fullFilename, RESOURCETYPE_XML, 0);
	}
	else
	{
		return false;
	}
	if (!TXMLDataLoader::XML_Deserialize(szRootName, xmlData, fullFilename, true))
		return false;
	return true;
}

// FUNCTION: SHH 0x10630ac0 ??0TXMLCustomFieldContainer@@QAE@XZ // Verify the implicit custom-field container constructor.
// FUNCTION: SHH 0x10631350 ??Eiterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x106313c0 ??Eiterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631430 ??Eiterator@?$THash@PAUTAIDB_ActionRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x106314a0 ??Eiterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631510 ??Eiterator@?$THash@PAUTAIDB_SensorRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631580 ??Eiterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x106315f0 ??Eiterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631660 ??Eiterator@?$THash@PAUTAIDB_GoalRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x106316d0 ??Eiterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x10631790 ??Eiterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x106318b0 ??Eiterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x106319d0 ??Eiterator@?$THash@PAUTAIDB_ActionRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631af0 ??Eiterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631c10 ??Eiterator@?$THash@PAUTAIDB_SensorRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631d30 ??Eiterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631e50 ??Eiterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10631f70 ??Eiterator@?$THash@PAUTAIDB_GoalRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10632090 ??Eiterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10632160 ?Clear@?$TArray@PAUTAIObjectBase@@@@QAEXXZ
// FUNCTION: SHH 0x106321e0 ?Add@?$TArray@PAUTAIObjectBase@@@@QAEHABQAUTAIObjectBase@@@Z
// FUNCTION: SHH 0x10632340 ?Contains@?$TArray@PAUTAIObjectBase@@@@QBE_NABQAUTAIObjectBase@@@Z
// FUNCTION: SHH 0x106323a0 ?FindItem@?$TArray@PAUTAIObjectBase@@@@QBE_NABQAUTAIObjectBase@@AAH@Z
// FUNCTION: SHH 0x106385d0 ?At@?$TArray@PAUTAIObjectBase@@@@QAEAAPAUTAIObjectBase@@H@Z
// FUNCTION: SHH 0x106386c0 ?Erase@?$TArray@PAUTAIObjectBase@@@@QAEXPAPAUTAIObjectBase@@0@Z
// FUNCTION: SHH 0x106387a0 ?Expand@?$TArray@PAUTAIObjectBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10638840 ?MoveToNewBuffer@?$TArray@PAUTAIObjectBase@@@@AAEXXZ
// FUNCTION: SHH 0x1063a870 ?At@?$TArray@PAUTBaseProperty@@@@QBEABQAUTBaseProperty@@H@Z
// FUNCTION: SHH 0x1063a960 ?At@?$TArray@PAUTBasePropertyGroup@@@@QBEABQAUTBasePropertyGroup@@H@Z
// FUNCTION: SHH 0x10645d00 ?SetAllocLength@?$TArray@PAUTAIObjectBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10645eb0 ?Allocate@?$TArray@PAUTAIObjectBase@@@@CAPAPAUTAIObjectBase@@H@Z
// FUNCTION: SHH 0x1066d460 ??0?$TArray@PAUTAIObjectBase@@@@QAE@XZ
// FUNCTION: SHH 0x1066d4e0 ?OnHeapSwitch@?$TArray@PAUTAIObjectBase@@@@UAEXXZ
// FUNCTION: SHH 0x1066d520 ?OnHeapReset@?$TArray@PAUTAIObjectBase@@@@UAEXXZ
// FUNCTION: SHH 0x1066d5e0 ??_G?$TArray@PAUTAIObjectBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1066d620 ??1?$TArray@PAUTAIObjectBase@@@@UAE@XZ




































// FUNCTION: SHH 0x10631740 ??0iterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10631860 ??0iterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10631980 ??0iterator@?$THash@PAUTAIDB_ActionRecord@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10631aa0 ??0iterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10631bc0 ??0iterator@?$THash@PAUTAIDB_SensorRecord@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10631ce0 ??0iterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10631e00 ??0iterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10631f20 ??0iterator@?$THash@PAUTAIDB_GoalRecord@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10632410 ??0?$TArray@UTXMLNavmeshFacePropFlag@@@@QAE@XZ

// FUNCTION: SHH 0x10632490 ??1?$TArray@UTXMLNavmeshFacePropFlag@@@@UAE@XZ

// FUNCTION: SHH 0x10632590 ?OnHeapSwitch@?$TArray@UTXMLNavmeshFacePropFlag@@@@UAEXXZ

// FUNCTION: SHH 0x106325d0 ?OnHeapReset@?$TArray@UTXMLNavmeshFacePropFlag@@@@UAEXXZ

// FUNCTION: SHH 0x106326a0 ??0?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAE@XZ

// FUNCTION: SHH 0x10632720 ??1?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAE@XZ

// FUNCTION: SHH 0x10632820 ?OnHeapSwitch@?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAEXXZ

// FUNCTION: SHH 0x10632860 ?OnHeapReset@?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAEXXZ

// FUNCTION: SHH 0x10632930 ??1?$TArray@UTAIXMLStimulusType@@@@UAE@XZ

// FUNCTION: SHH 0x10632a30 ?OnHeapSwitch@?$TArray@UTAIXMLStimulusType@@@@UAEXXZ

// FUNCTION: SHH 0x10632a70 ?OnHeapReset@?$TArray@UTAIXMLStimulusType@@@@UAEXXZ

// FUNCTION: SHH 0x10632b40 ??1?$TArray@UTAIXMLAttributeSetStanceData@@@@UAE@XZ

// FUNCTION: SHH 0x10632c40 ?OnHeapSwitch@?$TArray@UTAIXMLAttributeSetStanceData@@@@UAEXXZ

// FUNCTION: SHH 0x10632c80 ?OnHeapReset@?$TArray@UTAIXMLAttributeSetStanceData@@@@UAEXXZ

// FUNCTION: SHH 0x10632d50 ??1?$TArray@UTAIXMLActionSet@@@@UAE@XZ

// FUNCTION: SHH 0x10632e50 ?OnHeapSwitch@?$TArray@UTAIXMLActionSet@@@@UAEXXZ

// FUNCTION: SHH 0x10632e90 ?OnHeapReset@?$TArray@UTAIXMLActionSet@@@@UAEXXZ

// FUNCTION: SHH 0x10632f60 ??1?$TArray@UTAIXMLGoalSet@@@@UAE@XZ

// FUNCTION: SHH 0x10633060 ?OnHeapSwitch@?$TArray@UTAIXMLGoalSet@@@@UAEXXZ

// FUNCTION: SHH 0x106330a0 ?OnHeapReset@?$TArray@UTAIXMLGoalSet@@@@UAEXXZ

// FUNCTION: SHH 0x10633170 ??1?$TArray@UTAIXMLAction@@@@UAE@XZ

// FUNCTION: SHH 0x10633270 ?OnHeapSwitch@?$TArray@UTAIXMLAction@@@@UAEXXZ

// FUNCTION: SHH 0x106332b0 ?OnHeapReset@?$TArray@UTAIXMLAction@@@@UAEXXZ

// FUNCTION: SHH 0x10633380 ??1?$TArray@UTAIXMLUseSensor@@@@UAE@XZ

// FUNCTION: SHH 0x10633480 ?OnHeapSwitch@?$TArray@UTAIXMLUseSensor@@@@UAEXXZ

// FUNCTION: SHH 0x106334c0 ?OnHeapReset@?$TArray@UTAIXMLUseSensor@@@@UAEXXZ

// FUNCTION: SHH 0x10633590 ??1?$TArray@UTAIXMLGoal@@@@UAE@XZ

// FUNCTION: SHH 0x10633690 ?OnHeapSwitch@?$TArray@UTAIXMLGoal@@@@UAEXXZ

// FUNCTION: SHH 0x106336d0 ?OnHeapReset@?$TArray@UTAIXMLGoal@@@@UAEXXZ

// FUNCTION: SHH 0x106337a0 ??1?$TArray@UTAIXMLSensor@@@@UAE@XZ

// FUNCTION: SHH 0x106338a0 ?OnHeapSwitch@?$TArray@UTAIXMLSensor@@@@UAEXXZ

// FUNCTION: SHH 0x106338e0 ?OnHeapReset@?$TArray@UTAIXMLSensor@@@@UAEXXZ

// FUNCTION: SHH 0x106339b0 ??0?$TArray@UTAIXMLActivitySet@@@@QAE@XZ

// FUNCTION: SHH 0x10633a30 ??1?$TArray@UTAIXMLActivitySet@@@@UAE@XZ

// FUNCTION: SHH 0x10633b30 ?OnHeapSwitch@?$TArray@UTAIXMLActivitySet@@@@UAEXXZ

// FUNCTION: SHH 0x10633b70 ?OnHeapReset@?$TArray@UTAIXMLActivitySet@@@@UAEXXZ

// FUNCTION: SHH 0x10633c40 ??1?$TArray@UTAIXMLActivity@@@@UAE@XZ

// FUNCTION: SHH 0x10633d40 ?OnHeapSwitch@?$TArray@UTAIXMLActivity@@@@UAEXXZ

// FUNCTION: SHH 0x10633d80 ?OnHeapReset@?$TArray@UTAIXMLActivity@@@@UAEXXZ

// FUNCTION: SHH 0x10634a70 ??1?$THash@PAUTAIDB_ActionRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10634ac0 ?SetDivisor@?$THash@PAUTAIDB_ActionRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10634ca0 ?Insert@?$THash@PAUTAIDB_ActionRecord@@@@QAE_NIPAUTAIDB_ActionRecord@@@Z

// FUNCTION: SHH 0x10634dc0 ?Clear@?$THash@PAUTAIDB_ActionRecord@@@@QAEXXZ

// FUNCTION: SHH 0x10634e60 ??1?$THash@PAUTAIDB_StimulusRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10634eb0 ?SetDivisor@?$THash@PAUTAIDB_StimulusRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10635090 ?Insert@?$THash@PAUTAIDB_StimulusRecord@@@@QAE_NIPAUTAIDB_StimulusRecord@@@Z

// FUNCTION: SHH 0x106351b0 ?Clear@?$THash@PAUTAIDB_StimulusRecord@@@@QAEXXZ

// FUNCTION: SHH 0x10635250 ??1?$THash@PAUTAIDB_SensorRecord@@@@QAE@XZ

// FUNCTION: SHH 0x106352a0 ?SetDivisor@?$THash@PAUTAIDB_SensorRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10635480 ?Insert@?$THash@PAUTAIDB_SensorRecord@@@@QAE_NIPAUTAIDB_SensorRecord@@@Z

// FUNCTION: SHH 0x106355a0 ?Clear@?$THash@PAUTAIDB_SensorRecord@@@@QAEXXZ

// FUNCTION: SHH 0x10635640 ??1?$THash@PAUTAIDB_ActionSetRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10635690 ?SetDivisor@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10635870 ?Insert@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE_NIPAUTAIDB_ActionSetRecord@@@Z

// FUNCTION: SHH 0x10635990 ?Clear@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEXXZ

// FUNCTION: SHH 0x10635a30 ??1?$THash@PAUTAIDB_GoalRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10635a80 ?SetDivisor@?$THash@PAUTAIDB_GoalRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10635c60 ?Insert@?$THash@PAUTAIDB_GoalRecord@@@@QAE_NIPAUTAIDB_GoalRecord@@@Z

// FUNCTION: SHH 0x10635d80 ?Clear@?$THash@PAUTAIDB_GoalRecord@@@@QAEXXZ

// FUNCTION: SHH 0x10635e20 ??1?$THash@PAUTAIDB_GoalSetRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10635e70 ?SetDivisor@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10636050 ?Insert@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE_NIPAUTAIDB_GoalSetRecord@@@Z

// FUNCTION: SHH 0x10636170 ?Clear@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEXXZ

// FUNCTION: SHH 0x10636600 ??1?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10636650 ?SetDivisor@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10636830 ?Insert@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE_NIPAUTAIDB_ActivitySetRecord@@@Z

// FUNCTION: SHH 0x10636950 ?Clear@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEXXZ

// FUNCTION: SHH 0x106369f0 ??1?$THash@PAUTAIDB_ActivityRecord@@@@QAE@XZ

// FUNCTION: SHH 0x10636a40 ?SetDivisor@?$THash@PAUTAIDB_ActivityRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10636c20 ?Insert@?$THash@PAUTAIDB_ActivityRecord@@@@QAE_NIPAUTAIDB_ActivityRecord@@@Z

// FUNCTION: SHH 0x10636d40 ?Clear@?$THash@PAUTAIDB_ActivityRecord@@@@QAEXXZ

// FUNCTION: SHH 0x106388f0 ?At@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEAAUTXMLNavmeshFacePropFlag@@H@Z

// FUNCTION: SHH 0x106389e0 ?Add@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEHABUTXMLNavmeshFacePropFlag@@@Z

// FUNCTION: SHH 0x10638b90 ??$Destroy@PAUTXMLNavmeshFacePropFlag@@@opt@@YAXPAUTXMLNavmeshFacePropFlag@@0@Z

// FUNCTION: SHH 0x10638bf0 ?At@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEAAUTXMLNavmeshEdgePropFlag@@H@Z

// FUNCTION: SHH 0x10638ce0 ?Add@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEHABUTXMLNavmeshEdgePropFlag@@@Z

// FUNCTION: SHH 0x10638e90 ??$Destroy@PAUTXMLNavmeshEdgePropFlag@@@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@0@Z

// FUNCTION: SHH 0x10638ef0 ?At@?$TArray@UTAIXMLStimulusType@@@@QAEAAUTAIXMLStimulusType@@H@Z

// FUNCTION: SHH 0x10638ff0 ??$Destroy@PAUTAIXMLStimulusType@@@opt@@YAXPAUTAIXMLStimulusType@@0@Z

// FUNCTION: SHH 0x10639050 ??$Destroy@PAUTAIXMLAttributeSetStanceData@@@opt@@YAXPAUTAIXMLAttributeSetStanceData@@0@Z

// FUNCTION: SHH 0x10639100 ?At@?$TArray@UTAIXMLActionSetEntry@@@@QAEAAUTAIXMLActionSetEntry@@H@Z

// FUNCTION: SHH 0x106391f0 ?At@?$TArray@UTAIXMLActionSet@@@@QAEAAUTAIXMLActionSet@@H@Z

// FUNCTION: SHH 0x106392e0 ??$Destroy@PAUTAIXMLActionSet@@@opt@@YAXPAUTAIXMLActionSet@@0@Z

// FUNCTION: SHH 0x10639390 ??1?$TArray@UTAIXMLActionSetEntry@@@@UAE@XZ

// FUNCTION: SHH 0x10639490 ?OnHeapSwitch@?$TArray@UTAIXMLActionSetEntry@@@@UAEXXZ

// FUNCTION: SHH 0x106394d0 ?OnHeapReset@?$TArray@UTAIXMLActionSetEntry@@@@UAEXXZ

// FUNCTION: SHH 0x106395e0 ??$Destroy@PAUTAIXMLActionSetEntry@@@opt@@YAXPAUTAIXMLActionSetEntry@@0@Z

// FUNCTION: SHH 0x10639640 ?At@?$TArray@UTAIXMLGoalSetEntry@@@@QAEAAUTAIXMLGoalSetEntry@@H@Z

// FUNCTION: SHH 0x10639730 ?At@?$TArray@UTAIXMLGoalSet@@@@QAEAAUTAIXMLGoalSet@@H@Z

// FUNCTION: SHH 0x10639820 ??$Destroy@PAUTAIXMLGoalSet@@@opt@@YAXPAUTAIXMLGoalSet@@0@Z

// FUNCTION: SHH 0x106398d0 ??1?$TArray@UTAIXMLGoalSetEntry@@@@UAE@XZ

// FUNCTION: SHH 0x106399d0 ?OnHeapSwitch@?$TArray@UTAIXMLGoalSetEntry@@@@UAEXXZ

// FUNCTION: SHH 0x10639a10 ?OnHeapReset@?$TArray@UTAIXMLGoalSetEntry@@@@UAEXXZ

// FUNCTION: SHH 0x10639b20 ??$Destroy@PAUTAIXMLGoalSetEntry@@@opt@@YAXPAUTAIXMLGoalSetEntry@@0@Z

// FUNCTION: SHH 0x10639b80 ?At@?$TArray@UTAIXMLAction@@@@QAEAAUTAIXMLAction@@H@Z

// FUNCTION: SHH 0x10639c80 ??$Destroy@PAUTAIXMLAction@@@opt@@YAXPAUTAIXMLAction@@0@Z

// FUNCTION: SHH 0x10639ce0 ?At@?$TArray@UTAIXMLUseSensor@@@@QAEAAUTAIXMLUseSensor@@H@Z

// FUNCTION: SHH 0x10639dd0 ??$Destroy@PAUTAIXMLUseSensor@@@opt@@YAXPAUTAIXMLUseSensor@@0@Z

// FUNCTION: SHH 0x10639e30 ?At@?$TArray@UTAIXMLGoal@@@@QAEAAUTAIXMLGoal@@H@Z

// FUNCTION: SHH 0x10639f30 ??$Destroy@PAUTAIXMLGoal@@@opt@@YAXPAUTAIXMLGoal@@0@Z

// FUNCTION: SHH 0x10639f90 ?At@?$TArray@UTAIXMLSensorStimulusType@@@@QAEAAUTAIXMLSensorStimulusType@@H@Z

// FUNCTION: SHH 0x1063a080 ?At@?$TArray@UTAIXMLSensor@@@@QAEAAUTAIXMLSensor@@H@Z

// FUNCTION: SHH 0x1063a180 ??$Destroy@PAUTAIXMLSensor@@@opt@@YAXPAUTAIXMLSensor@@0@Z

// FUNCTION: SHH 0x1063a1e0 ?At@?$TArray@UTAIXMLActivitySetEntry@@@@QAEAAUTAIXMLActivitySetEntry@@H@Z

// FUNCTION: SHH 0x1063a2d0 ?At@?$TArray@UTAIXMLActivitySet@@@@QAEAAUTAIXMLActivitySet@@H@Z

// FUNCTION: SHH 0x1063a3c0 ??$Destroy@PAUTAIXMLActivitySet@@@opt@@YAXPAUTAIXMLActivitySet@@0@Z

// FUNCTION: SHH 0x1063a470 ??1?$TArray@UTAIXMLActivitySetEntry@@@@UAE@XZ

// FUNCTION: SHH 0x1063a570 ?OnHeapSwitch@?$TArray@UTAIXMLActivitySetEntry@@@@UAEXXZ

// FUNCTION: SHH 0x1063a5b0 ?OnHeapReset@?$TArray@UTAIXMLActivitySetEntry@@@@UAEXXZ

// FUNCTION: SHH 0x1063a6c0 ??$Destroy@PAUTAIXMLActivitySetEntry@@@opt@@YAXPAUTAIXMLActivitySetEntry@@0@Z

// FUNCTION: SHH 0x1063a720 ?At@?$TArray@UTAIXMLActivity@@@@QAEAAUTAIXMLActivity@@H@Z

// FUNCTION: SHH 0x1063a810 ??$Destroy@PAUTAIXMLActivity@@@opt@@YAXPAUTAIXMLActivity@@0@Z

// FUNCTION: SHH 0x1063af50 ?FreeNode@?$THash@PAUTAIDB_ActionRecord@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x1063b120 ?FreeNode@?$THash@PAUTAIDB_StimulusRecord@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x1063b2f0 ?FreeNode@?$THash@PAUTAIDB_SensorRecord@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x1063b4c0 ?FreeNode@?$THash@PAUTAIDB_ActionSetRecord@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x1063b690 ?FreeNode@?$THash@PAUTAIDB_GoalRecord@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x1063b860 ?FreeNode@?$THash@PAUTAIDB_GoalSetRecord@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x1063bc00 ?FreeNode@?$THash@PAUTAIDB_ActivitySetRecord@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x1063bdd0 ?FreeNode@?$THash@PAUTAIDB_ActivityRecord@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x10645990 ??1?$TArray@UTAIXMLSensorStimulusType@@@@UAE@XZ

// FUNCTION: SHH 0x10645a90 ?OnHeapSwitch@?$TArray@UTAIXMLSensorStimulusType@@@@UAEXXZ

// FUNCTION: SHH 0x10645ad0 ?OnHeapReset@?$TArray@UTAIXMLSensorStimulusType@@@@UAEXXZ

// FUNCTION: SHH 0x10645be0 ??$Destroy@PAUTAIXMLSensorStimulusType@@@opt@@YAXPAUTAIXMLSensorStimulusType@@0@Z

// FUNCTION: SHH 0x10645f00 ?Expand@?$TArray@UTXMLNavmeshFacePropFlag@@@@AAEXH@Z

// FUNCTION: SHH 0x10645fa0 ?MoveToNewBuffer@?$TArray@UTXMLNavmeshFacePropFlag@@@@AAEXXZ

// FUNCTION: SHH 0x10646080 ?Expand@?$TArray@UTXMLNavmeshEdgePropFlag@@@@AAEXH@Z

// FUNCTION: SHH 0x10646120 ?MoveToNewBuffer@?$TArray@UTXMLNavmeshEdgePropFlag@@@@AAEXXZ

// FUNCTION: SHH 0x1064db00 ??4?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1064dbe0 ?Erase@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXPAUTXMLNavmeshFacePropFlag@@0@Z

// FUNCTION: SHH 0x1064dcd0 ?SetAllocLength@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXH@Z

// FUNCTION: SHH 0x1064dea0 ?Allocate@?$TArray@UTXMLNavmeshFacePropFlag@@@@CAPAUTXMLNavmeshFacePropFlag@@H@Z

// FUNCTION: SHH 0x1064def0 ??4?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1064dfd0 ?Erase@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXPAUTXMLNavmeshEdgePropFlag@@0@Z

// FUNCTION: SHH 0x1064e0c0 ?SetAllocLength@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXH@Z

// FUNCTION: SHH 0x1064e290 ?Allocate@?$TArray@UTXMLNavmeshEdgePropFlag@@@@CAPAUTXMLNavmeshEdgePropFlag@@H@Z

// FUNCTION: SHH 0x1064e2e0 ??4?$TArray@UTAIXMLStimulusType@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1064e3c0 ?Add@?$TArray@UTAIXMLStimulusType@@@@QAEHABUTAIXMLStimulusType@@@Z

// FUNCTION: SHH 0x1064e820 ?Erase@?$TArray@UTAIXMLStimulusType@@@@QAEXPAUTAIXMLStimulusType@@0@Z

// FUNCTION: SHH 0x1064e920 ?Expand@?$TArray@UTAIXMLStimulusType@@@@AAEXH@Z

// FUNCTION: SHH 0x1064e9c0 ?SetAllocLength@?$TArray@UTAIXMLStimulusType@@@@QAEXH@Z

// FUNCTION: SHH 0x1064eb80 ??4?$TArray@UTAIXMLActionSet@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1064ec60 ?Add@?$TArray@UTAIXMLActionSet@@@@QAEHABUTAIXMLActionSet@@@Z

// FUNCTION: SHH 0x1064ef50 ??0?$TArray@UTAIXMLActionSetEntry@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x1064f020 ?Erase@?$TArray@UTAIXMLActionSet@@@@QAEXPAUTAIXMLActionSet@@0@Z

// FUNCTION: SHH 0x1064f120 ?Expand@?$TArray@UTAIXMLActionSet@@@@AAEXH@Z

// FUNCTION: SHH 0x1064f1c0 ?SetAllocLength@?$TArray@UTAIXMLActionSet@@@@QAEXH@Z

// FUNCTION: SHH 0x1064f330 ??4?$TArray@UTAIXMLGoalSet@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1064f410 ?Add@?$TArray@UTAIXMLGoalSet@@@@QAEHABUTAIXMLGoalSet@@@Z

// FUNCTION: SHH 0x1064f700 ??0?$TArray@UTAIXMLGoalSetEntry@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x1064f7d0 ?Erase@?$TArray@UTAIXMLGoalSet@@@@QAEXPAUTAIXMLGoalSet@@0@Z

// FUNCTION: SHH 0x1064f8d0 ?Expand@?$TArray@UTAIXMLGoalSet@@@@AAEXH@Z

// FUNCTION: SHH 0x1064f970 ?SetAllocLength@?$TArray@UTAIXMLGoalSet@@@@QAEXH@Z

// FUNCTION: SHH 0x1064fae0 ??4?$TArray@UTAIXMLAction@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1064fbc0 ?Add@?$TArray@UTAIXMLAction@@@@QAEHABUTAIXMLAction@@@Z

// FUNCTION: SHH 0x10650000 ?Erase@?$TArray@UTAIXMLAction@@@@QAEXPAUTAIXMLAction@@0@Z

// FUNCTION: SHH 0x10650100 ?Expand@?$TArray@UTAIXMLAction@@@@AAEXH@Z

// FUNCTION: SHH 0x106501a0 ?SetAllocLength@?$TArray@UTAIXMLAction@@@@QAEXH@Z

// FUNCTION: SHH 0x10650320 ??4?$TArray@UTAIXMLGoal@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10650400 ?Add@?$TArray@UTAIXMLGoal@@@@QAEHABUTAIXMLGoal@@@Z

// FUNCTION: SHH 0x10650890 ??0?$TArray@UTAIXMLUseSensor@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10650960 ?Erase@?$TArray@UTAIXMLGoal@@@@QAEXPAUTAIXMLGoal@@0@Z

// FUNCTION: SHH 0x10650a60 ?Expand@?$TArray@UTAIXMLGoal@@@@AAEXH@Z

// FUNCTION: SHH 0x10650b00 ?SetAllocLength@?$TArray@UTAIXMLGoal@@@@QAEXH@Z

// FUNCTION: SHH 0x10650c80 ??4?$TArray@UTAIXMLSensor@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10650d60 ?Add@?$TArray@UTAIXMLSensor@@@@QAEHABUTAIXMLSensor@@@Z

// FUNCTION: SHH 0x106510f0 ??0?$TArray@UTAIXMLSensorStimulusType@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x106511c0 ?Erase@?$TArray@UTAIXMLSensor@@@@QAEXPAUTAIXMLSensor@@0@Z

// FUNCTION: SHH 0x106512c0 ?Expand@?$TArray@UTAIXMLSensor@@@@AAEXH@Z

// FUNCTION: SHH 0x10651360 ?SetAllocLength@?$TArray@UTAIXMLSensor@@@@QAEXH@Z

// FUNCTION: SHH 0x106514e0 ??4?$TArray@UTAIXMLActivitySet@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x106515c0 ?Add@?$TArray@UTAIXMLActivitySet@@@@QAEHABUTAIXMLActivitySet@@@Z

// FUNCTION: SHH 0x106518b0 ??0?$TArray@UTAIXMLActivitySetEntry@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10651980 ?Erase@?$TArray@UTAIXMLActivitySet@@@@QAEXPAUTAIXMLActivitySet@@0@Z

// FUNCTION: SHH 0x10651a80 ?Expand@?$TArray@UTAIXMLActivitySet@@@@AAEXH@Z

// FUNCTION: SHH 0x10651b20 ?SetAllocLength@?$TArray@UTAIXMLActivitySet@@@@QAEXH@Z

// FUNCTION: SHH 0x10651c90 ??4?$TArray@UTAIXMLActivity@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10651d70 ?Add@?$TArray@UTAIXMLActivity@@@@QAEHABUTAIXMLActivity@@@Z

// FUNCTION: SHH 0x106529d0 ?At@?$TArray@UTXMLCustomField@@@@QAEAAUTXMLCustomField@@H@Z

// FUNCTION: SHH 0x10652ac0 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z

// FUNCTION: SHH 0x10652ca0 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z

// FUNCTION: SHH 0x10652e10 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z

// FUNCTION: SHH 0x10653170 ?SetLength@?$TArray@UTXMLCustomField@@@@QAEXHABUTXMLCustomField@@@Z

// FUNCTION: SHH 0x106533d0 ?Erase@?$TArray@UTAIXMLActivity@@@@QAEXPAUTAIXMLActivity@@0@Z

// FUNCTION: SHH 0x106534e0 ?Expand@?$TArray@UTAIXMLActivity@@@@AAEXH@Z

// FUNCTION: SHH 0x10653580 ?SetAllocLength@?$TArray@UTAIXMLActivity@@@@QAEXH@Z

// FUNCTION: SHH 0x10657e10 ?Reset@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXXZ

// FUNCTION: SHH 0x10657ed0 ?Add@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10658010 ?Reset@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXXZ

// FUNCTION: SHH 0x106580d0 ?Add@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10658210 ?Reset@?$TArray@UTAIXMLStimulusType@@@@QAEXXZ

// FUNCTION: SHH 0x106582d0 ?Add@?$TArray@UTAIXMLStimulusType@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10658370 ?Allocate@?$TArray@UTAIXMLStimulusType@@@@CAPAUTAIXMLStimulusType@@H@Z

// FUNCTION: SHH 0x106583c0 ?MoveToNewBuffer@?$TArray@UTAIXMLStimulusType@@@@AAEXXZ

// FUNCTION: SHH 0x10658510 ??4?$TArray@UTAIXMLActionSetEntry@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x106585f0 ?Add@?$TArray@UTAIXMLActionSetEntry@@@@QAEHABUTAIXMLActionSetEntry@@@Z

// FUNCTION: SHH 0x106587e0 ?Erase@?$TArray@UTAIXMLActionSetEntry@@@@QAEXPAUTAIXMLActionSetEntry@@0@Z

// FUNCTION: SHH 0x106588c0 ?Expand@?$TArray@UTAIXMLActionSetEntry@@@@AAEXH@Z

// FUNCTION: SHH 0x10658960 ?SetAllocLength@?$TArray@UTAIXMLActionSetEntry@@@@QAEXH@Z

// FUNCTION: SHH 0x10658ad0 ?Add@?$TArray@UTAIXMLActionSetEntry@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10658b60 ?Allocate@?$TArray@UTAIXMLActionSetEntry@@@@CAPAUTAIXMLActionSetEntry@@H@Z

// FUNCTION: SHH 0x10658bb0 ?MoveToNewBuffer@?$TArray@UTAIXMLActionSetEntry@@@@AAEXXZ

// FUNCTION: SHH 0x10658cf0 ?Reset@?$TArray@UTAIXMLActionSet@@@@QAEXXZ

// FUNCTION: SHH 0x10658db0 ?Add@?$TArray@UTAIXMLActionSet@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10658e40 ?Allocate@?$TArray@UTAIXMLActionSet@@@@CAPAUTAIXMLActionSet@@H@Z

// FUNCTION: SHH 0x10658e90 ?MoveToNewBuffer@?$TArray@UTAIXMLActionSet@@@@AAEXXZ

// FUNCTION: SHH 0x10658fc0 ??4?$TArray@UTAIXMLGoalSetEntry@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x106590a0 ?Add@?$TArray@UTAIXMLGoalSetEntry@@@@QAEHABUTAIXMLGoalSetEntry@@@Z

// FUNCTION: SHH 0x10659290 ?Erase@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXPAUTAIXMLGoalSetEntry@@0@Z

// FUNCTION: SHH 0x10659370 ?Expand@?$TArray@UTAIXMLGoalSetEntry@@@@AAEXH@Z

// FUNCTION: SHH 0x10659410 ?SetAllocLength@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXH@Z

// FUNCTION: SHH 0x10659580 ?Add@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10659610 ?Allocate@?$TArray@UTAIXMLGoalSetEntry@@@@CAPAUTAIXMLGoalSetEntry@@H@Z

// FUNCTION: SHH 0x10659660 ?MoveToNewBuffer@?$TArray@UTAIXMLGoalSetEntry@@@@AAEXXZ

// FUNCTION: SHH 0x106597a0 ?Reset@?$TArray@UTAIXMLGoalSet@@@@QAEXXZ

// FUNCTION: SHH 0x10659860 ?Add@?$TArray@UTAIXMLGoalSet@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x106598f0 ?Allocate@?$TArray@UTAIXMLGoalSet@@@@CAPAUTAIXMLGoalSet@@H@Z

// FUNCTION: SHH 0x10659940 ?MoveToNewBuffer@?$TArray@UTAIXMLGoalSet@@@@AAEXXZ

// FUNCTION: SHH 0x10659a70 ?Reset@?$TArray@UTAIXMLAction@@@@QAEXXZ

// FUNCTION: SHH 0x10659b30 ?Add@?$TArray@UTAIXMLAction@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10659bd0 ?Allocate@?$TArray@UTAIXMLAction@@@@CAPAUTAIXMLAction@@H@Z

// FUNCTION: SHH 0x10659c20 ?MoveToNewBuffer@?$TArray@UTAIXMLAction@@@@AAEXXZ

// FUNCTION: SHH 0x10659d70 ??4?$TArray@UTAIXMLUseSensor@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10659e50 ?Add@?$TArray@UTAIXMLUseSensor@@@@QAEHABUTAIXMLUseSensor@@@Z

// FUNCTION: SHH 0x1065a040 ?Erase@?$TArray@UTAIXMLUseSensor@@@@QAEXPAUTAIXMLUseSensor@@0@Z

// FUNCTION: SHH 0x1065a120 ?Expand@?$TArray@UTAIXMLUseSensor@@@@AAEXH@Z

// FUNCTION: SHH 0x1065a1c0 ?SetAllocLength@?$TArray@UTAIXMLUseSensor@@@@QAEXH@Z

// FUNCTION: SHH 0x1065a330 ?Add@?$TArray@UTAIXMLUseSensor@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065a3c0 ?Allocate@?$TArray@UTAIXMLUseSensor@@@@CAPAUTAIXMLUseSensor@@H@Z

// FUNCTION: SHH 0x1065a410 ?MoveToNewBuffer@?$TArray@UTAIXMLUseSensor@@@@AAEXXZ

// FUNCTION: SHH 0x1065a550 ?Reset@?$TArray@UTAIXMLGoal@@@@QAEXXZ

// FUNCTION: SHH 0x1065a610 ?Add@?$TArray@UTAIXMLGoal@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065a6b0 ?Allocate@?$TArray@UTAIXMLGoal@@@@CAPAUTAIXMLGoal@@H@Z

// FUNCTION: SHH 0x1065a700 ?MoveToNewBuffer@?$TArray@UTAIXMLGoal@@@@AAEXXZ

// FUNCTION: SHH 0x1065a850 ??4?$TArray@UTAIXMLSensorStimulusType@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1065a930 ?Add@?$TArray@UTAIXMLSensorStimulusType@@@@QAEHABUTAIXMLSensorStimulusType@@@Z

// FUNCTION: SHH 0x1065ab20 ?Erase@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXPAUTAIXMLSensorStimulusType@@0@Z

// FUNCTION: SHH 0x1065ac00 ?Expand@?$TArray@UTAIXMLSensorStimulusType@@@@AAEXH@Z

// FUNCTION: SHH 0x1065aca0 ?SetAllocLength@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXH@Z

// FUNCTION: SHH 0x1065ae10 ?Add@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065aea0 ?Allocate@?$TArray@UTAIXMLSensorStimulusType@@@@CAPAUTAIXMLSensorStimulusType@@H@Z

// FUNCTION: SHH 0x1065aef0 ?MoveToNewBuffer@?$TArray@UTAIXMLSensorStimulusType@@@@AAEXXZ

// FUNCTION: SHH 0x1065b030 ?Reset@?$TArray@UTAIXMLSensor@@@@QAEXXZ

// FUNCTION: SHH 0x1065b0f0 ?Add@?$TArray@UTAIXMLSensor@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065b190 ?Allocate@?$TArray@UTAIXMLSensor@@@@CAPAUTAIXMLSensor@@H@Z

// FUNCTION: SHH 0x1065b1e0 ?MoveToNewBuffer@?$TArray@UTAIXMLSensor@@@@AAEXXZ

// FUNCTION: SHH 0x1065b330 ??4?$TArray@UTAIXMLActivitySetEntry@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1065b410 ?Add@?$TArray@UTAIXMLActivitySetEntry@@@@QAEHABUTAIXMLActivitySetEntry@@@Z

// FUNCTION: SHH 0x1065b600 ?Erase@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXPAUTAIXMLActivitySetEntry@@0@Z

// FUNCTION: SHH 0x1065b6e0 ?Expand@?$TArray@UTAIXMLActivitySetEntry@@@@AAEXH@Z

// FUNCTION: SHH 0x1065b780 ?SetAllocLength@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXH@Z

// FUNCTION: SHH 0x1065b8f0 ?Add@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065b980 ?Allocate@?$TArray@UTAIXMLActivitySetEntry@@@@CAPAUTAIXMLActivitySetEntry@@H@Z

// FUNCTION: SHH 0x1065b9d0 ?MoveToNewBuffer@?$TArray@UTAIXMLActivitySetEntry@@@@AAEXXZ

// FUNCTION: SHH 0x1065bb10 ?Reset@?$TArray@UTAIXMLActivitySet@@@@QAEXXZ

// FUNCTION: SHH 0x1065bbd0 ?Add@?$TArray@UTAIXMLActivitySet@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065bc60 ?Allocate@?$TArray@UTAIXMLActivitySet@@@@CAPAUTAIXMLActivitySet@@H@Z

// FUNCTION: SHH 0x1065bcb0 ?MoveToNewBuffer@?$TArray@UTAIXMLActivitySet@@@@AAEXXZ

// FUNCTION: SHH 0x1065bde0 ?Reset@?$TArray@UTAIXMLActivity@@@@QAEXXZ

// FUNCTION: SHH 0x1065bea0 ?Add@?$TArray@UTAIXMLActivity@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065bf30 ?Allocate@?$TArray@UTAIXMLActivity@@@@CAPAUTAIXMLActivity@@H@Z

// FUNCTION: SHH 0x1065bf80 ?MoveToNewBuffer@?$TArray@UTAIXMLActivity@@@@AAEXXZ

// FUNCTION: SHH 0x1065cab0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065cd00 ??0?$TArray@UTAIXMLActivitySetEntry@@@@QAE@XZ

// FUNCTION: SHH 0x1065d080 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x1065d240 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d390 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d560 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x1065d8d0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065da90 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065dcb0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z

// FUNCTION: SHH 0x1065dd70 ?SetLength@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXHABUTAIXMLActivitySetEntry@@@Z

// FUNCTION: SHH 0x1065dec0 ?SetLength@?$TArray@UTAIXMLActivitySet@@@@QAEXHABUTAIXMLActivitySet@@@Z

// FUNCTION: SHH 0x1065e3f0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065e640 ??0?$TArray@UTAIXMLActionSetEntry@@@@QAE@XZ

// FUNCTION: SHH 0x1065e9c0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x1065eb80 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065ecd0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065eea0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x1065f210 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065f3d0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065f5f0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z

// FUNCTION: SHH 0x1065f6b0 ?SetLength@?$TArray@UTAIXMLActionSetEntry@@@@QAEXHABUTAIXMLActionSetEntry@@@Z

// FUNCTION: SHH 0x1065f800 ?SetLength@?$TArray@UTAIXMLActionSet@@@@QAEXHABUTAIXMLActionSet@@@Z

// FUNCTION: SHH 0x1065fd30 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x1065ff80 ??0?$TArray@UTAIXMLGoalSetEntry@@@@QAE@XZ

// FUNCTION: SHH 0x10660300 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x106604c0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x10660610 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x106607e0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x10660b50 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x10660d10 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x10660f30 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z

// FUNCTION: SHH 0x10660ff0 ?SetLength@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXHABUTAIXMLGoalSetEntry@@@Z

// FUNCTION: SHH 0x10661140 ?SetLength@?$TArray@UTAIXMLGoalSet@@@@QAEXHABUTAIXMLGoalSet@@@Z

// FUNCTION: SHH 0x10661670 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661940 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661aa0 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661c70 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z

// FUNCTION: SHH 0x10661d00 ?SetLength@?$TArray@UTAIXMLActivity@@@@QAEXHABUTAIXMLActivity@@@Z

// FUNCTION: SHH 0x10662770 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x10662910 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662a40 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662c10 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x10662f80 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x10663320 ??0?$TArray@UTAIXMLUseSensor@@@@QAE@XZ

// FUNCTION: SHH 0x106633a0 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x10663500 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x106636d0 ?SetLength@?$TArray@UTAIXMLUseSensor@@@@QAEXHABUTAIXMLUseSensor@@@Z

// FUNCTION: SHH 0x10663820 ?SetLength@?$TArray@UTAIXMLGoal@@@@QAEXHABUTAIXMLGoal@@@Z

// FUNCTION: SHH 0x10664170 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x106644d0 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x10664630 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x10664800 ?SetLength@?$TArray@UTAIXMLAction@@@@QAEXHABUTAIXMLAction@@@Z

// FUNCTION: SHH 0x106659c0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10665dc0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10665f20 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10666210 ?SetLength@?$TArray@UTAIXMLStimulusType@@@@QAEXHABUTAIXMLStimulusType@@@Z

// FUNCTION: SHH 0x10666b70 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x10666d10 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10666e40 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10667010 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x10667380 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667650 ??0?$TArray@UTAIXMLSensorStimulusType@@@@QAE@XZ

// FUNCTION: SHH 0x106676d0 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667830 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667a00 ?SetLength@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXHABUTAIXMLSensorStimulusType@@@Z

// FUNCTION: SHH 0x10667b50 ?SetLength@?$TArray@UTAIXMLSensor@@@@QAEXHABUTAIXMLSensor@@@Z

// FUNCTION: SHH 0x106687f0 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z

// FUNCTION: SHH 0x10668980 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x10668ab0 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z

// FUNCTION: SHH 0x10668c80 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x10668d20 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z

// FUNCTION: SHH 0x10668eb0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10668fe0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x106691b0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently.

// FUNCTION: SHH 0x10669810 ?SetLength@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXHABUTXMLNavmeshFacePropFlag@@@Z

// FUNCTION: SHH 0x10669920 ?SetLength@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXHABUTXMLNavmeshEdgePropFlag@@@Z

// FUNCTION: SHH 0x10669b20 ??$Add@PBUTXMLNavmeshFacePropFlag@@@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXPBUTXMLNavmeshFacePropFlag@@0@Z

// FUNCTION: SHH 0x10669b60 ??$Add@PBUTXMLNavmeshEdgePropFlag@@@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXPBUTXMLNavmeshEdgePropFlag@@0@Z

// FUNCTION: SHH 0x10669ba0 ??$Add@PBUTAIXMLStimulusType@@@?$TArray@UTAIXMLStimulusType@@@@QAEXPBUTAIXMLStimulusType@@0@Z

// FUNCTION: SHH 0x10669cb0 ?Reset@?$TArray@UTAIXMLActionSetEntry@@@@QAEXXZ

// FUNCTION: SHH 0x10669d70 ??$Add@PBUTAIXMLActionSetEntry@@@?$TArray@UTAIXMLActionSetEntry@@@@QAEXPBUTAIXMLActionSetEntry@@0@Z

// FUNCTION: SHH 0x10669e80 ??$Add@PBUTAIXMLActionSet@@@?$TArray@UTAIXMLActionSet@@@@QAEXPBUTAIXMLActionSet@@0@Z

// FUNCTION: SHH 0x10669f80 ?Reset@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXXZ

// FUNCTION: SHH 0x1066a040 ??$Add@PBUTAIXMLGoalSetEntry@@@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXPBUTAIXMLGoalSetEntry@@0@Z

// FUNCTION: SHH 0x1066a150 ??$Add@PBUTAIXMLGoalSet@@@?$TArray@UTAIXMLGoalSet@@@@QAEXPBUTAIXMLGoalSet@@0@Z

// FUNCTION: SHH 0x1066a250 ??$Add@PBUTAIXMLAction@@@?$TArray@UTAIXMLAction@@@@QAEXPBUTAIXMLAction@@0@Z

// FUNCTION: SHH 0x1066a360 ?Reset@?$TArray@UTAIXMLUseSensor@@@@QAEXXZ

// FUNCTION: SHH 0x1066a420 ??$Add@PBUTAIXMLUseSensor@@@?$TArray@UTAIXMLUseSensor@@@@QAEXPBUTAIXMLUseSensor@@0@Z

// FUNCTION: SHH 0x1066a530 ??$Add@PBUTAIXMLGoal@@@?$TArray@UTAIXMLGoal@@@@QAEXPBUTAIXMLGoal@@0@Z

// FUNCTION: SHH 0x1066a640 ?Reset@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXXZ

// FUNCTION: SHH 0x1066a700 ??$Add@PBUTAIXMLSensorStimulusType@@@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXPBUTAIXMLSensorStimulusType@@0@Z

// FUNCTION: SHH 0x1066a810 ??$Add@PBUTAIXMLSensor@@@?$TArray@UTAIXMLSensor@@@@QAEXPBUTAIXMLSensor@@0@Z

// FUNCTION: SHH 0x1066a930 ?Reset@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXXZ

// FUNCTION: SHH 0x1066a9f0 ??$Add@PBUTAIXMLActivitySetEntry@@@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXPBUTAIXMLActivitySetEntry@@0@Z

// FUNCTION: SHH 0x1066ab00 ??$Add@PBUTAIXMLActivitySet@@@?$TArray@UTAIXMLActivitySet@@@@QAEXPBUTAIXMLActivitySet@@0@Z

// FUNCTION: SHH 0x1066ac00 ??$Add@PBUTAIXMLActivity@@@?$TArray@UTAIXMLActivity@@@@QAEXPBUTAIXMLActivity@@0@Z

// FUNCTION: SHH 0x106381d0 ??_E?$TArray@UTXMLNavmeshFacePropFlag@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638210 ??_G?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638250 ??_G?$TArray@UTAIXMLStimulusType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638290 ??_G?$TArray@UTAIXMLAttributeSetStanceData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106382d0 ??_E?$TArray@UTAIXMLActionSet@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638310 ??_G?$TArray@UTAIXMLGoalSet@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638350 ??_G?$TArray@UTAIXMLAction@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638390 ??_E?$TArray@UTAIXMLUseSensor@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106383d0 ??_E?$TArray@UTAIXMLGoal@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638410 ??_E?$TArray@UTAIXMLSensor@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638450 ??_G?$TArray@UTAIXMLActivitySet@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638490 ??_G?$TArray@UTAIXMLActivity@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106395a0 ??_G?$TArray@UTAIXMLActionSetEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10639ae0 ??_G?$TArray@UTAIXMLGoalSetEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1063a680 ??_G?$TArray@UTAIXMLActivitySetEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10645ba0 ??_G?$TArray@UTAIXMLSensorStimulusType@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1062fba0 ??1TAIDB_ConstantsRecord@@QAE@XZ
// FUNCTION: SHH 0x1062fce0 ??1TAIDB_NavMeshFlagsRecord@@QAE@XZ
// FUNCTION: SHH 0x1062fe50 ??1TXMLNavmeshFacePropGroup@@QAE@XZ
// FUNCTION: SHH 0x1062feb0 ??1TAIDB_ActivityRecord@@QAE@XZ
// FUNCTION: SHH 0x1062ff50 ??1TAIDB_ActionRecord@@QAE@XZ
// FUNCTION: SHH 0x10630020 ??_GTAIDB_StimulusRecord@@QAEPAXI@Z
// FUNCTION: SHH 0x106300c0 ??1TAIDB_SensorRecord@@QAE@XZ
// FUNCTION: SHH 0x10630160 ??1TAIDB_GoalRecord@@QAE@XZ
// FUNCTION: SHH 0x10630230 ??1TAIDB_AttributeSetRecord@@QAE@XZ
// FUNCTION: SHH 0x10630390 ??1TAIXMLUseSensorsList@@QAE@XZ
// FUNCTION: SHH 0x106303b0 ??1TAIXMLAttributeSetStanceList@@QAE@XZ
// FUNCTION: SHH 0x10630510 ??1TAIXMLActivitySetList@@QAE@XZ
// FUNCTION: SHH 0x10630630 ??1TAIXMLActionSetList@@QAE@XZ
// FUNCTION: SHH 0x10630750 ??1TAIXMLGoalSetList@@QAE@XZ
// FUNCTION: SHH 0x106307e0 ??1TAIXMLActivityList@@QAE@XZ
// FUNCTION: SHH 0x10630b50 ??1TAIXMLGoalList@@QAE@XZ
// FUNCTION: SHH 0x10630d80 ??1TAIXMLActionList@@QAE@XZ
// FUNCTION: SHH 0x10630f80 ??1TAIXMLStimulusList@@QAE@XZ
// FUNCTION: SHH 0x10631140 ??1TAIXMLSensorList@@QAE@XZ
// FUNCTION: SHH 0x10631280 ??1TXMLNavmeshEdgePropGroup@@QAE@XZ
// FUNCTION: SHH 0x106312a0 ??1TXMLNavmeshFacePropFlag@@QAE@XZ
// FUNCTION: SHH 0x106312c0 ??1TXMLNavmeshEdgePropFlag@@QAE@XZ
// FUNCTION: SHH 0x106312e0 ??0?$TMap@IUTXMLCustomField@@@@QAE@XZ
// FUNCTION: SHH 0x106455a0 ??1TAIXMLStimulusType@@QAE@XZ
// FUNCTION: SHH 0x10645660 ??1TAIXMLAction@@QAE@XZ
// FUNCTION: SHH 0x10645760 ??1TAIXMLGoal@@QAE@XZ
// FUNCTION: SHH 0x106458a0 ??1TAIXMLSensor@@QAE@XZ
// FUNCTION: SHH 0x10645c40 ??1TAIXMLActivity@@QAE@XZ
// FUNCTION: SHH 0x1064d810 ??4TAIDB_ConstantsRecord@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1064d990 ??4TAIDB_NavMeshFlagsRecord@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1064e630 ??0TAIXMLStimulusType@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1064eee0 ??1TAIXMLActionSet@@QAE@XZ
// FUNCTION: SHH 0x1064f690 ??1TAIXMLGoalSet@@QAE@XZ
// FUNCTION: SHH 0x1064fe30 ??0TAIXMLAction@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10650670 ??0TAIXMLGoal@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10650fd0 ??0TAIXMLSensor@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10651840 ??1TAIXMLActivitySet@@QAE@XZ
// FUNCTION: SHH 0x10651fd0 ??0TAIXMLActivity@@QAE@ABU0@@Z
// FUNCTION: SHH 0x106539f0 ??1TDBInterestPointType@TAIDB_ConstantsRecord@@QAE@XZ
// FUNCTION: SHH 0x10654000 ??1TDBAggressionLevel@TAIDB_ConstantsRecord@@QAE@XZ
// FUNCTION: SHH 0x106577b0 ??4TAIXMLStimulusType@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10657960 ??4TAIXMLAction@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10657ad0 ??4TAIXMLGoal@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10657c80 ??4TAIXMLSensor@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10657d50 ??4TAIXMLActivity@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x106587c0 ??1TAIXMLActionSetEntry@@QAE@XZ
// FUNCTION: SHH 0x10659270 ??1TAIXMLGoalSetEntry@@QAE@XZ
// FUNCTION: SHH 0x1065a020 ??1TAIXMLUseSensor@@QAE@XZ
// FUNCTION: SHH 0x1065ab00 ??1TAIXMLSensorStimulusType@@QAE@XZ
// FUNCTION: SHH 0x1065b5e0 ??1TAIXMLActivitySetEntry@@QAE@XZ
// FUNCTION: SHH 0x1065cce0 ??1TAIXMLActivitySetActivityList@@QAE@XZ
// FUNCTION: SHH 0x1065e620 ??1TAIXMLActionSetActionList@@QAE@XZ
// FUNCTION: SHH 0x1065ff60 ??1TAIXMLGoalSetGoalList@@QAE@XZ

// FUNCTION: SHH 0x10632040 ??0iterator@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x106342f0 ??1?$TArray@W4EAIGoalType@@@@UAE@XZ
// FUNCTION: SHH 0x10634400 ?OnHeapSwitch@?$TArray@W4EAIGoalType@@@@UAEXXZ
// FUNCTION: SHH 0x10634440 ?OnHeapReset@?$TArray@W4EAIGoalType@@@@UAEXXZ
// FUNCTION: SHH 0x106346f0 ??1?$TArray@W4EAIActivityType@@@@UAE@XZ
// FUNCTION: SHH 0x10634800 ?OnHeapSwitch@?$TArray@W4EAIActivityType@@@@UAEXXZ
// FUNCTION: SHH 0x10634840 ?OnHeapReset@?$TArray@W4EAIActivityType@@@@UAEXXZ
// FUNCTION: SHH 0x10634d30 ?Find@?$THash@PAUTAIDB_ActionRecord@@@@QAE_NAAPAUTAIDB_ActionRecord@@I@Z
// FUNCTION: SHH 0x10635120 ?Find@?$THash@PAUTAIDB_StimulusRecord@@@@QAE_NAAPAUTAIDB_StimulusRecord@@I@Z
// FUNCTION: SHH 0x10635510 ?Find@?$THash@PAUTAIDB_SensorRecord@@@@QAE_NAAPAUTAIDB_SensorRecord@@I@Z
// FUNCTION: SHH 0x10635900 ?Find@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE_NAAPAUTAIDB_ActionSetRecord@@I@Z
// FUNCTION: SHH 0x10635cf0 ?Find@?$THash@PAUTAIDB_GoalRecord@@@@QAE_NAAPAUTAIDB_GoalRecord@@I@Z
// FUNCTION: SHH 0x106360e0 ?Find@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE_NAAPAUTAIDB_GoalSetRecord@@I@Z
// FUNCTION: SHH 0x10636210 ??1?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE@XZ
// FUNCTION: SHH 0x106364d0 ?Find@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE_NAAPAUTAIDB_AttributeSetRecord@@I@Z
// FUNCTION: SHH 0x10636560 ?Clear@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAEXXZ
// FUNCTION: SHH 0x106368c0 ?Find@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE_NAAPAUTAIDB_ActivitySetRecord@@I@Z
// FUNCTION: SHH 0x10636cb0 ?Find@?$THash@PAUTAIDB_ActivityRecord@@@@QAE_NAAPAUTAIDB_ActivityRecord@@I@Z
// FUNCTION: SHH 0x10638550 ??_G?$TArray@W4EAIGoalType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638590 ??_G?$TArray@W4EAIActivityType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1063ae10 ?FindItem@?$THash@PAUTAIDB_ActionRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063aed0 ?AllocNode@?$THash@PAUTAIDB_ActionRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1063afe0 ?FindItem@?$THash@PAUTAIDB_StimulusRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063b0a0 ?AllocNode@?$THash@PAUTAIDB_StimulusRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1063b1b0 ?FindItem@?$THash@PAUTAIDB_SensorRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063b270 ?AllocNode@?$THash@PAUTAIDB_SensorRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1063b380 ?FindItem@?$THash@PAUTAIDB_ActionSetRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063b440 ?AllocNode@?$THash@PAUTAIDB_ActionSetRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1063b550 ?FindItem@?$THash@PAUTAIDB_GoalRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063b610 ?AllocNode@?$THash@PAUTAIDB_GoalRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1063b720 ?FindItem@?$THash@PAUTAIDB_GoalSetRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063b7e0 ?AllocNode@?$THash@PAUTAIDB_GoalSetRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1063b8f0 ?FindItem@?$THash@PAUTAIDB_AttributeSetRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063ba30 ?FreeNode@?$THash@PAUTAIDB_AttributeSetRecord@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x1063b9b0 ?AllocNode@?$THash@PAUTAIDB_AttributeSetRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1063bac0 ?FindItem@?$THash@PAUTAIDB_ActivitySetRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063bb80 ?AllocNode@?$THash@PAUTAIDB_ActivitySetRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x1063bc90 ?FindItem@?$THash@PAUTAIDB_ActivityRecord@@@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x1063bd50 ?AllocNode@?$THash@PAUTAIDB_ActivityRecord@@@@IAEPAUTHashNode@1@XZ
// FUNCTION: SHH 0x106522f0 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLCustomField@@@@H@Z
// FUNCTION: SHH 0x10657f60 ??$Move@PAUTXMLNavmeshFacePropFlag@@PAU1@@opt@@YAXPAUTXMLNavmeshFacePropFlag@@00@Z
// FUNCTION: SHH 0x10658160 ??$Move@PAUTXMLNavmeshEdgePropFlag@@PAU1@@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@00@Z
// FUNCTION: SHH 0x10658440 ??$UninitializedCopy@PAUTAIXMLStimulusType@@PAU1@@opt@@YAXPAUTAIXMLStimulusType@@00@Z
// FUNCTION: SHH 0x10658c30 ??$UninitializedCopy@PAUTAIXMLActionSetEntry@@PAU1@@opt@@YAXPAUTAIXMLActionSetEntry@@00@Z
// FUNCTION: SHH 0x10658f50 ??$UninitializedCopy@PAUTAIXMLActionSet@@PAU1@@opt@@YAXPAUTAIXMLActionSet@@00@Z
// FUNCTION: SHH 0x106596e0 ??$UninitializedCopy@PAUTAIXMLGoalSetEntry@@PAU1@@opt@@YAXPAUTAIXMLGoalSetEntry@@00@Z
// FUNCTION: SHH 0x10659a00 ??$UninitializedCopy@PAUTAIXMLGoalSet@@PAU1@@opt@@YAXPAUTAIXMLGoalSet@@00@Z
// FUNCTION: SHH 0x10659ca0 ??$UninitializedCopy@PAUTAIXMLAction@@PAU1@@opt@@YAXPAUTAIXMLAction@@00@Z
// FUNCTION: SHH 0x1065a490 ??$UninitializedCopy@PAUTAIXMLUseSensor@@PAU1@@opt@@YAXPAUTAIXMLUseSensor@@00@Z
// FUNCTION: SHH 0x1065a780 ??$UninitializedCopy@PAUTAIXMLGoal@@PAU1@@opt@@YAXPAUTAIXMLGoal@@00@Z
// FUNCTION: SHH 0x1065af70 ??$UninitializedCopy@PAUTAIXMLSensorStimulusType@@PAU1@@opt@@YAXPAUTAIXMLSensorStimulusType@@00@Z
// FUNCTION: SHH 0x1065b260 ??$UninitializedCopy@PAUTAIXMLSensor@@PAU1@@opt@@YAXPAUTAIXMLSensor@@00@Z
// FUNCTION: SHH 0x1065ba50 ??$UninitializedCopy@PAUTAIXMLActivitySetEntry@@PAU1@@opt@@YAXPAUTAIXMLActivitySetEntry@@00@Z
// FUNCTION: SHH 0x1065bd70 ??$UninitializedCopy@PAUTAIXMLActivitySet@@PAU1@@opt@@YAXPAUTAIXMLActivitySet@@00@Z
// FUNCTION: SHH 0x1065c000 ??$UninitializedCopy@PAUTAIXMLActivity@@PAU1@@opt@@YAXPAUTAIXMLActivity@@00@Z
// FUNCTION: SHH 0x1065c2e0 ??$UninitializedCopy@PAUTDBInterestPointType@TAIDB_ConstantsRecord@@PAU12@@opt@@YAXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@00@Z // Verify the interest-point record copy.
// FUNCTION: SHH 0x1065c380 ??$Move@PAUTDBInterestPointType@TAIDB_ConstantsRecord@@PAU12@@opt@@YAXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@00@Z // Verify the interest-point record move.
// FUNCTION: SHH 0x1065c670 ??$UninitializedCopy@PAUTDBAggressionLevel@TAIDB_ConstantsRecord@@PAU12@@opt@@YAXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@00@Z // Verify the aggression-level record copy.
// FUNCTION: SHH 0x1065c710 ??$Move@PAUTDBAggressionLevel@TAIDB_ConstantsRecord@@PAU12@@opt@@YAXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@00@Z // Verify the aggression-level record move.
// FUNCTION: SHH 0x1065cd80 ??$XML_Element@UTAIXMLActivitySetActivityList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLActivitySetActivityList@@00@Z
// FUNCTION: SHH 0x1065cf20 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x1065d600 ??$XML_Element@UTAIXMLActivitySetActivityList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetActivityList@@11@Z
// FUNCTION: SHH 0x1065e6c0 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLActionSetActionList@@00@Z
// FUNCTION: SHH 0x1065e860 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x1065ef40 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetActionList@@11@Z
// FUNCTION: SHH 0x10660000 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLGoalSetGoalList@@00@Z
// FUNCTION: SHH 0x106601a0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x10660880 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetGoalList@@11@Z
// FUNCTION: SHH 0x10662470 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLUseSensorsList@@00@Z
// FUNCTION: SHH 0x10662610 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x10662cb0 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLUseSensorsList@@11@Z
// FUNCTION: SHH 0x10665340 ??$GetIntValue@E@@YAXAAEABUTString@@@Z

// FUNCTION: SHH 0x106653c0 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLVector2@@00@Z
// FUNCTION: SHH 0x10665700 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLVector2@@11@Z
// FUNCTION: SHH 0x10666870 ??$XML_Element@UTAIXMLSensorStimulusTypeList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLSensorStimulusTypeList@@00@Z
// FUNCTION: SHH 0x10666a10 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x106670b0 ??$XML_Element@UTAIXMLSensorStimulusTypeList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorStimulusTypeList@@11@Z
// FUNCTION: SHH 0x10669be0 ??$MoveOpt@PAUTAIXMLStimulusType@@PAU1@@detail@opt@@YAXPAUTAIXMLStimulusType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10669db0 ??$MoveOpt@PAUTAIXMLActionSetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLActionSetEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10669ec0 ??$MoveOpt@PAUTAIXMLActionSet@@PAU1@@detail@opt@@YAXPAUTAIXMLActionSet@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066a080 ??$MoveOpt@PAUTAIXMLGoalSetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLGoalSetEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066a190 ??$MoveOpt@PAUTAIXMLGoalSet@@PAU1@@detail@opt@@YAXPAUTAIXMLGoalSet@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066a290 ??$MoveOpt@PAUTAIXMLAction@@PAU1@@detail@opt@@YAXPAUTAIXMLAction@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066a460 ??$MoveOpt@PAUTAIXMLUseSensor@@PAU1@@detail@opt@@YAXPAUTAIXMLUseSensor@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066a570 ??$MoveOpt@PAUTAIXMLGoal@@PAU1@@detail@opt@@YAXPAUTAIXMLGoal@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066a740 ??$MoveOpt@PAUTAIXMLSensorStimulusType@@PAU1@@detail@opt@@YAXPAUTAIXMLSensorStimulusType@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066a850 ??$MoveOpt@PAUTAIXMLSensor@@PAU1@@detail@opt@@YAXPAUTAIXMLSensor@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066aa30 ??$MoveOpt@PAUTAIXMLActivitySetEntry@@PAU1@@detail@opt@@YAXPAUTAIXMLActivitySetEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066ab40 ??$MoveOpt@PAUTAIXMLActivitySet@@PAU1@@detail@opt@@YAXPAUTAIXMLActivitySet@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066ac40 ??$MoveOpt@PAUTAIXMLActivity@@PAU1@@detail@opt@@YAXPAUTAIXMLActivity@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1066d250 ??$placement_new@UTAIXMLActionSet@@U1@@@YAPAUTAIXMLActionSet@@PAXABU0@@Z
// FUNCTION: SHH 0x1066d300 ??$placement_new@UTAIXMLGoalSet@@U1@@@YAPAUTAIXMLGoalSet@@PAXABU0@@Z
// FUNCTION: SHH 0x1066d3b0 ??$placement_new@UTAIXMLActivitySet@@U1@@@YAPAUTAIXMLActivitySet@@PAXABU0@@Z
// FUNCTION: SHH 0x10633e50 ??1?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAE@XZ

// FUNCTION: SHH 0x10633f50 ?OnHeapSwitch@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEXXZ

// FUNCTION: SHH 0x10633f90 ?OnHeapReset@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEXXZ

// FUNCTION: SHH 0x10634060 ??1?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAE@XZ

// FUNCTION: SHH 0x10634160 ?OnHeapSwitch@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEXXZ

// FUNCTION: SHH 0x106341a0 ?OnHeapReset@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEXXZ

// FUNCTION: SHH 0x10634270 ??0?$TArray@W4EAIGoalType@@@@QAE@XZ

// FUNCTION: SHH 0x10634520 ?Add@?$TArray@W4EAIGoalType@@@@QAEHABW4EAIGoalType@@@Z

// FUNCTION: SHH 0x10634670 ??0?$TArray@W4EAIActivityType@@@@QAE@XZ

// FUNCTION: SHH 0x10634920 ?Add@?$TArray@W4EAIActivityType@@@@QAEHABW4EAIActivityType@@@Z

// FUNCTION: SHH 0x10636260 ?SetDivisor@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAEXI@Z

// FUNCTION: SHH 0x10636440 ?Insert@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE_NIPAUTAIDB_AttributeSetRecord@@@Z

// FUNCTION: SHH 0x106384d0 ??_E?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638510 ??_E?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1063aa50 ??$Destroy@PAUTDBInterestPointType@TAIDB_ConstantsRecord@@@opt@@YAXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z

// FUNCTION: SHH 0x1063aac0 ??$Destroy@PAUTDBAggressionLevel@TAIDB_ConstantsRecord@@@opt@@YAXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z

// FUNCTION: SHH 0x1063ab30 ?Expand@?$TArray@W4EAIGoalType@@@@AAEXH@Z

// FUNCTION: SHH 0x1063abd0 ?MoveToNewBuffer@?$TArray@W4EAIGoalType@@@@AAEXXZ

// FUNCTION: SHH 0x1063aca0 ?Expand@?$TArray@W4EAIActivityType@@@@AAEXH@Z

// FUNCTION: SHH 0x1063ad40 ?MoveToNewBuffer@?$TArray@W4EAIActivityType@@@@AAEXXZ


// FUNCTION: SHH 0x10646200 ?SetAllocLength@?$TArray@W4EAIGoalType@@@@QAEXH@Z

// FUNCTION: SHH 0x10646420 ?Allocate@?$TArray@W4EAIGoalType@@@@CAPAW4EAIGoalType@@H@Z

// FUNCTION: SHH 0x10646470 ?SetAllocLength@?$TArray@W4EAIActivityType@@@@QAEXH@Z

// FUNCTION: SHH 0x10646690 ?Allocate@?$TArray@W4EAIActivityType@@@@CAPAW4EAIActivityType@@H@Z

// FUNCTION: SHH 0x106536f0 ??4?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x106537d0 ?Add@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEHABUTDBInterestPointType@TAIDB_ConstantsRecord@@@Z

// FUNCTION: SHH 0x10653a10 ?Erase@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z

// FUNCTION: SHH 0x10653b00 ?Expand@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@AAEXH@Z

// FUNCTION: SHH 0x10653ba0 ?SetAllocLength@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXH@Z

// FUNCTION: SHH 0x10653d00 ??4?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10653de0 ?Add@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEHABUTDBAggressionLevel@TAIDB_ConstantsRecord@@@Z

// FUNCTION: SHH 0x10654020 ?Erase@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z

// FUNCTION: SHH 0x10654110 ?Expand@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@AAEXH@Z

// FUNCTION: SHH 0x106541b0 ?SetAllocLength@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXH@Z

// FUNCTION: SHH 0x10654310 ?Erase@?$TArray@W4EAIGoalType@@@@QAEXPAW4EAIGoalType@@0@Z

// FUNCTION: SHH 0x10654410 ?Erase@?$TArray@W4EAIActivityType@@@@QAEXPAW4EAIActivityType@@0@Z

// FUNCTION: SHH 0x1065c0c0 ?Reset@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXXZ

// FUNCTION: SHH 0x1065c180 ?Add@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065c210 ?Allocate@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@CAPAUTDBInterestPointType@TAIDB_ConstantsRecord@@H@Z

// FUNCTION: SHH 0x1065c260 ?MoveToNewBuffer@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@AAEXXZ

// FUNCTION: SHH 0x1065c450 ?Reset@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXXZ

// FUNCTION: SHH 0x1065c510 ?Add@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1065c5a0 ?Allocate@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@CAPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@H@Z

// FUNCTION: SHH 0x1065c5f0 ?MoveToNewBuffer@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@AAEXXZ

// FUNCTION: SHH 0x1066ad00 ??$Add@PBUTDBInterestPointType@TAIDB_ConstantsRecord@@@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXPBUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z

// FUNCTION: SHH 0x1066ad40 ??$Add@PBUTDBAggressionLevel@TAIDB_ConstantsRecord@@@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXPBUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z


// FUNCTION: SHH 0x10636de0 ??$DeserializeRecords@UTAIXMLActivitySetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActivitySetList@@@Z

// FUNCTION: SHH 0x10636fb0 ??$DeserializeRecords@UTAIXMLActionSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActionSetList@@@Z

// FUNCTION: SHH 0x10637180 ??$DeserializeRecords@UTAIXMLGoalSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLGoalSetList@@@Z

// FUNCTION: SHH 0x10637350 ??$DeserializeRecords@UTAIXMLActivityList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActivityList@@@Z

// FUNCTION: SHH 0x10637520 ??$DeserializeRecords@UTAIXMLGoalList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLGoalList@@@Z

// FUNCTION: SHH 0x106376f0 ??$DeserializeRecords@UTAIDB_ConstantsRecord@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIDB_ConstantsRecord@@@Z

// FUNCTION: SHH 0x106378c0 ??$DeserializeRecords@UTAIXMLActionList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActionList@@@Z

// FUNCTION: SHH 0x10637a90 ??$DeserializeRecords@UTAIXMLAttributeSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLAttributeSetList@@@Z

// FUNCTION: SHH 0x10637c60 ??$DeserializeRecords@UTAIXMLStimulusList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLStimulusList@@@Z

// FUNCTION: SHH 0x10637e30 ??$DeserializeRecords@UTAIXMLSensorList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLSensorList@@@Z

// FUNCTION: SHH 0x10638000 ??$DeserializeRecords@UTAIDB_NavMeshFlagsRecord@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIDB_NavMeshFlagsRecord@@@Z



// FUNCTION: SHH 0x1066ad80 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.

// FUNCTION: SHH 0x1066b0e0 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.

// FUNCTION: SHH 0x1066b440 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.

// FUNCTION: SHH 0x1066b7a0 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.

// FUNCTION: SHH 0x1066bb00 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.

// FUNCTION: SHH 0x1066be60 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1066c1a0 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.

// FUNCTION: SHH 0x1066c500 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1066c840 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.

// FUNCTION: SHH 0x1066cba0 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.

// FUNCTION: SHH 0x1066cf00 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The declined navmesh serializer leaves four extra bytes in the text-writer frame.


// FUNCTION: SHH 0x1065c940 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z
// FUNCTION: SHH 0x1065e280 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z
// FUNCTION: SHH 0x1065fbc0 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z
// FUNCTION: SHH 0x10661500 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
// FUNCTION: SHH 0x10662090 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
// FUNCTION: SHH 0x10663dd0 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLAction@@@@H@Z
// FUNCTION: SHH 0x10664db0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z // The formatter dispatch reserves 20 more stack bytes than retail.
// FUNCTION: SHH 0x106665b0 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
// FUNCTION: SHH 0x106466e0 ??$Res_DeserializeBinary@UTAIXMLActivitySetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x10646c00 ??$Res_DeserializeText@UTAIXMLActivitySetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10647130 ??$Res_DeserializeBinary@UTAIXMLActionSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10647650 ??$Res_DeserializeText@UTAIXMLActionSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10647b80 ??$Res_DeserializeBinary@UTAIXMLGoalSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x106480a0 ??$Res_DeserializeText@UTAIXMLGoalSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x106485d0 ??$Res_DeserializeBinary@UTAIXMLActivityList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10648af0 ??$Res_DeserializeText@UTAIXMLActivityList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10649020 ??$Res_DeserializeBinary@UTAIXMLGoalList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10649540 ??$Res_DeserializeText@UTAIXMLGoalList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10649a70 ??$Res_DeserializeBinary@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x10649f80 ??$Res_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064a4b0 ??$Res_DeserializeBinary@UTAIXMLActionList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064a9d0 ??$Res_DeserializeText@UTAIXMLActionList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064af00 ??$Res_DeserializeBinary@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064b400 ??$Res_DeserializeText@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064b930 ??$Res_DeserializeBinary@UTAIXMLStimulusList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064be50 ??$Res_DeserializeText@UTAIXMLStimulusList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064c380 ??$Res_DeserializeBinary@UTAIXMLSensorList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064c8a0 ??$Res_DeserializeText@UTAIXMLSensorList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064cdd0 ??$Res_DeserializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1064d2e0 ??$Res_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1063be60 ??$XML_Deserialize@UTAIXMLActivitySetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActivitySetList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x1063cc20 ??$XML_Deserialize@UTAIXMLActionSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActionSetList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x1063d9e0 ??$XML_Deserialize@UTAIXMLGoalSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLGoalSetList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x1063e7a0 ??$XML_Deserialize@UTAIXMLActivityList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActivityList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x1063f560 ??$XML_Deserialize@UTAIXMLGoalList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLGoalList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10640320 ??$XML_Deserialize@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SA_NPBDAAUTAIDB_ConstantsRecord@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x106410e0 ??$XML_Deserialize@UTAIXMLActionList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActionList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10641ea0 ??$XML_Deserialize@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLAttributeSetList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10642c60 ??$XML_Deserialize@UTAIXMLStimulusList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLStimulusList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10643a20 ??$XML_Deserialize@UTAIXMLSensorList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLSensorList@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x106447e0 ??$XML_Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SA_NPBDAAUTAIDB_NavMeshFlagsRecord@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10646880 ??$XML_DeserializeDelegate@UTAIXMLActivitySetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActivitySetList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10646dc0 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLActivitySetList@@@TXMLDataLoader@@SAXAAUTAIXMLActivitySetList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x106472d0 ??$XML_DeserializeDelegate@UTAIXMLActionSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActionSetList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10647810 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLActionSetList@@@TXMLDataLoader@@SAXAAUTAIXMLActionSetList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x10647d20 ??$XML_DeserializeDelegate@UTAIXMLGoalSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLGoalSetList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10648260 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLGoalSetList@@@TXMLDataLoader@@SAXAAUTAIXMLGoalSetList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x10648770 ??$XML_DeserializeDelegate@UTAIXMLActivityList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActivityList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10648cb0 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLActivityList@@@TXMLDataLoader@@SAXAAUTAIXMLActivityList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x106491c0 ??$XML_DeserializeDelegate@UTAIXMLGoalList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLGoalList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10649700 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLGoalList@@@TXMLDataLoader@@SAXAAUTAIXMLGoalList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x10649c10 ??$XML_DeserializeDelegate@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SA_NPBDAAUTAIDB_ConstantsRecord@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1064a140 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SAXAAUTAIDB_ConstantsRecord@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x1064a650 ??$XML_DeserializeDelegate@UTAIXMLActionList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLActionList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1064ab90 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLActionList@@@TXMLDataLoader@@SAXAAUTAIXMLActionList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x1064b0a0 ??$XML_DeserializeDelegate@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLAttributeSetList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1064b5c0 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SAXAAUTAIXMLAttributeSetList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x1064bad0 ??$XML_DeserializeDelegate@UTAIXMLStimulusList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLStimulusList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1064c010 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLStimulusList@@@TXMLDataLoader@@SAXAAUTAIXMLStimulusList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x1064c520 ??$XML_DeserializeDelegate@UTAIXMLSensorList@@@TXMLDataLoader@@SA_NPBDAAUTAIXMLSensorList@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1064ca60 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIXMLSensorList@@@TXMLDataLoader@@SAXAAUTAIXMLSensorList@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x1064cf70 ??$XML_DeserializeDelegate@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SA_NPBDAAUTAIDB_NavMeshFlagsRecord@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1064d4a0 ??$XML_SerializeBinaryOnlyIfNeeded@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SAXAAUTAIDB_NavMeshFlagsRecord@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x10652840 ??$XML_ChildValue@H@TXMLPropertyFormatter@@QAEXPBDAAH@Z

// FUNCTION: SHH 0x10652fe0 ??$XML_ChildValue@H@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAH@Z

// FUNCTION: SHH 0x10654510 ??$XML_DeserializeBinary@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivitySetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10654770 ??$XML_DeserializeText@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivitySetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x106548a0 ??$XML_SerializeBinary@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivitySetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106549b0 ??$XML_DeserializeBinary@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10654c10 ??$XML_DeserializeText@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10654d40 ??$XML_SerializeBinary@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10654e50 ??$XML_DeserializeBinary@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106550b0 ??$XML_DeserializeText@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x106551e0 ??$XML_SerializeBinary@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106552f0 ??$XML_DeserializeBinary@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivityList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10655550 ??$XML_DeserializeText@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivityList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10655680 ??$XML_SerializeBinary@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivityList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10655790 ??$XML_DeserializeBinary@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106559f0 ??$XML_DeserializeText@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10655b20 ??$XML_SerializeBinary@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10655c30 ??$XML_DeserializeBinary@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10655e80 ??$XML_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10655fb0 ??$XML_SerializeBinary@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106560b0 ??$XML_DeserializeBinary@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10656310 ??$XML_DeserializeText@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10656440 ??$XML_SerializeBinary@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10656550 ??$XML_DeserializeBinary@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106567a0 ??$XML_DeserializeText@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLAttributeSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x106568d0 ??$XML_SerializeBinary@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106569d0 ??$XML_DeserializeBinary@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLStimulusList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10656c30 ??$XML_DeserializeText@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLStimulusList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10656d60 ??$XML_SerializeBinary@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLStimulusList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10656e70 ??$XML_DeserializeBinary@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLSensorList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106570d0 ??$XML_DeserializeText@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLSensorList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10657200 ??$XML_SerializeBinary@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLSensorList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10657310 ??$XML_DeserializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The binary-read path reserves four more stack bytes than retail.

// FUNCTION: SHH 0x10657570 ??$XML_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x106576a0 ??$XML_SerializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The binary-write path reserves eight more stack bytes than retail.

// FUNCTION: SHH 0x1065c7e0 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1065e030 ??$XML_DeserializeText@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivitySetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x1065e120 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1065f970 ??$XML_DeserializeText@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x1065fa60 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106612b0 ??$XML_DeserializeText@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x106613a0 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivityList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10661e40 ??$XML_DeserializeText@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivityList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10661f30 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10663970 ??$XML_DeserializeText@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10663a60 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10663b80 ??$XML_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_ConstantsRecord@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10663c70 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10664950 ??$XML_DeserializeText@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10664a40 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10664b60 ??$XML_DeserializeText@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLAttributeSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10664c50 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106651b0 ??$XML_ChildValue@E@TXMLPropertyFormatter@@QAEXPBDAAE@Z

// FUNCTION: SHH 0x10665570 ??$XML_ChildValue@E@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAE@Z

// FUNCTION: SHH 0x10666360 ??$XML_DeserializeText@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLStimulusList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10666450 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLSensorList@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10667ca0 ??$XML_DeserializeText@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLSensorList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10667d90 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z

// FUNCTION: SHH 0x106681d0 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLNavmeshFacePropGroup@@00@Z

// FUNCTION: SHH 0x10668390 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.

// FUNCTION: SHH 0x106684f0 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLNavmeshEdgePropGroup@@00@Z

// FUNCTION: SHH 0x10668690 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.

// FUNCTION: SHH 0x10669250 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshFacePropGroup@@11@Z

// FUNCTION: SHH 0x10669540 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshEdgePropGroup@@11@Z

// FUNCTION: SHH 0x10669a30 ??$XML_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x1066af00 ??$Deserialize@UTAIXMLActivitySetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivitySetList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066b260 ??$Deserialize@UTAIXMLActionSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionSetList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066b5c0 ??$Deserialize@UTAIXMLGoalSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalSetList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066b920 ??$Deserialize@UTAIXMLActivityList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivityList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066bc80 ??$Deserialize@UTAIXMLGoalList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066bfc0 ??$Deserialize@UTAIDB_ConstantsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_ConstantsRecord@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066c320 ??$Deserialize@UTAIXMLActionList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066c660 ??$Deserialize@UTAIXMLAttributeSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLAttributeSetList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066c9c0 ??$Deserialize@UTAIXMLStimulusList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLStimulusList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066cd20 ??$Deserialize@UTAIXMLSensorList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLSensorList@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1066d070 ??$Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_NavMeshFlagsRecord@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x106532b0 ??$SerializeValue@H@TXMLPropNodeLink@@QAEXABH@Z

// FUNCTION: SHH 0x106660f0 ??$SerializeValue@E@TXMLPropNodeLink@@QAEXABE@Z

// Reads or writes the type, priority, update rate and timeout of an activity. Reading also sets eActivity.
inline void TAIXMLActivity::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x106520e0
{
	TXMLCustomFieldContainer::XML_Serialize(f);
	f.XML_Attr("Type", activityTypeName);
	if (f.XML_IsReading())
		eActivity = TAITools::ActivityNameToEnum(*activityTypeName);
	f.XML_ChildValue("Priority", nPriority);
	f.XML_ChildValue("UpdateRate", fUpdateRate);
	f.XML_ChildValue("Timeout", fTimeout);
}
