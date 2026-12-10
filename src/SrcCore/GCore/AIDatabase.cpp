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
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdMem_Helper.h"
// GLOBAL: SHH 0x11a9d670
bool TAIDatabaseMgr::m_bResourceCallbackCalled = false;

// GLOBAL: SHH 0x11a9d674
TAIDatabaseMgr* TAIDatabaseMgr::s_pDBMGR = 0;

// GLOBAL: SHH 0x11a9d678
TArray<TAIObjectBase*> TAIDatabaseMgr::s_dNotifyOnRefresh;
#include "AIMgr.h"
#include "GObjects/AI.h"
#include "AIAttributes.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }





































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














TAIDatabaseMgr::TAIDatabaseMgr() // FUNCTION: SHH 0x1062adb0
	: m_bTablesInitialized(false), m_pConstantsRecord(0), m_pNavMeshFlagsRecord(0)
{
	s_pDBMGR = this;

}

TAIDatabaseMgr::~TAIDatabaseMgr() // STUB: SHH 0x1062b0a0 // Retail places the inlined THash destructor temporaries in different slots.
{


	DeleteAllData();


	s_dNotifyOnRefresh.Clear();
	s_pDBMGR = 0;


}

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

bool TAIDatabaseMgr::LoadConstantsData(const char* filename) // FUNCTION: SHH 0x1062d000
{


	ASSERTMSG(!m_pConstantsRecord, "TAIDatabase: The constants record has already been created.");

	m_pConstantsRecord = TGCoreInterface::GetGCoreInterface()->AI_AllocateConstantsRecord();
	ASSERTMSG(m_pConstantsRecord, "TAIDatabase: The constants record could not be allocated.");



	bool bSuccess = DeserializeRecords(filename, "ai\\constants", "Constants", *m_pConstantsRecord);

	return bSuccess;
}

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

bool TAIDB_NavMeshFlagsRecord::LoadFromGroupList(const TSurfaceEdgePropertyManager::TPropertyGroupList& groupList) // STUB: SHH 0x1062dcc0 // Retail reserves four fewer stack bytes for the flag and property lookups.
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
			if (idCharClass == propGroupChars.dFaceFlags.At(iFlag).flagName)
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

TAIDB_StimulusRecord* TAIDatabaseMgr::GetStimulusRecord(EAIStimulusType eStimType) // FUNCTION: SHH 0x1062e560
{


	TAIDB_StimulusRecord* pStimRec;
	if (m_dStimulusRecords.Find(pStimRec, eStimType))
	{
		return pStimRec;
	}



	return 0;
}

TAIDB_ActionRecord* TAIDatabaseMgr::GetActionRecord(EAIActionType eAction) // FUNCTION: SHH 0x1062e590
{


	TAIDB_ActionRecord* pActionRec;
	if (m_dActionRecords.Find(pActionRec, eAction))
	{
		return pActionRec;
	}



	return 0;
}


TAIDB_SensorRecord* TAIDatabaseMgr::GetSensorRecord(EAISensorType eSensorType) // FUNCTION: SHH 0x1062e5c0
{


	TAIDB_SensorRecord* pSensorRec;
	if (m_dSensorRecords.Find(pSensorRec, eSensorType))
	{
		return pSensorRec;
	}



	return 0;
}

TAIDB_ActionSetRecord* TAIDatabaseMgr::GetActionSetRecord(unsigned int actionSetID) // FUNCTION: SHH 0x1062e5f0
{


	TAIDB_ActionSetRecord* pActionSetRec;
	if (m_dActionSetRecords.Find(pActionSetRec, actionSetID))
	{
		return pActionSetRec;
	}



	return 0;
}

TAIDB_ActivitySetRecord* TAIDatabaseMgr::GetActivitySetRecord(unsigned int activitySetID) // FUNCTION: SHH 0x1062e620
{


	TAIDB_ActivitySetRecord* pActivitySetRec;
	if (m_dActivitySetRecords.Find(pActivitySetRec, activitySetID))
	{
		return pActivitySetRec;
	}



	return 0;
}


TAIDB_GoalRecord* TAIDatabaseMgr::GetGoalRecord(EAIGoalType eGoalType) // FUNCTION: SHH 0x1062e660
{


	TAIDB_GoalRecord* pGoalRec;
	if (m_dGoalRecords.Find(pGoalRec, eGoalType))
	{
		return pGoalRec;
	}



	return 0;
}

TAIDB_ActivityRecord* TAIDatabaseMgr::GetActivityRecord(EAIActivityType eActivityType) // FUNCTION: SHH 0x1062e6a0
{


	TAIDB_ActivityRecord* pActivityRec;
	if (m_dActivityRecords.Find(pActivityRec, eActivityType))
	{
		return pActivityRec;
	}



	return 0;
}


TAIDB_GoalSetRecord* TAIDatabaseMgr::GetGoalSetRecord(unsigned int goalSetID) // FUNCTION: SHH 0x1062e6e0
{


	TAIDB_GoalSetRecord* pRecord;
	if (m_dGoalSetRecords.Find(pRecord, goalSetID))
	{
		return pRecord;
	}



	return 0;
}

TAIDB_AttributeSetRecord* TAIDatabaseMgr::GetAttributeSetRecord(unsigned int attribSetID) // FUNCTION: SHH 0x1062e720
{


	TAIDB_AttributeSetRecord* pRecord;
	if (m_dAttributeSetRecords.Find(pRecord, attribSetID))
	{
		return pRecord;
	}



	return 0;
}

TAIDB_AttributeSetRecord* TAIDatabaseMgr::GetAttributeSetRecord(const char* attribSetName) // FUNCTION: SHH 0x1062e760
{
	return GetAttributeSetRecord(TAITools::GetStringHash(attribSetName));


}

TAIDB_ActionSetRecord* TAIDatabaseMgr::GetActionSetRecord(const char* actionSetName) // FUNCTION: SHH 0x1062e790
{
	return GetActionSetRecord(TAITools::GetStringHash(actionSetName));


}

TAIDB_GoalSetRecord* TAIDatabaseMgr::GetGoalSetRecord(const char* goalSetName) // FUNCTION: SHH 0x1062e7c0
{
	return GetGoalSetRecord(TAITools::GetStringHash(goalSetName));


}

TAIDB_ActivitySetRecord* TAIDatabaseMgr::GetActivitySetRecord(const char* activitySetName) // FUNCTION: SHH 0x1062e7f0
{
	return GetActivitySetRecord(TAITools::GetStringHash(activitySetName));


}

void TAIDatabaseMgr::RegisterNotifyOnRefresh(TAIObjectBase* pObjectBase) // FUNCTION: SHH 0x1062e820
{

	if (!s_dNotifyOnRefresh.Contains(pObjectBase))
	{
		s_dNotifyOnRefresh.Add(pObjectBase);
	}

}

void TAIDatabaseMgr::UnRegisterNotifyOnRefresh(TAIObjectBase* pObjectBase) // FUNCTION: SHH 0x1062e850
{

	int iIndex;
	if (s_dNotifyOnRefresh.FindItem(pObjectBase, iIndex))
	{

		s_dNotifyOnRefresh.Erase(s_dNotifyOnRefresh.Begin() + iIndex);
	}
}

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

template THash<TAIDB_ActivitySetRecord*>::iterator THash<TAIDB_ActivitySetRecord*>::iterator::operator++(int);
template THash<TAIDB_ActivityRecord*>::iterator THash<TAIDB_ActivityRecord*>::iterator::operator++(int);
template THash<TAIDB_ActionRecord*>::iterator THash<TAIDB_ActionRecord*>::iterator::operator++(int);
template THash<TAIDB_StimulusRecord*>::iterator THash<TAIDB_StimulusRecord*>::iterator::operator++(int);
template THash<TAIDB_SensorRecord*>::iterator THash<TAIDB_SensorRecord*>::iterator::operator++(int);
template THash<TAIDB_ActionSetRecord*>::iterator THash<TAIDB_ActionSetRecord*>::iterator::operator++(int);
template THash<TAIDB_GoalSetRecord*>::iterator THash<TAIDB_GoalSetRecord*>::iterator::operator++(int);
template THash<TAIDB_GoalRecord*>::iterator THash<TAIDB_GoalRecord*>::iterator::operator++(int);
template THash<TAIDB_AttributeSetRecord*>::iterator THash<TAIDB_AttributeSetRecord*>::iterator::operator++(int);
template THash<TAIDB_ActivitySetRecord*>::iterator& THash<TAIDB_ActivitySetRecord*>::iterator::operator++();
template THash<TAIDB_ActivityRecord*>::iterator& THash<TAIDB_ActivityRecord*>::iterator::operator++();
template THash<TAIDB_ActionRecord*>::iterator& THash<TAIDB_ActionRecord*>::iterator::operator++();
template THash<TAIDB_StimulusRecord*>::iterator& THash<TAIDB_StimulusRecord*>::iterator::operator++();
template THash<TAIDB_SensorRecord*>::iterator& THash<TAIDB_SensorRecord*>::iterator::operator++();
template THash<TAIDB_ActionSetRecord*>::iterator& THash<TAIDB_ActionSetRecord*>::iterator::operator++();
template THash<TAIDB_GoalSetRecord*>::iterator& THash<TAIDB_GoalSetRecord*>::iterator::operator++();
template THash<TAIDB_GoalRecord*>::iterator& THash<TAIDB_GoalRecord*>::iterator::operator++();
template THash<TAIDB_AttributeSetRecord*>::iterator& THash<TAIDB_AttributeSetRecord*>::iterator::operator++();
template void TArray<TAIObjectBase*>::Clear();
template int TArray<TAIObjectBase*>::Add(TAIObjectBase* const&);
template bool TArray<TAIObjectBase*>::Contains(TAIObjectBase* const&)const ;
template bool TArray<TAIObjectBase*>::FindItem(TAIObjectBase* const&, int&)const ;
template TAIObjectBase*& TArray<TAIObjectBase*>::At(int);
template void TArray<TAIObjectBase*>::Erase(TAIObjectBase**, TAIObjectBase**);
template void TArray<TAIObjectBase*>::Expand(int);
template void TArray<TAIObjectBase*>::MoveToNewBuffer();
template TBaseProperty* const& TArray<TBaseProperty*>::At(int)const ;
template TBasePropertyGroup* const& TArray<TBasePropertyGroup*>::At(int)const ;
template void TArray<TAIObjectBase*>::SetAllocLength(int);
template TAIObjectBase** TArray<TAIObjectBase*>::Allocate(int);
template TArray<TAIObjectBase*>::TArray();
template void TArray<TAIObjectBase*>::OnHeapSwitch();
template void TArray<TAIObjectBase*>::OnHeapReset();
template TArray<TAIObjectBase*>::~TArray();

// FUNCTION: SHH 0x10631740 ??0iterator@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE@PBU1@@Z
template THash<TAIDB_ActivitySetRecord*>::iterator::iterator(THash<TAIDB_ActivitySetRecord*> const*);
// FUNCTION: SHH 0x10631860 ??0iterator@?$THash@PAUTAIDB_ActivityRecord@@@@QAE@PBU1@@Z
template THash<TAIDB_ActivityRecord*>::iterator::iterator(THash<TAIDB_ActivityRecord*> const*);
// FUNCTION: SHH 0x10631980 ??0iterator@?$THash@PAUTAIDB_ActionRecord@@@@QAE@PBU1@@Z
template THash<TAIDB_ActionRecord*>::iterator::iterator(THash<TAIDB_ActionRecord*> const*);
// FUNCTION: SHH 0x10631aa0 ??0iterator@?$THash@PAUTAIDB_StimulusRecord@@@@QAE@PBU1@@Z
template THash<TAIDB_StimulusRecord*>::iterator::iterator(THash<TAIDB_StimulusRecord*> const*);
// FUNCTION: SHH 0x10631bc0 ??0iterator@?$THash@PAUTAIDB_SensorRecord@@@@QAE@PBU1@@Z
template THash<TAIDB_SensorRecord*>::iterator::iterator(THash<TAIDB_SensorRecord*> const*);
// FUNCTION: SHH 0x10631ce0 ??0iterator@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE@PBU1@@Z
template THash<TAIDB_ActionSetRecord*>::iterator::iterator(THash<TAIDB_ActionSetRecord*> const*);
// FUNCTION: SHH 0x10631e00 ??0iterator@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE@PBU1@@Z
template THash<TAIDB_GoalSetRecord*>::iterator::iterator(THash<TAIDB_GoalSetRecord*> const*);
// FUNCTION: SHH 0x10631f20 ??0iterator@?$THash@PAUTAIDB_GoalRecord@@@@QAE@PBU1@@Z
template THash<TAIDB_GoalRecord*>::iterator::iterator(THash<TAIDB_GoalRecord*> const*);
// FUNCTION: SHH 0x10632410 ??0?$TArray@UTXMLNavmeshFacePropFlag@@@@QAE@XZ
template TArray<TXMLNavmeshFacePropFlag>::TArray();
// FUNCTION: SHH 0x10632490 ??1?$TArray@UTXMLNavmeshFacePropFlag@@@@UAE@XZ
template TArray<TXMLNavmeshFacePropFlag>::~TArray();
// FUNCTION: SHH 0x10632590 ?OnHeapSwitch@?$TArray@UTXMLNavmeshFacePropFlag@@@@UAEXXZ
template void TArray<TXMLNavmeshFacePropFlag>::OnHeapSwitch();
// FUNCTION: SHH 0x106325d0 ?OnHeapReset@?$TArray@UTXMLNavmeshFacePropFlag@@@@UAEXXZ
template void TArray<TXMLNavmeshFacePropFlag>::OnHeapReset();
// FUNCTION: SHH 0x106326a0 ??0?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAE@XZ
template TArray<TXMLNavmeshEdgePropFlag>::TArray();
// FUNCTION: SHH 0x10632720 ??1?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAE@XZ
template TArray<TXMLNavmeshEdgePropFlag>::~TArray();
// FUNCTION: SHH 0x10632820 ?OnHeapSwitch@?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAEXXZ
template void TArray<TXMLNavmeshEdgePropFlag>::OnHeapSwitch();
// FUNCTION: SHH 0x10632860 ?OnHeapReset@?$TArray@UTXMLNavmeshEdgePropFlag@@@@UAEXXZ
template void TArray<TXMLNavmeshEdgePropFlag>::OnHeapReset();
// FUNCTION: SHH 0x10632930 ??1?$TArray@UTAIXMLStimulusType@@@@UAE@XZ
template TArray<TAIXMLStimulusType>::~TArray();
// FUNCTION: SHH 0x10632a30 ?OnHeapSwitch@?$TArray@UTAIXMLStimulusType@@@@UAEXXZ
template void TArray<TAIXMLStimulusType>::OnHeapSwitch();
// FUNCTION: SHH 0x10632a70 ?OnHeapReset@?$TArray@UTAIXMLStimulusType@@@@UAEXXZ
template void TArray<TAIXMLStimulusType>::OnHeapReset();
// FUNCTION: SHH 0x10632b40 ??1?$TArray@UTAIXMLAttributeSetStanceData@@@@UAE@XZ
template TArray<TAIXMLAttributeSetStanceData>::~TArray();
// FUNCTION: SHH 0x10632c40 ?OnHeapSwitch@?$TArray@UTAIXMLAttributeSetStanceData@@@@UAEXXZ
template void TArray<TAIXMLAttributeSetStanceData>::OnHeapSwitch();
// FUNCTION: SHH 0x10632c80 ?OnHeapReset@?$TArray@UTAIXMLAttributeSetStanceData@@@@UAEXXZ
template void TArray<TAIXMLAttributeSetStanceData>::OnHeapReset();
// FUNCTION: SHH 0x10632d50 ??1?$TArray@UTAIXMLActionSet@@@@UAE@XZ
template TArray<TAIXMLActionSet>::~TArray();
// FUNCTION: SHH 0x10632e50 ?OnHeapSwitch@?$TArray@UTAIXMLActionSet@@@@UAEXXZ
template void TArray<TAIXMLActionSet>::OnHeapSwitch();
// FUNCTION: SHH 0x10632e90 ?OnHeapReset@?$TArray@UTAIXMLActionSet@@@@UAEXXZ
template void TArray<TAIXMLActionSet>::OnHeapReset();
// FUNCTION: SHH 0x10632f60 ??1?$TArray@UTAIXMLGoalSet@@@@UAE@XZ
template TArray<TAIXMLGoalSet>::~TArray();
// FUNCTION: SHH 0x10633060 ?OnHeapSwitch@?$TArray@UTAIXMLGoalSet@@@@UAEXXZ
template void TArray<TAIXMLGoalSet>::OnHeapSwitch();
// FUNCTION: SHH 0x106330a0 ?OnHeapReset@?$TArray@UTAIXMLGoalSet@@@@UAEXXZ
template void TArray<TAIXMLGoalSet>::OnHeapReset();
// FUNCTION: SHH 0x10633170 ??1?$TArray@UTAIXMLAction@@@@UAE@XZ
template TArray<TAIXMLAction>::~TArray();
// FUNCTION: SHH 0x10633270 ?OnHeapSwitch@?$TArray@UTAIXMLAction@@@@UAEXXZ
template void TArray<TAIXMLAction>::OnHeapSwitch();
// FUNCTION: SHH 0x106332b0 ?OnHeapReset@?$TArray@UTAIXMLAction@@@@UAEXXZ
template void TArray<TAIXMLAction>::OnHeapReset();
// FUNCTION: SHH 0x10633380 ??1?$TArray@UTAIXMLUseSensor@@@@UAE@XZ
template TArray<TAIXMLUseSensor>::~TArray();
// FUNCTION: SHH 0x10633480 ?OnHeapSwitch@?$TArray@UTAIXMLUseSensor@@@@UAEXXZ
template void TArray<TAIXMLUseSensor>::OnHeapSwitch();
// FUNCTION: SHH 0x106334c0 ?OnHeapReset@?$TArray@UTAIXMLUseSensor@@@@UAEXXZ
template void TArray<TAIXMLUseSensor>::OnHeapReset();
// FUNCTION: SHH 0x10633590 ??1?$TArray@UTAIXMLGoal@@@@UAE@XZ
template TArray<TAIXMLGoal>::~TArray();
// FUNCTION: SHH 0x10633690 ?OnHeapSwitch@?$TArray@UTAIXMLGoal@@@@UAEXXZ
template void TArray<TAIXMLGoal>::OnHeapSwitch();
// FUNCTION: SHH 0x106336d0 ?OnHeapReset@?$TArray@UTAIXMLGoal@@@@UAEXXZ
template void TArray<TAIXMLGoal>::OnHeapReset();
// FUNCTION: SHH 0x106337a0 ??1?$TArray@UTAIXMLSensor@@@@UAE@XZ
template TArray<TAIXMLSensor>::~TArray();
// FUNCTION: SHH 0x106338a0 ?OnHeapSwitch@?$TArray@UTAIXMLSensor@@@@UAEXXZ
template void TArray<TAIXMLSensor>::OnHeapSwitch();
// FUNCTION: SHH 0x106338e0 ?OnHeapReset@?$TArray@UTAIXMLSensor@@@@UAEXXZ
template void TArray<TAIXMLSensor>::OnHeapReset();
// FUNCTION: SHH 0x106339b0 ??0?$TArray@UTAIXMLActivitySet@@@@QAE@XZ
template TArray<TAIXMLActivitySet>::TArray();
// FUNCTION: SHH 0x10633a30 ??1?$TArray@UTAIXMLActivitySet@@@@UAE@XZ
template TArray<TAIXMLActivitySet>::~TArray();
// FUNCTION: SHH 0x10633b30 ?OnHeapSwitch@?$TArray@UTAIXMLActivitySet@@@@UAEXXZ
template void TArray<TAIXMLActivitySet>::OnHeapSwitch();
// FUNCTION: SHH 0x10633b70 ?OnHeapReset@?$TArray@UTAIXMLActivitySet@@@@UAEXXZ
template void TArray<TAIXMLActivitySet>::OnHeapReset();
// FUNCTION: SHH 0x10633c40 ??1?$TArray@UTAIXMLActivity@@@@UAE@XZ
template TArray<TAIXMLActivity>::~TArray();
// FUNCTION: SHH 0x10633d40 ?OnHeapSwitch@?$TArray@UTAIXMLActivity@@@@UAEXXZ
template void TArray<TAIXMLActivity>::OnHeapSwitch();
// FUNCTION: SHH 0x10633d80 ?OnHeapReset@?$TArray@UTAIXMLActivity@@@@UAEXXZ
template void TArray<TAIXMLActivity>::OnHeapReset();
// FUNCTION: SHH 0x10634a70 ??1?$THash@PAUTAIDB_ActionRecord@@@@QAE@XZ
template THash<TAIDB_ActionRecord*>::~THash();
// FUNCTION: SHH 0x10634ac0 ?SetDivisor@?$THash@PAUTAIDB_ActionRecord@@@@QAEXI@Z
template void THash<TAIDB_ActionRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10634ca0 ?Insert@?$THash@PAUTAIDB_ActionRecord@@@@QAE_NIPAUTAIDB_ActionRecord@@@Z
template bool THash<TAIDB_ActionRecord*>::Insert(unsigned int, TAIDB_ActionRecord*);
// FUNCTION: SHH 0x10634dc0 ?Clear@?$THash@PAUTAIDB_ActionRecord@@@@QAEXXZ
template void THash<TAIDB_ActionRecord*>::Clear();
// FUNCTION: SHH 0x10634e60 ??1?$THash@PAUTAIDB_StimulusRecord@@@@QAE@XZ
template THash<TAIDB_StimulusRecord*>::~THash();
// FUNCTION: SHH 0x10634eb0 ?SetDivisor@?$THash@PAUTAIDB_StimulusRecord@@@@QAEXI@Z
template void THash<TAIDB_StimulusRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10635090 ?Insert@?$THash@PAUTAIDB_StimulusRecord@@@@QAE_NIPAUTAIDB_StimulusRecord@@@Z
template bool THash<TAIDB_StimulusRecord*>::Insert(unsigned int, TAIDB_StimulusRecord*);
// FUNCTION: SHH 0x106351b0 ?Clear@?$THash@PAUTAIDB_StimulusRecord@@@@QAEXXZ
template void THash<TAIDB_StimulusRecord*>::Clear();
// FUNCTION: SHH 0x10635250 ??1?$THash@PAUTAIDB_SensorRecord@@@@QAE@XZ
template THash<TAIDB_SensorRecord*>::~THash();
// FUNCTION: SHH 0x106352a0 ?SetDivisor@?$THash@PAUTAIDB_SensorRecord@@@@QAEXI@Z
template void THash<TAIDB_SensorRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10635480 ?Insert@?$THash@PAUTAIDB_SensorRecord@@@@QAE_NIPAUTAIDB_SensorRecord@@@Z
template bool THash<TAIDB_SensorRecord*>::Insert(unsigned int, TAIDB_SensorRecord*);
// FUNCTION: SHH 0x106355a0 ?Clear@?$THash@PAUTAIDB_SensorRecord@@@@QAEXXZ
template void THash<TAIDB_SensorRecord*>::Clear();
// FUNCTION: SHH 0x10635640 ??1?$THash@PAUTAIDB_ActionSetRecord@@@@QAE@XZ
template THash<TAIDB_ActionSetRecord*>::~THash();
// FUNCTION: SHH 0x10635690 ?SetDivisor@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEXI@Z
template void THash<TAIDB_ActionSetRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10635870 ?Insert@?$THash@PAUTAIDB_ActionSetRecord@@@@QAE_NIPAUTAIDB_ActionSetRecord@@@Z
template bool THash<TAIDB_ActionSetRecord*>::Insert(unsigned int, TAIDB_ActionSetRecord*);
// FUNCTION: SHH 0x10635990 ?Clear@?$THash@PAUTAIDB_ActionSetRecord@@@@QAEXXZ
template void THash<TAIDB_ActionSetRecord*>::Clear();
// FUNCTION: SHH 0x10635a30 ??1?$THash@PAUTAIDB_GoalRecord@@@@QAE@XZ
template THash<TAIDB_GoalRecord*>::~THash();
// FUNCTION: SHH 0x10635a80 ?SetDivisor@?$THash@PAUTAIDB_GoalRecord@@@@QAEXI@Z
template void THash<TAIDB_GoalRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10635c60 ?Insert@?$THash@PAUTAIDB_GoalRecord@@@@QAE_NIPAUTAIDB_GoalRecord@@@Z
template bool THash<TAIDB_GoalRecord*>::Insert(unsigned int, TAIDB_GoalRecord*);
// FUNCTION: SHH 0x10635d80 ?Clear@?$THash@PAUTAIDB_GoalRecord@@@@QAEXXZ
template void THash<TAIDB_GoalRecord*>::Clear();
// FUNCTION: SHH 0x10635e20 ??1?$THash@PAUTAIDB_GoalSetRecord@@@@QAE@XZ
template THash<TAIDB_GoalSetRecord*>::~THash();
// FUNCTION: SHH 0x10635e70 ?SetDivisor@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEXI@Z
template void THash<TAIDB_GoalSetRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10636050 ?Insert@?$THash@PAUTAIDB_GoalSetRecord@@@@QAE_NIPAUTAIDB_GoalSetRecord@@@Z
template bool THash<TAIDB_GoalSetRecord*>::Insert(unsigned int, TAIDB_GoalSetRecord*);
// FUNCTION: SHH 0x10636170 ?Clear@?$THash@PAUTAIDB_GoalSetRecord@@@@QAEXXZ
template void THash<TAIDB_GoalSetRecord*>::Clear();
// FUNCTION: SHH 0x10636600 ??1?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE@XZ
template THash<TAIDB_ActivitySetRecord*>::~THash();
// FUNCTION: SHH 0x10636650 ?SetDivisor@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEXI@Z
template void THash<TAIDB_ActivitySetRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10636830 ?Insert@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAE_NIPAUTAIDB_ActivitySetRecord@@@Z
template bool THash<TAIDB_ActivitySetRecord*>::Insert(unsigned int, TAIDB_ActivitySetRecord*);
// FUNCTION: SHH 0x10636950 ?Clear@?$THash@PAUTAIDB_ActivitySetRecord@@@@QAEXXZ
template void THash<TAIDB_ActivitySetRecord*>::Clear();
// FUNCTION: SHH 0x106369f0 ??1?$THash@PAUTAIDB_ActivityRecord@@@@QAE@XZ
template THash<TAIDB_ActivityRecord*>::~THash();
// FUNCTION: SHH 0x10636a40 ?SetDivisor@?$THash@PAUTAIDB_ActivityRecord@@@@QAEXI@Z
template void THash<TAIDB_ActivityRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10636c20 ?Insert@?$THash@PAUTAIDB_ActivityRecord@@@@QAE_NIPAUTAIDB_ActivityRecord@@@Z
template bool THash<TAIDB_ActivityRecord*>::Insert(unsigned int, TAIDB_ActivityRecord*);
// FUNCTION: SHH 0x10636d40 ?Clear@?$THash@PAUTAIDB_ActivityRecord@@@@QAEXXZ
template void THash<TAIDB_ActivityRecord*>::Clear();
// FUNCTION: SHH 0x106388f0 ?At@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEAAUTXMLNavmeshFacePropFlag@@H@Z
template TXMLNavmeshFacePropFlag& TArray<TXMLNavmeshFacePropFlag>::At(int);
// FUNCTION: SHH 0x106389e0 ?Add@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEHABUTXMLNavmeshFacePropFlag@@@Z
template int TArray<TXMLNavmeshFacePropFlag>::Add(TXMLNavmeshFacePropFlag const&);
// FUNCTION: SHH 0x10638b90 ??$Destroy@PAUTXMLNavmeshFacePropFlag@@@opt@@YAXPAUTXMLNavmeshFacePropFlag@@0@Z
template void opt::Destroy<TXMLNavmeshFacePropFlag*>(TXMLNavmeshFacePropFlag*, TXMLNavmeshFacePropFlag*);
// FUNCTION: SHH 0x10638bf0 ?At@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEAAUTXMLNavmeshEdgePropFlag@@H@Z
template TXMLNavmeshEdgePropFlag& TArray<TXMLNavmeshEdgePropFlag>::At(int);
// FUNCTION: SHH 0x10638ce0 ?Add@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEHABUTXMLNavmeshEdgePropFlag@@@Z
template int TArray<TXMLNavmeshEdgePropFlag>::Add(TXMLNavmeshEdgePropFlag const&);
// FUNCTION: SHH 0x10638e90 ??$Destroy@PAUTXMLNavmeshEdgePropFlag@@@opt@@YAXPAUTXMLNavmeshEdgePropFlag@@0@Z
template void opt::Destroy<TXMLNavmeshEdgePropFlag*>(TXMLNavmeshEdgePropFlag*, TXMLNavmeshEdgePropFlag*);
// FUNCTION: SHH 0x10638ef0 ?At@?$TArray@UTAIXMLStimulusType@@@@QAEAAUTAIXMLStimulusType@@H@Z
template TAIXMLStimulusType& TArray<TAIXMLStimulusType>::At(int);
// FUNCTION: SHH 0x10638ff0 ??$Destroy@PAUTAIXMLStimulusType@@@opt@@YAXPAUTAIXMLStimulusType@@0@Z
template void opt::Destroy<TAIXMLStimulusType*>(TAIXMLStimulusType*, TAIXMLStimulusType*);
// FUNCTION: SHH 0x10639050 ??$Destroy@PAUTAIXMLAttributeSetStanceData@@@opt@@YAXPAUTAIXMLAttributeSetStanceData@@0@Z
template void opt::Destroy<TAIXMLAttributeSetStanceData*>(TAIXMLAttributeSetStanceData*, TAIXMLAttributeSetStanceData*);
// FUNCTION: SHH 0x10639100 ?At@?$TArray@UTAIXMLActionSetEntry@@@@QAEAAUTAIXMLActionSetEntry@@H@Z
template TAIXMLActionSetEntry& TArray<TAIXMLActionSetEntry>::At(int);
// FUNCTION: SHH 0x106391f0 ?At@?$TArray@UTAIXMLActionSet@@@@QAEAAUTAIXMLActionSet@@H@Z
template TAIXMLActionSet& TArray<TAIXMLActionSet>::At(int);
// FUNCTION: SHH 0x106392e0 ??$Destroy@PAUTAIXMLActionSet@@@opt@@YAXPAUTAIXMLActionSet@@0@Z
template void opt::Destroy<TAIXMLActionSet*>(TAIXMLActionSet*, TAIXMLActionSet*);
// FUNCTION: SHH 0x10639390 ??1?$TArray@UTAIXMLActionSetEntry@@@@UAE@XZ
template TArray<TAIXMLActionSetEntry>::~TArray();
// FUNCTION: SHH 0x10639490 ?OnHeapSwitch@?$TArray@UTAIXMLActionSetEntry@@@@UAEXXZ
template void TArray<TAIXMLActionSetEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x106394d0 ?OnHeapReset@?$TArray@UTAIXMLActionSetEntry@@@@UAEXXZ
template void TArray<TAIXMLActionSetEntry>::OnHeapReset();
// FUNCTION: SHH 0x106395e0 ??$Destroy@PAUTAIXMLActionSetEntry@@@opt@@YAXPAUTAIXMLActionSetEntry@@0@Z
template void opt::Destroy<TAIXMLActionSetEntry*>(TAIXMLActionSetEntry*, TAIXMLActionSetEntry*);
// FUNCTION: SHH 0x10639640 ?At@?$TArray@UTAIXMLGoalSetEntry@@@@QAEAAUTAIXMLGoalSetEntry@@H@Z
template TAIXMLGoalSetEntry& TArray<TAIXMLGoalSetEntry>::At(int);
// FUNCTION: SHH 0x10639730 ?At@?$TArray@UTAIXMLGoalSet@@@@QAEAAUTAIXMLGoalSet@@H@Z
template TAIXMLGoalSet& TArray<TAIXMLGoalSet>::At(int);
// FUNCTION: SHH 0x10639820 ??$Destroy@PAUTAIXMLGoalSet@@@opt@@YAXPAUTAIXMLGoalSet@@0@Z
template void opt::Destroy<TAIXMLGoalSet*>(TAIXMLGoalSet*, TAIXMLGoalSet*);
// FUNCTION: SHH 0x106398d0 ??1?$TArray@UTAIXMLGoalSetEntry@@@@UAE@XZ
template TArray<TAIXMLGoalSetEntry>::~TArray();
// FUNCTION: SHH 0x106399d0 ?OnHeapSwitch@?$TArray@UTAIXMLGoalSetEntry@@@@UAEXXZ
template void TArray<TAIXMLGoalSetEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10639a10 ?OnHeapReset@?$TArray@UTAIXMLGoalSetEntry@@@@UAEXXZ
template void TArray<TAIXMLGoalSetEntry>::OnHeapReset();
// FUNCTION: SHH 0x10639b20 ??$Destroy@PAUTAIXMLGoalSetEntry@@@opt@@YAXPAUTAIXMLGoalSetEntry@@0@Z
template void opt::Destroy<TAIXMLGoalSetEntry*>(TAIXMLGoalSetEntry*, TAIXMLGoalSetEntry*);
// FUNCTION: SHH 0x10639b80 ?At@?$TArray@UTAIXMLAction@@@@QAEAAUTAIXMLAction@@H@Z
template TAIXMLAction& TArray<TAIXMLAction>::At(int);
// FUNCTION: SHH 0x10639c80 ??$Destroy@PAUTAIXMLAction@@@opt@@YAXPAUTAIXMLAction@@0@Z
template void opt::Destroy<TAIXMLAction*>(TAIXMLAction*, TAIXMLAction*);
// FUNCTION: SHH 0x10639ce0 ?At@?$TArray@UTAIXMLUseSensor@@@@QAEAAUTAIXMLUseSensor@@H@Z
template TAIXMLUseSensor& TArray<TAIXMLUseSensor>::At(int);
// FUNCTION: SHH 0x10639dd0 ??$Destroy@PAUTAIXMLUseSensor@@@opt@@YAXPAUTAIXMLUseSensor@@0@Z
template void opt::Destroy<TAIXMLUseSensor*>(TAIXMLUseSensor*, TAIXMLUseSensor*);
// FUNCTION: SHH 0x10639e30 ?At@?$TArray@UTAIXMLGoal@@@@QAEAAUTAIXMLGoal@@H@Z
template TAIXMLGoal& TArray<TAIXMLGoal>::At(int);
// FUNCTION: SHH 0x10639f30 ??$Destroy@PAUTAIXMLGoal@@@opt@@YAXPAUTAIXMLGoal@@0@Z
template void opt::Destroy<TAIXMLGoal*>(TAIXMLGoal*, TAIXMLGoal*);
// FUNCTION: SHH 0x10639f90 ?At@?$TArray@UTAIXMLSensorStimulusType@@@@QAEAAUTAIXMLSensorStimulusType@@H@Z
template TAIXMLSensorStimulusType& TArray<TAIXMLSensorStimulusType>::At(int);
// FUNCTION: SHH 0x1063a080 ?At@?$TArray@UTAIXMLSensor@@@@QAEAAUTAIXMLSensor@@H@Z
template TAIXMLSensor& TArray<TAIXMLSensor>::At(int);
// FUNCTION: SHH 0x1063a180 ??$Destroy@PAUTAIXMLSensor@@@opt@@YAXPAUTAIXMLSensor@@0@Z
template void opt::Destroy<TAIXMLSensor*>(TAIXMLSensor*, TAIXMLSensor*);
// FUNCTION: SHH 0x1063a1e0 ?At@?$TArray@UTAIXMLActivitySetEntry@@@@QAEAAUTAIXMLActivitySetEntry@@H@Z
template TAIXMLActivitySetEntry& TArray<TAIXMLActivitySetEntry>::At(int);
// FUNCTION: SHH 0x1063a2d0 ?At@?$TArray@UTAIXMLActivitySet@@@@QAEAAUTAIXMLActivitySet@@H@Z
template TAIXMLActivitySet& TArray<TAIXMLActivitySet>::At(int);
// FUNCTION: SHH 0x1063a3c0 ??$Destroy@PAUTAIXMLActivitySet@@@opt@@YAXPAUTAIXMLActivitySet@@0@Z
template void opt::Destroy<TAIXMLActivitySet*>(TAIXMLActivitySet*, TAIXMLActivitySet*);
// FUNCTION: SHH 0x1063a470 ??1?$TArray@UTAIXMLActivitySetEntry@@@@UAE@XZ
template TArray<TAIXMLActivitySetEntry>::~TArray();
// FUNCTION: SHH 0x1063a570 ?OnHeapSwitch@?$TArray@UTAIXMLActivitySetEntry@@@@UAEXXZ
template void TArray<TAIXMLActivitySetEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x1063a5b0 ?OnHeapReset@?$TArray@UTAIXMLActivitySetEntry@@@@UAEXXZ
template void TArray<TAIXMLActivitySetEntry>::OnHeapReset();
// FUNCTION: SHH 0x1063a6c0 ??$Destroy@PAUTAIXMLActivitySetEntry@@@opt@@YAXPAUTAIXMLActivitySetEntry@@0@Z
template void opt::Destroy<TAIXMLActivitySetEntry*>(TAIXMLActivitySetEntry*, TAIXMLActivitySetEntry*);
// FUNCTION: SHH 0x1063a720 ?At@?$TArray@UTAIXMLActivity@@@@QAEAAUTAIXMLActivity@@H@Z
template TAIXMLActivity& TArray<TAIXMLActivity>::At(int);
// FUNCTION: SHH 0x1063a810 ??$Destroy@PAUTAIXMLActivity@@@opt@@YAXPAUTAIXMLActivity@@0@Z
template void opt::Destroy<TAIXMLActivity*>(TAIXMLActivity*, TAIXMLActivity*);
// FUNCTION: SHH 0x1063af50 ?FreeNode@?$THash@PAUTAIDB_ActionRecord@@@@IAEXPAUTHashNode@1@@Z
template void THash<TAIDB_ActionRecord*>::FreeNode(THash<TAIDB_ActionRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b120 ?FreeNode@?$THash@PAUTAIDB_StimulusRecord@@@@IAEXPAUTHashNode@1@@Z
template void THash<TAIDB_StimulusRecord*>::FreeNode(THash<TAIDB_StimulusRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b2f0 ?FreeNode@?$THash@PAUTAIDB_SensorRecord@@@@IAEXPAUTHashNode@1@@Z
template void THash<TAIDB_SensorRecord*>::FreeNode(THash<TAIDB_SensorRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b4c0 ?FreeNode@?$THash@PAUTAIDB_ActionSetRecord@@@@IAEXPAUTHashNode@1@@Z
template void THash<TAIDB_ActionSetRecord*>::FreeNode(THash<TAIDB_ActionSetRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b690 ?FreeNode@?$THash@PAUTAIDB_GoalRecord@@@@IAEXPAUTHashNode@1@@Z
template void THash<TAIDB_GoalRecord*>::FreeNode(THash<TAIDB_GoalRecord*>::THashNode*);
// FUNCTION: SHH 0x1063b860 ?FreeNode@?$THash@PAUTAIDB_GoalSetRecord@@@@IAEXPAUTHashNode@1@@Z
template void THash<TAIDB_GoalSetRecord*>::FreeNode(THash<TAIDB_GoalSetRecord*>::THashNode*);
// FUNCTION: SHH 0x1063bc00 ?FreeNode@?$THash@PAUTAIDB_ActivitySetRecord@@@@IAEXPAUTHashNode@1@@Z
template void THash<TAIDB_ActivitySetRecord*>::FreeNode(THash<TAIDB_ActivitySetRecord*>::THashNode*);
// FUNCTION: SHH 0x1063bdd0 ?FreeNode@?$THash@PAUTAIDB_ActivityRecord@@@@IAEXPAUTHashNode@1@@Z
template void THash<TAIDB_ActivityRecord*>::FreeNode(THash<TAIDB_ActivityRecord*>::THashNode*);
// FUNCTION: SHH 0x10645990 ??1?$TArray@UTAIXMLSensorStimulusType@@@@UAE@XZ
template TArray<TAIXMLSensorStimulusType>::~TArray();
// FUNCTION: SHH 0x10645a90 ?OnHeapSwitch@?$TArray@UTAIXMLSensorStimulusType@@@@UAEXXZ
template void TArray<TAIXMLSensorStimulusType>::OnHeapSwitch();
// FUNCTION: SHH 0x10645ad0 ?OnHeapReset@?$TArray@UTAIXMLSensorStimulusType@@@@UAEXXZ
template void TArray<TAIXMLSensorStimulusType>::OnHeapReset();
// FUNCTION: SHH 0x10645be0 ??$Destroy@PAUTAIXMLSensorStimulusType@@@opt@@YAXPAUTAIXMLSensorStimulusType@@0@Z
template void opt::Destroy<TAIXMLSensorStimulusType*>(TAIXMLSensorStimulusType*, TAIXMLSensorStimulusType*);
// FUNCTION: SHH 0x10645f00 ?Expand@?$TArray@UTXMLNavmeshFacePropFlag@@@@AAEXH@Z
template void TArray<TXMLNavmeshFacePropFlag>::Expand(int);
// FUNCTION: SHH 0x10645fa0 ?MoveToNewBuffer@?$TArray@UTXMLNavmeshFacePropFlag@@@@AAEXXZ
template void TArray<TXMLNavmeshFacePropFlag>::MoveToNewBuffer();
// FUNCTION: SHH 0x10646080 ?Expand@?$TArray@UTXMLNavmeshEdgePropFlag@@@@AAEXH@Z
template void TArray<TXMLNavmeshEdgePropFlag>::Expand(int);
// FUNCTION: SHH 0x10646120 ?MoveToNewBuffer@?$TArray@UTXMLNavmeshEdgePropFlag@@@@AAEXXZ
template void TArray<TXMLNavmeshEdgePropFlag>::MoveToNewBuffer();
// FUNCTION: SHH 0x1064db00 ??4?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLNavmeshFacePropFlag>& TArray<TXMLNavmeshFacePropFlag>::operator=(TArray<TXMLNavmeshFacePropFlag> const&);
// FUNCTION: SHH 0x1064dbe0 ?Erase@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXPAUTXMLNavmeshFacePropFlag@@0@Z
template void TArray<TXMLNavmeshFacePropFlag>::Erase(TXMLNavmeshFacePropFlag*, TXMLNavmeshFacePropFlag*);
// FUNCTION: SHH 0x1064dcd0 ?SetAllocLength@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXH@Z
template void TArray<TXMLNavmeshFacePropFlag>::SetAllocLength(int);
// FUNCTION: SHH 0x1064dea0 ?Allocate@?$TArray@UTXMLNavmeshFacePropFlag@@@@CAPAUTXMLNavmeshFacePropFlag@@H@Z
template TXMLNavmeshFacePropFlag* TArray<TXMLNavmeshFacePropFlag>::Allocate(int);
// FUNCTION: SHH 0x1064def0 ??4?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLNavmeshEdgePropFlag>& TArray<TXMLNavmeshEdgePropFlag>::operator=(TArray<TXMLNavmeshEdgePropFlag> const&);
// FUNCTION: SHH 0x1064dfd0 ?Erase@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXPAUTXMLNavmeshEdgePropFlag@@0@Z
template void TArray<TXMLNavmeshEdgePropFlag>::Erase(TXMLNavmeshEdgePropFlag*, TXMLNavmeshEdgePropFlag*);
// FUNCTION: SHH 0x1064e0c0 ?SetAllocLength@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXH@Z
template void TArray<TXMLNavmeshEdgePropFlag>::SetAllocLength(int);
// FUNCTION: SHH 0x1064e290 ?Allocate@?$TArray@UTXMLNavmeshEdgePropFlag@@@@CAPAUTXMLNavmeshEdgePropFlag@@H@Z
template TXMLNavmeshEdgePropFlag* TArray<TXMLNavmeshEdgePropFlag>::Allocate(int);
// FUNCTION: SHH 0x1064e2e0 ??4?$TArray@UTAIXMLStimulusType@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLStimulusType>& TArray<TAIXMLStimulusType>::operator=(TArray<TAIXMLStimulusType> const&);
// FUNCTION: SHH 0x1064e3c0 ?Add@?$TArray@UTAIXMLStimulusType@@@@QAEHABUTAIXMLStimulusType@@@Z
template int TArray<TAIXMLStimulusType>::Add(TAIXMLStimulusType const&);
// FUNCTION: SHH 0x1064e820 ?Erase@?$TArray@UTAIXMLStimulusType@@@@QAEXPAUTAIXMLStimulusType@@0@Z
template void TArray<TAIXMLStimulusType>::Erase(TAIXMLStimulusType*, TAIXMLStimulusType*);
// FUNCTION: SHH 0x1064e920 ?Expand@?$TArray@UTAIXMLStimulusType@@@@AAEXH@Z
template void TArray<TAIXMLStimulusType>::Expand(int);
// FUNCTION: SHH 0x1064e9c0 ?SetAllocLength@?$TArray@UTAIXMLStimulusType@@@@QAEXH@Z
template void TArray<TAIXMLStimulusType>::SetAllocLength(int);
// FUNCTION: SHH 0x1064eb80 ??4?$TArray@UTAIXMLActionSet@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLActionSet>& TArray<TAIXMLActionSet>::operator=(TArray<TAIXMLActionSet> const&);
// FUNCTION: SHH 0x1064ec60 ?Add@?$TArray@UTAIXMLActionSet@@@@QAEHABUTAIXMLActionSet@@@Z
template int TArray<TAIXMLActionSet>::Add(TAIXMLActionSet const&);
// FUNCTION: SHH 0x1064ef50 ??0?$TArray@UTAIXMLActionSetEntry@@@@QAE@ABU0@@Z
template TArray<TAIXMLActionSetEntry>::TArray(TArray<TAIXMLActionSetEntry> const&);
// FUNCTION: SHH 0x1064f020 ?Erase@?$TArray@UTAIXMLActionSet@@@@QAEXPAUTAIXMLActionSet@@0@Z
template void TArray<TAIXMLActionSet>::Erase(TAIXMLActionSet*, TAIXMLActionSet*);
// FUNCTION: SHH 0x1064f120 ?Expand@?$TArray@UTAIXMLActionSet@@@@AAEXH@Z
template void TArray<TAIXMLActionSet>::Expand(int);
// FUNCTION: SHH 0x1064f1c0 ?SetAllocLength@?$TArray@UTAIXMLActionSet@@@@QAEXH@Z
template void TArray<TAIXMLActionSet>::SetAllocLength(int);
// FUNCTION: SHH 0x1064f330 ??4?$TArray@UTAIXMLGoalSet@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLGoalSet>& TArray<TAIXMLGoalSet>::operator=(TArray<TAIXMLGoalSet> const&);
// FUNCTION: SHH 0x1064f410 ?Add@?$TArray@UTAIXMLGoalSet@@@@QAEHABUTAIXMLGoalSet@@@Z
template int TArray<TAIXMLGoalSet>::Add(TAIXMLGoalSet const&);
// FUNCTION: SHH 0x1064f700 ??0?$TArray@UTAIXMLGoalSetEntry@@@@QAE@ABU0@@Z
template TArray<TAIXMLGoalSetEntry>::TArray(TArray<TAIXMLGoalSetEntry> const&);
// FUNCTION: SHH 0x1064f7d0 ?Erase@?$TArray@UTAIXMLGoalSet@@@@QAEXPAUTAIXMLGoalSet@@0@Z
template void TArray<TAIXMLGoalSet>::Erase(TAIXMLGoalSet*, TAIXMLGoalSet*);
// FUNCTION: SHH 0x1064f8d0 ?Expand@?$TArray@UTAIXMLGoalSet@@@@AAEXH@Z
template void TArray<TAIXMLGoalSet>::Expand(int);
// FUNCTION: SHH 0x1064f970 ?SetAllocLength@?$TArray@UTAIXMLGoalSet@@@@QAEXH@Z
template void TArray<TAIXMLGoalSet>::SetAllocLength(int);
// FUNCTION: SHH 0x1064fae0 ??4?$TArray@UTAIXMLAction@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLAction>& TArray<TAIXMLAction>::operator=(TArray<TAIXMLAction> const&);
// FUNCTION: SHH 0x1064fbc0 ?Add@?$TArray@UTAIXMLAction@@@@QAEHABUTAIXMLAction@@@Z
template int TArray<TAIXMLAction>::Add(TAIXMLAction const&);
// FUNCTION: SHH 0x10650000 ?Erase@?$TArray@UTAIXMLAction@@@@QAEXPAUTAIXMLAction@@0@Z
template void TArray<TAIXMLAction>::Erase(TAIXMLAction*, TAIXMLAction*);
// FUNCTION: SHH 0x10650100 ?Expand@?$TArray@UTAIXMLAction@@@@AAEXH@Z
template void TArray<TAIXMLAction>::Expand(int);
// FUNCTION: SHH 0x106501a0 ?SetAllocLength@?$TArray@UTAIXMLAction@@@@QAEXH@Z
template void TArray<TAIXMLAction>::SetAllocLength(int);
// FUNCTION: SHH 0x10650320 ??4?$TArray@UTAIXMLGoal@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLGoal>& TArray<TAIXMLGoal>::operator=(TArray<TAIXMLGoal> const&);
// FUNCTION: SHH 0x10650400 ?Add@?$TArray@UTAIXMLGoal@@@@QAEHABUTAIXMLGoal@@@Z
template int TArray<TAIXMLGoal>::Add(TAIXMLGoal const&);
// FUNCTION: SHH 0x10650890 ??0?$TArray@UTAIXMLUseSensor@@@@QAE@ABU0@@Z
template TArray<TAIXMLUseSensor>::TArray(TArray<TAIXMLUseSensor> const&);
// FUNCTION: SHH 0x10650960 ?Erase@?$TArray@UTAIXMLGoal@@@@QAEXPAUTAIXMLGoal@@0@Z
template void TArray<TAIXMLGoal>::Erase(TAIXMLGoal*, TAIXMLGoal*);
// FUNCTION: SHH 0x10650a60 ?Expand@?$TArray@UTAIXMLGoal@@@@AAEXH@Z
template void TArray<TAIXMLGoal>::Expand(int);
// FUNCTION: SHH 0x10650b00 ?SetAllocLength@?$TArray@UTAIXMLGoal@@@@QAEXH@Z
template void TArray<TAIXMLGoal>::SetAllocLength(int);
// FUNCTION: SHH 0x10650c80 ??4?$TArray@UTAIXMLSensor@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLSensor>& TArray<TAIXMLSensor>::operator=(TArray<TAIXMLSensor> const&);
// FUNCTION: SHH 0x10650d60 ?Add@?$TArray@UTAIXMLSensor@@@@QAEHABUTAIXMLSensor@@@Z
template int TArray<TAIXMLSensor>::Add(TAIXMLSensor const&);
// FUNCTION: SHH 0x106510f0 ??0?$TArray@UTAIXMLSensorStimulusType@@@@QAE@ABU0@@Z
template TArray<TAIXMLSensorStimulusType>::TArray(TArray<TAIXMLSensorStimulusType> const&);
// FUNCTION: SHH 0x106511c0 ?Erase@?$TArray@UTAIXMLSensor@@@@QAEXPAUTAIXMLSensor@@0@Z
template void TArray<TAIXMLSensor>::Erase(TAIXMLSensor*, TAIXMLSensor*);
// FUNCTION: SHH 0x106512c0 ?Expand@?$TArray@UTAIXMLSensor@@@@AAEXH@Z
template void TArray<TAIXMLSensor>::Expand(int);
// FUNCTION: SHH 0x10651360 ?SetAllocLength@?$TArray@UTAIXMLSensor@@@@QAEXH@Z
template void TArray<TAIXMLSensor>::SetAllocLength(int);
// FUNCTION: SHH 0x106514e0 ??4?$TArray@UTAIXMLActivitySet@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLActivitySet>& TArray<TAIXMLActivitySet>::operator=(TArray<TAIXMLActivitySet> const&);
// FUNCTION: SHH 0x106515c0 ?Add@?$TArray@UTAIXMLActivitySet@@@@QAEHABUTAIXMLActivitySet@@@Z
template int TArray<TAIXMLActivitySet>::Add(TAIXMLActivitySet const&);
// FUNCTION: SHH 0x106518b0 ??0?$TArray@UTAIXMLActivitySetEntry@@@@QAE@ABU0@@Z
template TArray<TAIXMLActivitySetEntry>::TArray(TArray<TAIXMLActivitySetEntry> const&);
// FUNCTION: SHH 0x10651980 ?Erase@?$TArray@UTAIXMLActivitySet@@@@QAEXPAUTAIXMLActivitySet@@0@Z
template void TArray<TAIXMLActivitySet>::Erase(TAIXMLActivitySet*, TAIXMLActivitySet*);
// FUNCTION: SHH 0x10651a80 ?Expand@?$TArray@UTAIXMLActivitySet@@@@AAEXH@Z
template void TArray<TAIXMLActivitySet>::Expand(int);
// FUNCTION: SHH 0x10651b20 ?SetAllocLength@?$TArray@UTAIXMLActivitySet@@@@QAEXH@Z
template void TArray<TAIXMLActivitySet>::SetAllocLength(int);
// FUNCTION: SHH 0x10651c90 ??4?$TArray@UTAIXMLActivity@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLActivity>& TArray<TAIXMLActivity>::operator=(TArray<TAIXMLActivity> const&);
// FUNCTION: SHH 0x10651d70 ?Add@?$TArray@UTAIXMLActivity@@@@QAEHABUTAIXMLActivity@@@Z
template int TArray<TAIXMLActivity>::Add(TAIXMLActivity const&);
// FUNCTION: SHH 0x106529d0 ?At@?$TArray@UTXMLCustomField@@@@QAEAAUTXMLCustomField@@H@Z
template TXMLCustomField& TArray<TXMLCustomField>::At(int);
// FUNCTION: SHH 0x10652ac0 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLCustomField>(TXMLPropertyFormatter&, char const*, TArray<TXMLCustomField>&, int);
// FUNCTION: SHH 0x10652ca0 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLCustomField>(TXMLPropertyFormatter&, char const*, TArray<TXMLCustomField>&, int);
// FUNCTION: SHH 0x10652e10 ??$XML_ElementList@UTXMLCustomField@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCustomField@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLCustomField>(TXMLPropertyFormatter&, char const*, TArray<TXMLCustomField>&, int);
// FUNCTION: SHH 0x10653170 ?SetLength@?$TArray@UTXMLCustomField@@@@QAEXHABUTXMLCustomField@@@Z
template void TArray<TXMLCustomField>::SetLength(int, TXMLCustomField const&);
// FUNCTION: SHH 0x106533d0 ?Erase@?$TArray@UTAIXMLActivity@@@@QAEXPAUTAIXMLActivity@@0@Z
template void TArray<TAIXMLActivity>::Erase(TAIXMLActivity*, TAIXMLActivity*);
// FUNCTION: SHH 0x106534e0 ?Expand@?$TArray@UTAIXMLActivity@@@@AAEXH@Z
template void TArray<TAIXMLActivity>::Expand(int);
// FUNCTION: SHH 0x10653580 ?SetAllocLength@?$TArray@UTAIXMLActivity@@@@QAEXH@Z
template void TArray<TAIXMLActivity>::SetAllocLength(int);
// FUNCTION: SHH 0x10657e10 ?Reset@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXXZ
template void TArray<TXMLNavmeshFacePropFlag>::Reset();
// FUNCTION: SHH 0x10657ed0 ?Add@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXABU1@@Z
template void TArray<TXMLNavmeshFacePropFlag>::Add(TArray<TXMLNavmeshFacePropFlag> const&);
// FUNCTION: SHH 0x10658010 ?Reset@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXXZ
template void TArray<TXMLNavmeshEdgePropFlag>::Reset();
// FUNCTION: SHH 0x106580d0 ?Add@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXABU1@@Z
template void TArray<TXMLNavmeshEdgePropFlag>::Add(TArray<TXMLNavmeshEdgePropFlag> const&);
// FUNCTION: SHH 0x10658210 ?Reset@?$TArray@UTAIXMLStimulusType@@@@QAEXXZ
template void TArray<TAIXMLStimulusType>::Reset();
// FUNCTION: SHH 0x106582d0 ?Add@?$TArray@UTAIXMLStimulusType@@@@QAEXABU1@@Z
template void TArray<TAIXMLStimulusType>::Add(TArray<TAIXMLStimulusType> const&);
// FUNCTION: SHH 0x10658370 ?Allocate@?$TArray@UTAIXMLStimulusType@@@@CAPAUTAIXMLStimulusType@@H@Z
template TAIXMLStimulusType* TArray<TAIXMLStimulusType>::Allocate(int);
// FUNCTION: SHH 0x106583c0 ?MoveToNewBuffer@?$TArray@UTAIXMLStimulusType@@@@AAEXXZ
template void TArray<TAIXMLStimulusType>::MoveToNewBuffer();
// FUNCTION: SHH 0x10658510 ??4?$TArray@UTAIXMLActionSetEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLActionSetEntry>& TArray<TAIXMLActionSetEntry>::operator=(TArray<TAIXMLActionSetEntry> const&);
// FUNCTION: SHH 0x106585f0 ?Add@?$TArray@UTAIXMLActionSetEntry@@@@QAEHABUTAIXMLActionSetEntry@@@Z
template int TArray<TAIXMLActionSetEntry>::Add(TAIXMLActionSetEntry const&);
// FUNCTION: SHH 0x106587e0 ?Erase@?$TArray@UTAIXMLActionSetEntry@@@@QAEXPAUTAIXMLActionSetEntry@@0@Z
template void TArray<TAIXMLActionSetEntry>::Erase(TAIXMLActionSetEntry*, TAIXMLActionSetEntry*);
// FUNCTION: SHH 0x106588c0 ?Expand@?$TArray@UTAIXMLActionSetEntry@@@@AAEXH@Z
template void TArray<TAIXMLActionSetEntry>::Expand(int);
// FUNCTION: SHH 0x10658960 ?SetAllocLength@?$TArray@UTAIXMLActionSetEntry@@@@QAEXH@Z
template void TArray<TAIXMLActionSetEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10658ad0 ?Add@?$TArray@UTAIXMLActionSetEntry@@@@QAEXABU1@@Z
template void TArray<TAIXMLActionSetEntry>::Add(TArray<TAIXMLActionSetEntry> const&);
// FUNCTION: SHH 0x10658b60 ?Allocate@?$TArray@UTAIXMLActionSetEntry@@@@CAPAUTAIXMLActionSetEntry@@H@Z
template TAIXMLActionSetEntry* TArray<TAIXMLActionSetEntry>::Allocate(int);
// FUNCTION: SHH 0x10658bb0 ?MoveToNewBuffer@?$TArray@UTAIXMLActionSetEntry@@@@AAEXXZ
template void TArray<TAIXMLActionSetEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10658cf0 ?Reset@?$TArray@UTAIXMLActionSet@@@@QAEXXZ
template void TArray<TAIXMLActionSet>::Reset();
// FUNCTION: SHH 0x10658db0 ?Add@?$TArray@UTAIXMLActionSet@@@@QAEXABU1@@Z
template void TArray<TAIXMLActionSet>::Add(TArray<TAIXMLActionSet> const&);
// FUNCTION: SHH 0x10658e40 ?Allocate@?$TArray@UTAIXMLActionSet@@@@CAPAUTAIXMLActionSet@@H@Z
template TAIXMLActionSet* TArray<TAIXMLActionSet>::Allocate(int);
// FUNCTION: SHH 0x10658e90 ?MoveToNewBuffer@?$TArray@UTAIXMLActionSet@@@@AAEXXZ
template void TArray<TAIXMLActionSet>::MoveToNewBuffer();
// FUNCTION: SHH 0x10658fc0 ??4?$TArray@UTAIXMLGoalSetEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLGoalSetEntry>& TArray<TAIXMLGoalSetEntry>::operator=(TArray<TAIXMLGoalSetEntry> const&);
// FUNCTION: SHH 0x106590a0 ?Add@?$TArray@UTAIXMLGoalSetEntry@@@@QAEHABUTAIXMLGoalSetEntry@@@Z
template int TArray<TAIXMLGoalSetEntry>::Add(TAIXMLGoalSetEntry const&);
// FUNCTION: SHH 0x10659290 ?Erase@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXPAUTAIXMLGoalSetEntry@@0@Z
template void TArray<TAIXMLGoalSetEntry>::Erase(TAIXMLGoalSetEntry*, TAIXMLGoalSetEntry*);
// FUNCTION: SHH 0x10659370 ?Expand@?$TArray@UTAIXMLGoalSetEntry@@@@AAEXH@Z
template void TArray<TAIXMLGoalSetEntry>::Expand(int);
// FUNCTION: SHH 0x10659410 ?SetAllocLength@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXH@Z
template void TArray<TAIXMLGoalSetEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10659580 ?Add@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXABU1@@Z
template void TArray<TAIXMLGoalSetEntry>::Add(TArray<TAIXMLGoalSetEntry> const&);
// FUNCTION: SHH 0x10659610 ?Allocate@?$TArray@UTAIXMLGoalSetEntry@@@@CAPAUTAIXMLGoalSetEntry@@H@Z
template TAIXMLGoalSetEntry* TArray<TAIXMLGoalSetEntry>::Allocate(int);
// FUNCTION: SHH 0x10659660 ?MoveToNewBuffer@?$TArray@UTAIXMLGoalSetEntry@@@@AAEXXZ
template void TArray<TAIXMLGoalSetEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x106597a0 ?Reset@?$TArray@UTAIXMLGoalSet@@@@QAEXXZ
template void TArray<TAIXMLGoalSet>::Reset();
// FUNCTION: SHH 0x10659860 ?Add@?$TArray@UTAIXMLGoalSet@@@@QAEXABU1@@Z
template void TArray<TAIXMLGoalSet>::Add(TArray<TAIXMLGoalSet> const&);
// FUNCTION: SHH 0x106598f0 ?Allocate@?$TArray@UTAIXMLGoalSet@@@@CAPAUTAIXMLGoalSet@@H@Z
template TAIXMLGoalSet* TArray<TAIXMLGoalSet>::Allocate(int);
// FUNCTION: SHH 0x10659940 ?MoveToNewBuffer@?$TArray@UTAIXMLGoalSet@@@@AAEXXZ
template void TArray<TAIXMLGoalSet>::MoveToNewBuffer();
// FUNCTION: SHH 0x10659a70 ?Reset@?$TArray@UTAIXMLAction@@@@QAEXXZ
template void TArray<TAIXMLAction>::Reset();
// FUNCTION: SHH 0x10659b30 ?Add@?$TArray@UTAIXMLAction@@@@QAEXABU1@@Z
template void TArray<TAIXMLAction>::Add(TArray<TAIXMLAction> const&);
// FUNCTION: SHH 0x10659bd0 ?Allocate@?$TArray@UTAIXMLAction@@@@CAPAUTAIXMLAction@@H@Z
template TAIXMLAction* TArray<TAIXMLAction>::Allocate(int);
// FUNCTION: SHH 0x10659c20 ?MoveToNewBuffer@?$TArray@UTAIXMLAction@@@@AAEXXZ
template void TArray<TAIXMLAction>::MoveToNewBuffer();
// FUNCTION: SHH 0x10659d70 ??4?$TArray@UTAIXMLUseSensor@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLUseSensor>& TArray<TAIXMLUseSensor>::operator=(TArray<TAIXMLUseSensor> const&);
// FUNCTION: SHH 0x10659e50 ?Add@?$TArray@UTAIXMLUseSensor@@@@QAEHABUTAIXMLUseSensor@@@Z
template int TArray<TAIXMLUseSensor>::Add(TAIXMLUseSensor const&);
// FUNCTION: SHH 0x1065a040 ?Erase@?$TArray@UTAIXMLUseSensor@@@@QAEXPAUTAIXMLUseSensor@@0@Z
template void TArray<TAIXMLUseSensor>::Erase(TAIXMLUseSensor*, TAIXMLUseSensor*);
// FUNCTION: SHH 0x1065a120 ?Expand@?$TArray@UTAIXMLUseSensor@@@@AAEXH@Z
template void TArray<TAIXMLUseSensor>::Expand(int);
// FUNCTION: SHH 0x1065a1c0 ?SetAllocLength@?$TArray@UTAIXMLUseSensor@@@@QAEXH@Z
template void TArray<TAIXMLUseSensor>::SetAllocLength(int);
// FUNCTION: SHH 0x1065a330 ?Add@?$TArray@UTAIXMLUseSensor@@@@QAEXABU1@@Z
template void TArray<TAIXMLUseSensor>::Add(TArray<TAIXMLUseSensor> const&);
// FUNCTION: SHH 0x1065a3c0 ?Allocate@?$TArray@UTAIXMLUseSensor@@@@CAPAUTAIXMLUseSensor@@H@Z
template TAIXMLUseSensor* TArray<TAIXMLUseSensor>::Allocate(int);
// FUNCTION: SHH 0x1065a410 ?MoveToNewBuffer@?$TArray@UTAIXMLUseSensor@@@@AAEXXZ
template void TArray<TAIXMLUseSensor>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065a550 ?Reset@?$TArray@UTAIXMLGoal@@@@QAEXXZ
template void TArray<TAIXMLGoal>::Reset();
// FUNCTION: SHH 0x1065a610 ?Add@?$TArray@UTAIXMLGoal@@@@QAEXABU1@@Z
template void TArray<TAIXMLGoal>::Add(TArray<TAIXMLGoal> const&);
// FUNCTION: SHH 0x1065a6b0 ?Allocate@?$TArray@UTAIXMLGoal@@@@CAPAUTAIXMLGoal@@H@Z
template TAIXMLGoal* TArray<TAIXMLGoal>::Allocate(int);
// FUNCTION: SHH 0x1065a700 ?MoveToNewBuffer@?$TArray@UTAIXMLGoal@@@@AAEXXZ
template void TArray<TAIXMLGoal>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065a850 ??4?$TArray@UTAIXMLSensorStimulusType@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLSensorStimulusType>& TArray<TAIXMLSensorStimulusType>::operator=(TArray<TAIXMLSensorStimulusType> const&);
// FUNCTION: SHH 0x1065a930 ?Add@?$TArray@UTAIXMLSensorStimulusType@@@@QAEHABUTAIXMLSensorStimulusType@@@Z
template int TArray<TAIXMLSensorStimulusType>::Add(TAIXMLSensorStimulusType const&);
// FUNCTION: SHH 0x1065ab20 ?Erase@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXPAUTAIXMLSensorStimulusType@@0@Z
template void TArray<TAIXMLSensorStimulusType>::Erase(TAIXMLSensorStimulusType*, TAIXMLSensorStimulusType*);
// FUNCTION: SHH 0x1065ac00 ?Expand@?$TArray@UTAIXMLSensorStimulusType@@@@AAEXH@Z
template void TArray<TAIXMLSensorStimulusType>::Expand(int);
// FUNCTION: SHH 0x1065aca0 ?SetAllocLength@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXH@Z
template void TArray<TAIXMLSensorStimulusType>::SetAllocLength(int);
// FUNCTION: SHH 0x1065ae10 ?Add@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXABU1@@Z
template void TArray<TAIXMLSensorStimulusType>::Add(TArray<TAIXMLSensorStimulusType> const&);
// FUNCTION: SHH 0x1065aea0 ?Allocate@?$TArray@UTAIXMLSensorStimulusType@@@@CAPAUTAIXMLSensorStimulusType@@H@Z
template TAIXMLSensorStimulusType* TArray<TAIXMLSensorStimulusType>::Allocate(int);
// FUNCTION: SHH 0x1065aef0 ?MoveToNewBuffer@?$TArray@UTAIXMLSensorStimulusType@@@@AAEXXZ
template void TArray<TAIXMLSensorStimulusType>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065b030 ?Reset@?$TArray@UTAIXMLSensor@@@@QAEXXZ
template void TArray<TAIXMLSensor>::Reset();
// FUNCTION: SHH 0x1065b0f0 ?Add@?$TArray@UTAIXMLSensor@@@@QAEXABU1@@Z
template void TArray<TAIXMLSensor>::Add(TArray<TAIXMLSensor> const&);
// FUNCTION: SHH 0x1065b190 ?Allocate@?$TArray@UTAIXMLSensor@@@@CAPAUTAIXMLSensor@@H@Z
template TAIXMLSensor* TArray<TAIXMLSensor>::Allocate(int);
// FUNCTION: SHH 0x1065b1e0 ?MoveToNewBuffer@?$TArray@UTAIXMLSensor@@@@AAEXXZ
template void TArray<TAIXMLSensor>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065b330 ??4?$TArray@UTAIXMLActivitySetEntry@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLActivitySetEntry>& TArray<TAIXMLActivitySetEntry>::operator=(TArray<TAIXMLActivitySetEntry> const&);
// FUNCTION: SHH 0x1065b410 ?Add@?$TArray@UTAIXMLActivitySetEntry@@@@QAEHABUTAIXMLActivitySetEntry@@@Z
template int TArray<TAIXMLActivitySetEntry>::Add(TAIXMLActivitySetEntry const&);
// FUNCTION: SHH 0x1065b600 ?Erase@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXPAUTAIXMLActivitySetEntry@@0@Z
template void TArray<TAIXMLActivitySetEntry>::Erase(TAIXMLActivitySetEntry*, TAIXMLActivitySetEntry*);
// FUNCTION: SHH 0x1065b6e0 ?Expand@?$TArray@UTAIXMLActivitySetEntry@@@@AAEXH@Z
template void TArray<TAIXMLActivitySetEntry>::Expand(int);
// FUNCTION: SHH 0x1065b780 ?SetAllocLength@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXH@Z
template void TArray<TAIXMLActivitySetEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x1065b8f0 ?Add@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXABU1@@Z
template void TArray<TAIXMLActivitySetEntry>::Add(TArray<TAIXMLActivitySetEntry> const&);
// FUNCTION: SHH 0x1065b980 ?Allocate@?$TArray@UTAIXMLActivitySetEntry@@@@CAPAUTAIXMLActivitySetEntry@@H@Z
template TAIXMLActivitySetEntry* TArray<TAIXMLActivitySetEntry>::Allocate(int);
// FUNCTION: SHH 0x1065b9d0 ?MoveToNewBuffer@?$TArray@UTAIXMLActivitySetEntry@@@@AAEXXZ
template void TArray<TAIXMLActivitySetEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065bb10 ?Reset@?$TArray@UTAIXMLActivitySet@@@@QAEXXZ
template void TArray<TAIXMLActivitySet>::Reset();
// FUNCTION: SHH 0x1065bbd0 ?Add@?$TArray@UTAIXMLActivitySet@@@@QAEXABU1@@Z
template void TArray<TAIXMLActivitySet>::Add(TArray<TAIXMLActivitySet> const&);
// FUNCTION: SHH 0x1065bc60 ?Allocate@?$TArray@UTAIXMLActivitySet@@@@CAPAUTAIXMLActivitySet@@H@Z
template TAIXMLActivitySet* TArray<TAIXMLActivitySet>::Allocate(int);
// FUNCTION: SHH 0x1065bcb0 ?MoveToNewBuffer@?$TArray@UTAIXMLActivitySet@@@@AAEXXZ
template void TArray<TAIXMLActivitySet>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065bde0 ?Reset@?$TArray@UTAIXMLActivity@@@@QAEXXZ
template void TArray<TAIXMLActivity>::Reset();
// FUNCTION: SHH 0x1065bea0 ?Add@?$TArray@UTAIXMLActivity@@@@QAEXABU1@@Z
template void TArray<TAIXMLActivity>::Add(TArray<TAIXMLActivity> const&);
// FUNCTION: SHH 0x1065bf30 ?Allocate@?$TArray@UTAIXMLActivity@@@@CAPAUTAIXMLActivity@@H@Z
template TAIXMLActivity* TArray<TAIXMLActivity>::Allocate(int);
// FUNCTION: SHH 0x1065bf80 ?MoveToNewBuffer@?$TArray@UTAIXMLActivity@@@@AAEXXZ
template void TArray<TAIXMLActivity>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065cab0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065cd00 ??0?$TArray@UTAIXMLActivitySetEntry@@@@QAE@XZ
template TArray<TAIXMLActivitySetEntry>::TArray();
// FUNCTION: SHH 0x1065d080 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d240 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d390 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d560 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActivitySetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySetEntry>&, int);
// FUNCTION: SHH 0x1065d8d0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065da90 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065dcb0 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActivitySet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivitySet>&, int);
// FUNCTION: SHH 0x1065dd70 ?SetLength@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXHABUTAIXMLActivitySetEntry@@@Z
template void TArray<TAIXMLActivitySetEntry>::SetLength(int, TAIXMLActivitySetEntry const&);
// FUNCTION: SHH 0x1065dec0 ?SetLength@?$TArray@UTAIXMLActivitySet@@@@QAEXHABUTAIXMLActivitySet@@@Z
template void TArray<TAIXMLActivitySet>::SetLength(int, TAIXMLActivitySet const&);
// FUNCTION: SHH 0x1065e3f0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065e640 ??0?$TArray@UTAIXMLActionSetEntry@@@@QAE@XZ
template TArray<TAIXMLActionSetEntry>::TArray();
// FUNCTION: SHH 0x1065e9c0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065eb80 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065ecd0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065eea0 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActionSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSetEntry>&, int);
// FUNCTION: SHH 0x1065f210 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065f3d0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065f5f0 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActionSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActionSet>&, int);
// FUNCTION: SHH 0x1065f6b0 ?SetLength@?$TArray@UTAIXMLActionSetEntry@@@@QAEXHABUTAIXMLActionSetEntry@@@Z
template void TArray<TAIXMLActionSetEntry>::SetLength(int, TAIXMLActionSetEntry const&);
// FUNCTION: SHH 0x1065f800 ?SetLength@?$TArray@UTAIXMLActionSet@@@@QAEXHABUTAIXMLActionSet@@@Z
template void TArray<TAIXMLActionSet>::SetLength(int, TAIXMLActionSet const&);
// FUNCTION: SHH 0x1065fd30 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x1065ff80 ??0?$TArray@UTAIXMLGoalSetEntry@@@@QAE@XZ
template TArray<TAIXMLGoalSetEntry>::TArray();
// FUNCTION: SHH 0x10660300 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x106604c0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x10660610 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x106607e0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLGoalSetEntry>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSetEntry>&, int);
// FUNCTION: SHH 0x10660b50 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x10660d10 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x10660f30 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLGoalSet>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoalSet>&, int);
// FUNCTION: SHH 0x10660ff0 ?SetLength@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXHABUTAIXMLGoalSetEntry@@@Z
template void TArray<TAIXMLGoalSetEntry>::SetLength(int, TAIXMLGoalSetEntry const&);
// FUNCTION: SHH 0x10661140 ?SetLength@?$TArray@UTAIXMLGoalSet@@@@QAEXHABUTAIXMLGoalSet@@@Z
template void TArray<TAIXMLGoalSet>::SetLength(int, TAIXMLGoalSet const&);
// FUNCTION: SHH 0x10661670 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661940 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661aa0 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661c70 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLActivity>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLActivity>&, int);
// FUNCTION: SHH 0x10661d00 ?SetLength@?$TArray@UTAIXMLActivity@@@@QAEXHABUTAIXMLActivity@@@Z
template void TArray<TAIXMLActivity>::SetLength(int, TAIXMLActivity const&);
// FUNCTION: SHH 0x10662770 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662910 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662a40 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662c10 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLUseSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLUseSensor>&, int);
// FUNCTION: SHH 0x10662f80 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x10663320 ??0?$TArray@UTAIXMLUseSensor@@@@QAE@XZ
template TArray<TAIXMLUseSensor>::TArray();
// FUNCTION: SHH 0x106633a0 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x10663500 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLGoal>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLGoal>&, int);
// FUNCTION: SHH 0x106636d0 ?SetLength@?$TArray@UTAIXMLUseSensor@@@@QAEXHABUTAIXMLUseSensor@@@Z
template void TArray<TAIXMLUseSensor>::SetLength(int, TAIXMLUseSensor const&);
// FUNCTION: SHH 0x10663820 ?SetLength@?$TArray@UTAIXMLGoal@@@@QAEXHABUTAIXMLGoal@@@Z
template void TArray<TAIXMLGoal>::SetLength(int, TAIXMLGoal const&);
// FUNCTION: SHH 0x10664170 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x106644d0 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x10664630 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAction@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLAction>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAction>&, int);
// FUNCTION: SHH 0x10664800 ?SetLength@?$TArray@UTAIXMLAction@@@@QAEXHABUTAIXMLAction@@@Z
template void TArray<TAIXMLAction>::SetLength(int, TAIXMLAction const&);
// FUNCTION: SHH 0x106659c0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10665dc0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10665f20 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLStimulusType>&, int);
// FUNCTION: SHH 0x10666210 ?SetLength@?$TArray@UTAIXMLStimulusType@@@@QAEXHABUTAIXMLStimulusType@@@Z
template void TArray<TAIXMLStimulusType>::SetLength(int, TAIXMLStimulusType const&);
// FUNCTION: SHH 0x10666b70 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10666d10 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10666e40 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10667010 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLSensorStimulusType>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensorStimulusType>&, int);
// FUNCTION: SHH 0x10667380 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667650 ??0?$TArray@UTAIXMLSensorStimulusType@@@@QAE@XZ
template TArray<TAIXMLSensorStimulusType>::TArray();
// FUNCTION: SHH 0x106676d0 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667830 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLSensor>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLSensor>&, int);
// FUNCTION: SHH 0x10667a00 ?SetLength@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXHABUTAIXMLSensorStimulusType@@@Z
template void TArray<TAIXMLSensorStimulusType>::SetLength(int, TAIXMLSensorStimulusType const&);
// FUNCTION: SHH 0x10667b50 ?SetLength@?$TArray@UTAIXMLSensor@@@@QAEXHABUTAIXMLSensor@@@Z
template void TArray<TAIXMLSensor>::SetLength(int, TAIXMLSensor const&);
// FUNCTION: SHH 0x106687f0 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLNavmeshFacePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x10668980 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLNavmeshFacePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x10668ab0 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLNavmeshFacePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x10668c80 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLNavmeshFacePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x10668d20 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10668eb0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10668fe0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x106691b0 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The generic XML template or its record serializer expands differently.
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLNavmeshEdgePropFlag>(TXMLPropertyFormatter&, char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10669810 ?SetLength@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXHABUTXMLNavmeshFacePropFlag@@@Z
template void TArray<TXMLNavmeshFacePropFlag>::SetLength(int, TXMLNavmeshFacePropFlag const&);
// FUNCTION: SHH 0x10669920 ?SetLength@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXHABUTXMLNavmeshEdgePropFlag@@@Z
template void TArray<TXMLNavmeshEdgePropFlag>::SetLength(int, TXMLNavmeshEdgePropFlag const&);
// FUNCTION: SHH 0x10669b20 ??$Add@PBUTXMLNavmeshFacePropFlag@@@?$TArray@UTXMLNavmeshFacePropFlag@@@@QAEXPBUTXMLNavmeshFacePropFlag@@0@Z
template void TArray<TXMLNavmeshFacePropFlag>::Add<TXMLNavmeshFacePropFlag const*>(TXMLNavmeshFacePropFlag const*, TXMLNavmeshFacePropFlag const*);
// FUNCTION: SHH 0x10669b60 ??$Add@PBUTXMLNavmeshEdgePropFlag@@@?$TArray@UTXMLNavmeshEdgePropFlag@@@@QAEXPBUTXMLNavmeshEdgePropFlag@@0@Z
template void TArray<TXMLNavmeshEdgePropFlag>::Add<TXMLNavmeshEdgePropFlag const*>(TXMLNavmeshEdgePropFlag const*, TXMLNavmeshEdgePropFlag const*);
// FUNCTION: SHH 0x10669ba0 ??$Add@PBUTAIXMLStimulusType@@@?$TArray@UTAIXMLStimulusType@@@@QAEXPBUTAIXMLStimulusType@@0@Z
template void TArray<TAIXMLStimulusType>::Add<TAIXMLStimulusType const*>(TAIXMLStimulusType const*, TAIXMLStimulusType const*);
// FUNCTION: SHH 0x10669cb0 ?Reset@?$TArray@UTAIXMLActionSetEntry@@@@QAEXXZ
template void TArray<TAIXMLActionSetEntry>::Reset();
// FUNCTION: SHH 0x10669d70 ??$Add@PBUTAIXMLActionSetEntry@@@?$TArray@UTAIXMLActionSetEntry@@@@QAEXPBUTAIXMLActionSetEntry@@0@Z
template void TArray<TAIXMLActionSetEntry>::Add<TAIXMLActionSetEntry const*>(TAIXMLActionSetEntry const*, TAIXMLActionSetEntry const*);
// FUNCTION: SHH 0x10669e80 ??$Add@PBUTAIXMLActionSet@@@?$TArray@UTAIXMLActionSet@@@@QAEXPBUTAIXMLActionSet@@0@Z
template void TArray<TAIXMLActionSet>::Add<TAIXMLActionSet const*>(TAIXMLActionSet const*, TAIXMLActionSet const*);
// FUNCTION: SHH 0x10669f80 ?Reset@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXXZ
template void TArray<TAIXMLGoalSetEntry>::Reset();
// FUNCTION: SHH 0x1066a040 ??$Add@PBUTAIXMLGoalSetEntry@@@?$TArray@UTAIXMLGoalSetEntry@@@@QAEXPBUTAIXMLGoalSetEntry@@0@Z
template void TArray<TAIXMLGoalSetEntry>::Add<TAIXMLGoalSetEntry const*>(TAIXMLGoalSetEntry const*, TAIXMLGoalSetEntry const*);
// FUNCTION: SHH 0x1066a150 ??$Add@PBUTAIXMLGoalSet@@@?$TArray@UTAIXMLGoalSet@@@@QAEXPBUTAIXMLGoalSet@@0@Z
template void TArray<TAIXMLGoalSet>::Add<TAIXMLGoalSet const*>(TAIXMLGoalSet const*, TAIXMLGoalSet const*);
// FUNCTION: SHH 0x1066a250 ??$Add@PBUTAIXMLAction@@@?$TArray@UTAIXMLAction@@@@QAEXPBUTAIXMLAction@@0@Z
template void TArray<TAIXMLAction>::Add<TAIXMLAction const*>(TAIXMLAction const*, TAIXMLAction const*);
// FUNCTION: SHH 0x1066a360 ?Reset@?$TArray@UTAIXMLUseSensor@@@@QAEXXZ
template void TArray<TAIXMLUseSensor>::Reset();
// FUNCTION: SHH 0x1066a420 ??$Add@PBUTAIXMLUseSensor@@@?$TArray@UTAIXMLUseSensor@@@@QAEXPBUTAIXMLUseSensor@@0@Z
template void TArray<TAIXMLUseSensor>::Add<TAIXMLUseSensor const*>(TAIXMLUseSensor const*, TAIXMLUseSensor const*);
// FUNCTION: SHH 0x1066a530 ??$Add@PBUTAIXMLGoal@@@?$TArray@UTAIXMLGoal@@@@QAEXPBUTAIXMLGoal@@0@Z
template void TArray<TAIXMLGoal>::Add<TAIXMLGoal const*>(TAIXMLGoal const*, TAIXMLGoal const*);
// FUNCTION: SHH 0x1066a640 ?Reset@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXXZ
template void TArray<TAIXMLSensorStimulusType>::Reset();
// FUNCTION: SHH 0x1066a700 ??$Add@PBUTAIXMLSensorStimulusType@@@?$TArray@UTAIXMLSensorStimulusType@@@@QAEXPBUTAIXMLSensorStimulusType@@0@Z
template void TArray<TAIXMLSensorStimulusType>::Add<TAIXMLSensorStimulusType const*>(TAIXMLSensorStimulusType const*, TAIXMLSensorStimulusType const*);
// FUNCTION: SHH 0x1066a810 ??$Add@PBUTAIXMLSensor@@@?$TArray@UTAIXMLSensor@@@@QAEXPBUTAIXMLSensor@@0@Z
template void TArray<TAIXMLSensor>::Add<TAIXMLSensor const*>(TAIXMLSensor const*, TAIXMLSensor const*);
// FUNCTION: SHH 0x1066a930 ?Reset@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXXZ
template void TArray<TAIXMLActivitySetEntry>::Reset();
// FUNCTION: SHH 0x1066a9f0 ??$Add@PBUTAIXMLActivitySetEntry@@@?$TArray@UTAIXMLActivitySetEntry@@@@QAEXPBUTAIXMLActivitySetEntry@@0@Z
template void TArray<TAIXMLActivitySetEntry>::Add<TAIXMLActivitySetEntry const*>(TAIXMLActivitySetEntry const*, TAIXMLActivitySetEntry const*);
// FUNCTION: SHH 0x1066ab00 ??$Add@PBUTAIXMLActivitySet@@@?$TArray@UTAIXMLActivitySet@@@@QAEXPBUTAIXMLActivitySet@@0@Z
template void TArray<TAIXMLActivitySet>::Add<TAIXMLActivitySet const*>(TAIXMLActivitySet const*, TAIXMLActivitySet const*);
// FUNCTION: SHH 0x1066ac00 ??$Add@PBUTAIXMLActivity@@@?$TArray@UTAIXMLActivity@@@@QAEXPBUTAIXMLActivity@@0@Z
template void TArray<TAIXMLActivity>::Add<TAIXMLActivity const*>(TAIXMLActivity const*, TAIXMLActivity const*);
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
// STUB: SHH 0x1065cf20 ??$XML_ElementList@UTAIXMLActivitySetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivitySetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x1065d600 ??$XML_Element@UTAIXMLActivitySetActivityList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetActivityList@@11@Z
// FUNCTION: SHH 0x1065e6c0 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLActionSetActionList@@00@Z
// STUB: SHH 0x1065e860 ??$XML_ElementList@UTAIXMLActionSetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActionSetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x1065ef40 ??$XML_Element@UTAIXMLActionSetActionList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetActionList@@11@Z
// FUNCTION: SHH 0x10660000 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLGoalSetGoalList@@00@Z
// STUB: SHH 0x106601a0 ??$XML_ElementList@UTAIXMLGoalSetEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoalSetEntry@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x10660880 ??$XML_Element@UTAIXMLGoalSetGoalList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetGoalList@@11@Z
// FUNCTION: SHH 0x10662470 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLUseSensorsList@@00@Z
// STUB: SHH 0x10662610 ??$XML_ElementList@UTAIXMLUseSensor@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLUseSensor@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
// FUNCTION: SHH 0x10662cb0 ??$XML_Element@UTAIXMLUseSensorsList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLUseSensorsList@@11@Z
// FUNCTION: SHH 0x10665340 ??$GetIntValue@E@@YAXAAEABUTString@@@Z
template void GetIntValue<unsigned char>(unsigned char&, const TString&);
// FUNCTION: SHH 0x106653c0 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLVector2@@00@Z
// FUNCTION: SHH 0x10665700 ??$XML_Element@UTAIXMLVector2@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLVector2@@11@Z
// FUNCTION: SHH 0x10666870 ??$XML_Element@UTAIXMLSensorStimulusTypeList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLSensorStimulusTypeList@@00@Z
// STUB: SHH 0x10666a10 ??$XML_ElementList@UTAIXMLSensorStimulusType@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLSensorStimulusType@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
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
template TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::~TArray();
// FUNCTION: SHH 0x10633f50 ?OnHeapSwitch@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::OnHeapSwitch();
// FUNCTION: SHH 0x10633f90 ?OnHeapReset@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::OnHeapReset();
// FUNCTION: SHH 0x10634060 ??1?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAE@XZ
template TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::~TArray();
// FUNCTION: SHH 0x10634160 ?OnHeapSwitch@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::OnHeapSwitch();
// FUNCTION: SHH 0x106341a0 ?OnHeapReset@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::OnHeapReset();
// FUNCTION: SHH 0x10634270 ??0?$TArray@W4EAIGoalType@@@@QAE@XZ
template TArray<EAIGoalType>::TArray();
// FUNCTION: SHH 0x10634520 ?Add@?$TArray@W4EAIGoalType@@@@QAEHABW4EAIGoalType@@@Z
template int TArray<EAIGoalType>::Add(EAIGoalType const&);
// FUNCTION: SHH 0x10634670 ??0?$TArray@W4EAIActivityType@@@@QAE@XZ
template TArray<EAIActivityType>::TArray();
// FUNCTION: SHH 0x10634920 ?Add@?$TArray@W4EAIActivityType@@@@QAEHABW4EAIActivityType@@@Z
template int TArray<EAIActivityType>::Add(EAIActivityType const&);
// FUNCTION: SHH 0x10636260 ?SetDivisor@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAEXI@Z
template void THash<TAIDB_AttributeSetRecord*>::SetDivisor(unsigned int);
// FUNCTION: SHH 0x10636440 ?Insert@?$THash@PAUTAIDB_AttributeSetRecord@@@@QAE_NIPAUTAIDB_AttributeSetRecord@@@Z
template bool THash<TAIDB_AttributeSetRecord*>::Insert(unsigned int, TAIDB_AttributeSetRecord*);
// FUNCTION: SHH 0x106384d0 ??_E?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10638510 ??_E?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1063aa50 ??$Destroy@PAUTDBInterestPointType@TAIDB_ConstantsRecord@@@opt@@YAXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z
template void opt::Destroy<TAIDB_ConstantsRecord::TDBInterestPointType*>(TAIDB_ConstantsRecord::TDBInterestPointType*, TAIDB_ConstantsRecord::TDBInterestPointType*);
// FUNCTION: SHH 0x1063aac0 ??$Destroy@PAUTDBAggressionLevel@TAIDB_ConstantsRecord@@@opt@@YAXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z
template void opt::Destroy<TAIDB_ConstantsRecord::TDBAggressionLevel*>(TAIDB_ConstantsRecord::TDBAggressionLevel*, TAIDB_ConstantsRecord::TDBAggressionLevel*);
// FUNCTION: SHH 0x1063ab30 ?Expand@?$TArray@W4EAIGoalType@@@@AAEXH@Z
template void TArray<EAIGoalType>::Expand(int);
// FUNCTION: SHH 0x1063abd0 ?MoveToNewBuffer@?$TArray@W4EAIGoalType@@@@AAEXXZ
template void TArray<EAIGoalType>::MoveToNewBuffer();
// FUNCTION: SHH 0x1063aca0 ?Expand@?$TArray@W4EAIActivityType@@@@AAEXH@Z
template void TArray<EAIActivityType>::Expand(int);
// FUNCTION: SHH 0x1063ad40 ?MoveToNewBuffer@?$TArray@W4EAIActivityType@@@@AAEXXZ
template void TArray<EAIActivityType>::MoveToNewBuffer();
template void THash<TAIDB_AttributeSetRecord*>::FreeNode(THash<TAIDB_AttributeSetRecord*>::THashNode*);
// FUNCTION: SHH 0x10646200 ?SetAllocLength@?$TArray@W4EAIGoalType@@@@QAEXH@Z
template void TArray<EAIGoalType>::SetAllocLength(int);
// FUNCTION: SHH 0x10646420 ?Allocate@?$TArray@W4EAIGoalType@@@@CAPAW4EAIGoalType@@H@Z
template EAIGoalType* TArray<EAIGoalType>::Allocate(int);
// FUNCTION: SHH 0x10646470 ?SetAllocLength@?$TArray@W4EAIActivityType@@@@QAEXH@Z
template void TArray<EAIActivityType>::SetAllocLength(int);
// FUNCTION: SHH 0x10646690 ?Allocate@?$TArray@W4EAIActivityType@@@@CAPAW4EAIActivityType@@H@Z
template EAIActivityType* TArray<EAIActivityType>::Allocate(int);
// FUNCTION: SHH 0x106536f0 ??4?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEAAU0@ABU0@@Z
template TArray<TAIDB_ConstantsRecord::TDBInterestPointType>& TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::operator=(TArray<TAIDB_ConstantsRecord::TDBInterestPointType> const&);
// FUNCTION: SHH 0x106537d0 ?Add@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEHABUTDBInterestPointType@TAIDB_ConstantsRecord@@@Z
template int TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Add(TAIDB_ConstantsRecord::TDBInterestPointType const&);
// FUNCTION: SHH 0x10653a10 ?Erase@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXPAUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Erase(TAIDB_ConstantsRecord::TDBInterestPointType*, TAIDB_ConstantsRecord::TDBInterestPointType*);
// FUNCTION: SHH 0x10653b00 ?Expand@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@AAEXH@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Expand(int);
// FUNCTION: SHH 0x10653ba0 ?SetAllocLength@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXH@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::SetAllocLength(int);
// FUNCTION: SHH 0x10653d00 ??4?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEAAU0@ABU0@@Z
template TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>& TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::operator=(TArray<TAIDB_ConstantsRecord::TDBAggressionLevel> const&);
// FUNCTION: SHH 0x10653de0 ?Add@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEHABUTDBAggressionLevel@TAIDB_ConstantsRecord@@@Z
template int TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Add(TAIDB_ConstantsRecord::TDBAggressionLevel const&);
// FUNCTION: SHH 0x10654020 ?Erase@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Erase(TAIDB_ConstantsRecord::TDBAggressionLevel*, TAIDB_ConstantsRecord::TDBAggressionLevel*);
// FUNCTION: SHH 0x10654110 ?Expand@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@AAEXH@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Expand(int);
// FUNCTION: SHH 0x106541b0 ?SetAllocLength@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXH@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::SetAllocLength(int);
// FUNCTION: SHH 0x10654310 ?Erase@?$TArray@W4EAIGoalType@@@@QAEXPAW4EAIGoalType@@0@Z
template void TArray<EAIGoalType>::Erase(EAIGoalType*, EAIGoalType*);
// FUNCTION: SHH 0x10654410 ?Erase@?$TArray@W4EAIActivityType@@@@QAEXPAW4EAIActivityType@@0@Z
template void TArray<EAIActivityType>::Erase(EAIActivityType*, EAIActivityType*);
// FUNCTION: SHH 0x1065c0c0 ?Reset@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Reset();
// FUNCTION: SHH 0x1065c180 ?Add@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXABU1@@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Add(TArray<TAIDB_ConstantsRecord::TDBInterestPointType> const&);
// FUNCTION: SHH 0x1065c210 ?Allocate@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@CAPAUTDBInterestPointType@TAIDB_ConstantsRecord@@H@Z
template TAIDB_ConstantsRecord::TDBInterestPointType* TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Allocate(int);
// FUNCTION: SHH 0x1065c260 ?MoveToNewBuffer@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@AAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::MoveToNewBuffer();
// FUNCTION: SHH 0x1065c450 ?Reset@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Reset();
// FUNCTION: SHH 0x1065c510 ?Add@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXABU1@@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Add(TArray<TAIDB_ConstantsRecord::TDBAggressionLevel> const&);
// FUNCTION: SHH 0x1065c5a0 ?Allocate@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@CAPAUTDBAggressionLevel@TAIDB_ConstantsRecord@@H@Z
template TAIDB_ConstantsRecord::TDBAggressionLevel* TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Allocate(int);
// FUNCTION: SHH 0x1065c5f0 ?MoveToNewBuffer@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@AAEXXZ
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::MoveToNewBuffer();
// FUNCTION: SHH 0x1066ad00 ??$Add@PBUTDBInterestPointType@TAIDB_ConstantsRecord@@@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXPBUTDBInterestPointType@TAIDB_ConstantsRecord@@0@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::Add<TAIDB_ConstantsRecord::TDBInterestPointType const*>(TAIDB_ConstantsRecord::TDBInterestPointType const*, TAIDB_ConstantsRecord::TDBInterestPointType const*);
// FUNCTION: SHH 0x1066ad40 ??$Add@PBUTDBAggressionLevel@TAIDB_ConstantsRecord@@@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXPBUTDBAggressionLevel@TAIDB_ConstantsRecord@@0@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::Add<TAIDB_ConstantsRecord::TDBAggressionLevel const*>(TAIDB_ConstantsRecord::TDBAggressionLevel const*, TAIDB_ConstantsRecord::TDBAggressionLevel const*);

// FUNCTION: SHH 0x10636de0 ??$DeserializeRecords@UTAIXMLActivitySetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActivitySetList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLActivitySetList>(const char*, const char*, const char*, TAIXMLActivitySetList&);
// FUNCTION: SHH 0x10636fb0 ??$DeserializeRecords@UTAIXMLActionSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActionSetList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLActionSetList>(const char*, const char*, const char*, TAIXMLActionSetList&);
// FUNCTION: SHH 0x10637180 ??$DeserializeRecords@UTAIXMLGoalSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLGoalSetList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLGoalSetList>(const char*, const char*, const char*, TAIXMLGoalSetList&);
// FUNCTION: SHH 0x10637350 ??$DeserializeRecords@UTAIXMLActivityList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActivityList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLActivityList>(const char*, const char*, const char*, TAIXMLActivityList&);
// FUNCTION: SHH 0x10637520 ??$DeserializeRecords@UTAIXMLGoalList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLGoalList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLGoalList>(const char*, const char*, const char*, TAIXMLGoalList&);
// FUNCTION: SHH 0x106376f0 ??$DeserializeRecords@UTAIDB_ConstantsRecord@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIDB_ConstantsRecord@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIDB_ConstantsRecord>(const char*, const char*, const char*, TAIDB_ConstantsRecord&);
// FUNCTION: SHH 0x106378c0 ??$DeserializeRecords@UTAIXMLActionList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLActionList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLActionList>(const char*, const char*, const char*, TAIXMLActionList&);
// FUNCTION: SHH 0x10637a90 ??$DeserializeRecords@UTAIXMLAttributeSetList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLAttributeSetList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLAttributeSetList>(const char*, const char*, const char*, TAIXMLAttributeSetList&);
// FUNCTION: SHH 0x10637c60 ??$DeserializeRecords@UTAIXMLStimulusList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLStimulusList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLStimulusList>(const char*, const char*, const char*, TAIXMLStimulusList&);
// FUNCTION: SHH 0x10637e30 ??$DeserializeRecords@UTAIXMLSensorList@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIXMLSensorList@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIXMLSensorList>(const char*, const char*, const char*, TAIXMLSensorList&);
// FUNCTION: SHH 0x10638000 ??$DeserializeRecords@UTAIDB_NavMeshFlagsRecord@@@TAIDatabaseMgr@@KA_NPBD00AAUTAIDB_NavMeshFlagsRecord@@@Z
template bool TAIDatabaseMgr::DeserializeRecords<TAIDB_NavMeshFlagsRecord>(const char*, const char*, const char*, TAIDB_NavMeshFlagsRecord&);


// STUB: SHH 0x1066ad80 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLActivitySetList>(TXMLPropertyFormatter&, char const*, TAIXMLActivitySetList&, TArchive&);
// STUB: SHH 0x1066b0e0 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLActionSetList>(TXMLPropertyFormatter&, char const*, TAIXMLActionSetList&, TArchive&);
// STUB: SHH 0x1066b440 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLGoalSetList>(TXMLPropertyFormatter&, char const*, TAIXMLGoalSetList&, TArchive&);
// STUB: SHH 0x1066b7a0 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActivityList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLActivityList>(TXMLPropertyFormatter&, char const*, TAIXMLActivityList&, TArchive&);
// STUB: SHH 0x1066bb00 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLGoalList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLGoalList>(TXMLPropertyFormatter&, char const*, TAIXMLGoalList&, TArchive&);
// FUNCTION: SHH 0x1066be60 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TAIDB_ConstantsRecord>(TXMLPropertyFormatter&, char const*, TAIDB_ConstantsRecord&, TArchive&);
// STUB: SHH 0x1066c1a0 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLActionList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLActionList>(TXMLPropertyFormatter&, char const*, TAIXMLActionList&, TArchive&);
// FUNCTION: SHH 0x1066c500 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLAttributeSetList>(TXMLPropertyFormatter&, char const*, TAIXMLAttributeSetList&, TArchive&);
// STUB: SHH 0x1066c840 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLStimulusList>(TXMLPropertyFormatter&, char const*, TAIXMLStimulusList&, TArchive&);
// STUB: SHH 0x1066cba0 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLSensorList@@AAUTArchive@@@Z // The declined list serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIXMLSensorList>(TXMLPropertyFormatter&, char const*, TAIXMLSensorList&, TArchive&);
// STUB: SHH 0x1066cf00 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The declined navmesh serializer leaves four extra bytes in the text-writer frame.
template void TXMLPropertyTextStreamWriter::Serialize<TAIDB_NavMeshFlagsRecord>(TXMLPropertyFormatter&, char const*, TAIDB_NavMeshFlagsRecord&, TArchive&);

// FUNCTION: SHH 0x1065c940 ??$XML_ElementList@UTAIXMLActivitySet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivitySet@@@@H@Z
// FUNCTION: SHH 0x1065e280 ??$XML_ElementList@UTAIXMLActionSet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActionSet@@@@H@Z
// FUNCTION: SHH 0x1065fbc0 ??$XML_ElementList@UTAIXMLGoalSet@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoalSet@@@@H@Z
// FUNCTION: SHH 0x10661500 ??$XML_ElementList@UTAIXMLActivity@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLActivity@@@@H@Z
// FUNCTION: SHH 0x10662090 ??$XML_ElementList@UTAIXMLGoal@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLGoal@@@@H@Z
// FUNCTION: SHH 0x10663dd0 ??$XML_ElementList@UTAIXMLAction@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLAction@@@@H@Z
// STUB: SHH 0x10664db0 ??$XML_ElementList@UTAIXMLStimulusType@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLStimulusType@@@@H@Z // The formatter dispatch reserves 20 more stack bytes than retail.
// FUNCTION: SHH 0x106665b0 ??$XML_ElementList@UTAIXMLSensor@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLSensor@@@@H@Z
// FUNCTION: SHH 0x106466e0 ??$Res_DeserializeBinary@UTAIXMLActivitySetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLActivitySetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10646c00 ??$Res_DeserializeText@UTAIXMLActivitySetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLActivitySetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10647130 ??$Res_DeserializeBinary@UTAIXMLActionSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLActionSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10647650 ??$Res_DeserializeText@UTAIXMLActionSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLActionSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10647b80 ??$Res_DeserializeBinary@UTAIXMLGoalSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLGoalSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x106480a0 ??$Res_DeserializeText@UTAIXMLGoalSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLGoalSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x106485d0 ??$Res_DeserializeBinary@UTAIXMLActivityList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLActivityList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10648af0 ??$Res_DeserializeText@UTAIXMLActivityList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLActivityList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10649020 ??$Res_DeserializeBinary@UTAIXMLGoalList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLGoalList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10649540 ??$Res_DeserializeText@UTAIXMLGoalList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLGoalList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10649a70 ??$Res_DeserializeBinary@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIDB_ConstantsRecord>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10649f80 ??$Res_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIDB_ConstantsRecord>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064a4b0 ??$Res_DeserializeBinary@UTAIXMLActionList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLActionList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064a9d0 ??$Res_DeserializeText@UTAIXMLActionList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLActionList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064af00 ??$Res_DeserializeBinary@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLAttributeSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064b400 ??$Res_DeserializeText@UTAIXMLAttributeSetList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLAttributeSetList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064b930 ??$Res_DeserializeBinary@UTAIXMLStimulusList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLStimulusList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064be50 ??$Res_DeserializeText@UTAIXMLStimulusList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLStimulusList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064c380 ??$Res_DeserializeBinary@UTAIXMLSensorList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIXMLSensorList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064c8a0 ??$Res_DeserializeText@UTAIXMLSensorList@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIXMLSensorList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064cdd0 ??$Res_DeserializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TAIDB_NavMeshFlagsRecord>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1064d2e0 ??$Res_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TAIDB_NavMeshFlagsRecord>(TArchive&, int, TFileName const&, void*);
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
template void TXMLPropertyFormatter::XML_ChildValue<int>(char const*, int&);
// FUNCTION: SHH 0x10652fe0 ??$XML_ChildValue@H@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAH@Z
template void TXMLPropertyTextStreamWriter::XML_ChildValue<int>(TXMLPropertyFormatter&, char const*, int&);
// FUNCTION: SHH 0x10654510 ??$XML_DeserializeBinary@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivitySetList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLActivitySetList>(TAIXMLActivitySetList&, TArchive&);
// FUNCTION: SHH 0x10654770 ??$XML_DeserializeText@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivitySetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActivitySetList>(char const*, TAIXMLActivitySetList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x106548a0 ??$XML_SerializeBinary@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivitySetList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLActivitySetList>(TAIXMLActivitySetList&, TArchive&);
// FUNCTION: SHH 0x106549b0 ??$XML_DeserializeBinary@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionSetList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLActionSetList>(TAIXMLActionSetList&, TArchive&);
// FUNCTION: SHH 0x10654c10 ??$XML_DeserializeText@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActionSetList>(char const*, TAIXMLActionSetList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10654d40 ??$XML_SerializeBinary@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionSetList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLActionSetList>(TAIXMLActionSetList&, TArchive&);
// FUNCTION: SHH 0x10654e50 ??$XML_DeserializeBinary@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalSetList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLGoalSetList>(TAIXMLGoalSetList&, TArchive&);
// FUNCTION: SHH 0x106550b0 ??$XML_DeserializeText@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLGoalSetList>(char const*, TAIXMLGoalSetList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x106551e0 ??$XML_SerializeBinary@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalSetList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLGoalSetList>(TAIXMLGoalSetList&, TArchive&);
// FUNCTION: SHH 0x106552f0 ??$XML_DeserializeBinary@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivityList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLActivityList>(TAIXMLActivityList&, TArchive&);
// FUNCTION: SHH 0x10655550 ??$XML_DeserializeText@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivityList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActivityList>(char const*, TAIXMLActivityList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10655680 ??$XML_SerializeBinary@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActivityList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLActivityList>(TAIXMLActivityList&, TArchive&);
// FUNCTION: SHH 0x10655790 ??$XML_DeserializeBinary@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLGoalList>(TAIXMLGoalList&, TArchive&);
// FUNCTION: SHH 0x106559f0 ??$XML_DeserializeText@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLGoalList>(char const*, TAIXMLGoalList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10655b20 ??$XML_SerializeBinary@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLGoalList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLGoalList>(TAIXMLGoalList&, TArchive&);
// FUNCTION: SHH 0x10655c30 ??$XML_DeserializeBinary@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIDB_ConstantsRecord>(TAIDB_ConstantsRecord&, TArchive&);
// FUNCTION: SHH 0x10655e80 ??$XML_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIDB_ConstantsRecord>(char const*, TAIDB_ConstantsRecord&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10655fb0 ??$XML_SerializeBinary@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIDB_ConstantsRecord>(TAIDB_ConstantsRecord&, TArchive&);
// FUNCTION: SHH 0x106560b0 ??$XML_DeserializeBinary@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLActionList>(TAIXMLActionList&, TArchive&);
// FUNCTION: SHH 0x10656310 ??$XML_DeserializeText@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActionList>(char const*, TAIXMLActionList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10656440 ??$XML_SerializeBinary@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLActionList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLActionList>(TAIXMLActionList&, TArchive&);
// FUNCTION: SHH 0x10656550 ??$XML_DeserializeBinary@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLAttributeSetList>(TAIXMLAttributeSetList&, TArchive&);
// FUNCTION: SHH 0x106567a0 ??$XML_DeserializeText@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLAttributeSetList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLAttributeSetList>(char const*, TAIXMLAttributeSetList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x106568d0 ??$XML_SerializeBinary@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLAttributeSetList>(TAIXMLAttributeSetList&, TArchive&);
// FUNCTION: SHH 0x106569d0 ??$XML_DeserializeBinary@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLStimulusList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLStimulusList>(TAIXMLStimulusList&, TArchive&);
// FUNCTION: SHH 0x10656c30 ??$XML_DeserializeText@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLStimulusList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLStimulusList>(char const*, TAIXMLStimulusList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10656d60 ??$XML_SerializeBinary@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLStimulusList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLStimulusList>(TAIXMLStimulusList&, TArchive&);
// FUNCTION: SHH 0x10656e70 ??$XML_DeserializeBinary@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLSensorList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIXMLSensorList>(TAIXMLSensorList&, TArchive&);
// FUNCTION: SHH 0x106570d0 ??$XML_DeserializeText@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLSensorList@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLSensorList>(char const*, TAIXMLSensorList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10657200 ??$XML_SerializeBinary@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIXMLSensorList@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIXMLSensorList>(TAIXMLSensorList&, TArchive&);
// STUB: SHH 0x10657310 ??$XML_DeserializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The binary-read path reserves four more stack bytes than retail.
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TAIDB_NavMeshFlagsRecord>(TAIDB_NavMeshFlagsRecord&, TArchive&);
// FUNCTION: SHH 0x10657570 ??$XML_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIDB_NavMeshFlagsRecord>(char const*, TAIDB_NavMeshFlagsRecord&, TArchive&, int, TSaxParserInterface*);
// STUB: SHH 0x106576a0 ??$XML_SerializeBinary@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z // The binary-write path reserves eight more stack bytes than retail.
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TAIDB_NavMeshFlagsRecord>(TAIDB_NavMeshFlagsRecord&, TArchive&);
// FUNCTION: SHH 0x1065c7e0 ??$Serialize@UTAIXMLActivitySetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivitySetList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLActivitySetList>(char const*, TAIXMLActivitySetList&, TArchive&);
// FUNCTION: SHH 0x1065e030 ??$XML_DeserializeText@UTAIXMLActivitySetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivitySetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActivitySetList>(char const*, TAIXMLActivitySetList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1065e120 ??$Serialize@UTAIXMLActionSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionSetList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLActionSetList>(char const*, TAIXMLActionSetList&, TArchive&);
// FUNCTION: SHH 0x1065f970 ??$XML_DeserializeText@UTAIXMLActionSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActionSetList>(char const*, TAIXMLActionSetList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1065fa60 ??$Serialize@UTAIXMLGoalSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalSetList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLGoalSetList>(char const*, TAIXMLGoalSetList&, TArchive&);
// FUNCTION: SHH 0x106612b0 ??$XML_DeserializeText@UTAIXMLGoalSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLGoalSetList>(char const*, TAIXMLGoalSetList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x106613a0 ??$Serialize@UTAIXMLActivityList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivityList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLActivityList>(char const*, TAIXMLActivityList&, TArchive&);
// FUNCTION: SHH 0x10661e40 ??$XML_DeserializeText@UTAIXMLActivityList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActivityList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActivityList>(char const*, TAIXMLActivityList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10661f30 ??$Serialize@UTAIXMLGoalList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLGoalList>(char const*, TAIXMLGoalList&, TArchive&);
// FUNCTION: SHH 0x10663970 ??$XML_DeserializeText@UTAIXMLGoalList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLGoalList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLGoalList>(char const*, TAIXMLGoalList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10663a60 ??$Serialize@UTAIDB_ConstantsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_ConstantsRecord@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIDB_ConstantsRecord>(char const*, TAIDB_ConstantsRecord&, TArchive&);
// FUNCTION: SHH 0x10663b80 ??$XML_DeserializeText@UTAIDB_ConstantsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_ConstantsRecord@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIDB_ConstantsRecord>(char const*, TAIDB_ConstantsRecord&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10663c70 ??$Serialize@UTAIXMLActionList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLActionList>(char const*, TAIXMLActionList&, TArchive&);
// FUNCTION: SHH 0x10664950 ??$XML_DeserializeText@UTAIXMLActionList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLActionList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLActionList>(char const*, TAIXMLActionList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10664a40 ??$Serialize@UTAIXMLAttributeSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLAttributeSetList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLAttributeSetList>(char const*, TAIXMLAttributeSetList&, TArchive&);
// FUNCTION: SHH 0x10664b60 ??$XML_DeserializeText@UTAIXMLAttributeSetList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLAttributeSetList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLAttributeSetList>(char const*, TAIXMLAttributeSetList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10664c50 ??$Serialize@UTAIXMLStimulusList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLStimulusList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLStimulusList>(char const*, TAIXMLStimulusList&, TArchive&);
// FUNCTION: SHH 0x106651b0 ??$XML_ChildValue@E@TXMLPropertyFormatter@@QAEXPBDAAE@Z
template void TXMLPropertyFormatter::XML_ChildValue<unsigned char>(char const*, unsigned char&);
// FUNCTION: SHH 0x10665570 ??$XML_ChildValue@E@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAE@Z
template void TXMLPropertyTextStreamWriter::XML_ChildValue<unsigned char>(TXMLPropertyFormatter&, char const*, unsigned char&);
// FUNCTION: SHH 0x10666360 ??$XML_DeserializeText@UTAIXMLStimulusList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLStimulusList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLStimulusList>(char const*, TAIXMLStimulusList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10666450 ??$Serialize@UTAIXMLSensorList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLSensorList@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIXMLSensorList>(char const*, TAIXMLSensorList&, TArchive&);
// FUNCTION: SHH 0x10667ca0 ??$XML_DeserializeText@UTAIXMLSensorList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIXMLSensorList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIXMLSensorList>(char const*, TAIXMLSensorList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10667d90 ??$Serialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TAIDB_NavMeshFlagsRecord>(char const*, TAIDB_NavMeshFlagsRecord&, TArchive&);
// FUNCTION: SHH 0x106681d0 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLNavmeshFacePropGroup@@00@Z
template void TXMLPropertyFormatter::XML_Element<TXMLNavmeshFacePropGroup>(char const*, TXMLNavmeshFacePropGroup&, char const*, char const*);
// STUB: SHH 0x10668390 ??$XML_ElementList@UTXMLNavmeshFacePropFlag@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLNavmeshFacePropFlag@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
template void TXMLPropertyFormatter::XML_ElementList<TXMLNavmeshFacePropFlag>(char const*, TArray<TXMLNavmeshFacePropFlag>&, int);
// FUNCTION: SHH 0x106684f0 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyFormatter@@QAEXPBDAAUTXMLNavmeshEdgePropGroup@@00@Z
template void TXMLPropertyFormatter::XML_Element<TXMLNavmeshEdgePropGroup>(char const*, TXMLNavmeshEdgePropGroup&, char const*, char const*);
// STUB: SHH 0x10668690 ??$XML_ElementList@UTXMLNavmeshEdgePropFlag@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLNavmeshEdgePropFlag@@@@H@Z // The formatter dispatch reserves eight more stack bytes than retail.
template void TXMLPropertyFormatter::XML_ElementList<TXMLNavmeshEdgePropFlag>(char const*, TArray<TXMLNavmeshEdgePropFlag>&, int);
// FUNCTION: SHH 0x10669250 ??$XML_Element@UTXMLNavmeshFacePropGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshFacePropGroup@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TXMLNavmeshFacePropGroup>(TXMLPropertyFormatter&, char const*, TXMLNavmeshFacePropGroup&, char const*, char const*);
// FUNCTION: SHH 0x10669540 ??$XML_Element@UTXMLNavmeshEdgePropGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLNavmeshEdgePropGroup@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TXMLNavmeshEdgePropGroup>(TXMLPropertyFormatter&, char const*, TXMLNavmeshEdgePropGroup&, char const*, char const*);
// FUNCTION: SHH 0x10669a30 ??$XML_DeserializeText@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTAIDB_NavMeshFlagsRecord@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TAIDB_NavMeshFlagsRecord>(char const*, TAIDB_NavMeshFlagsRecord&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1066af00 ??$Deserialize@UTAIXMLActivitySetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivitySetList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLActivitySetList>(char const*, TAIXMLActivitySetList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066b260 ??$Deserialize@UTAIXMLActionSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionSetList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLActionSetList>(char const*, TAIXMLActionSetList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066b5c0 ??$Deserialize@UTAIXMLGoalSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalSetList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLGoalSetList>(char const*, TAIXMLGoalSetList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066b920 ??$Deserialize@UTAIXMLActivityList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActivityList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLActivityList>(char const*, TAIXMLActivityList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066bc80 ??$Deserialize@UTAIXMLGoalList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLGoalList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLGoalList>(char const*, TAIXMLGoalList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066bfc0 ??$Deserialize@UTAIDB_ConstantsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_ConstantsRecord@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIDB_ConstantsRecord>(char const*, TAIDB_ConstantsRecord&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066c320 ??$Deserialize@UTAIXMLActionList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLActionList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLActionList>(char const*, TAIXMLActionList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066c660 ??$Deserialize@UTAIXMLAttributeSetList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLAttributeSetList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLAttributeSetList>(char const*, TAIXMLAttributeSetList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066c9c0 ??$Deserialize@UTAIXMLStimulusList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLStimulusList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLStimulusList>(char const*, TAIXMLStimulusList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066cd20 ??$Deserialize@UTAIXMLSensorList@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIXMLSensorList@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIXMLSensorList>(char const*, TAIXMLSensorList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1066d070 ??$Deserialize@UTAIDB_NavMeshFlagsRecord@@@TXMLPropertyFormatter@@AAEXPBDAAUTAIDB_NavMeshFlagsRecord@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TAIDB_NavMeshFlagsRecord>(char const*, TAIDB_NavMeshFlagsRecord&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x106532b0 ??$SerializeValue@H@TXMLPropNodeLink@@QAEXABH@Z
template void TXMLPropNodeLink::SerializeValue<int>(int const&);
// FUNCTION: SHH 0x106660f0 ??$SerializeValue@E@TXMLPropNodeLink@@QAEXABE@Z
template void TXMLPropNodeLink::SerializeValue<unsigned char>(unsigned char const&);

inline void TAIXMLActivity::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x106520e0 // Retail declines a formatter expansion that VC8 expands here.
{
	TXMLCustomFieldContainer::XML_Serialize(f);
	f.XML_Attr("Type", activityTypeName);
	if (f.XML_IsReading())
		eActivity = TAITools::ActivityNameToEnum(*activityTypeName);
	f.XML_ChildValue("Priority", nPriority);
	f.XML_ChildValue("UpdateRate", fUpdateRate);
	f.XML_ChildValue("Timeout", fTimeout);
}
