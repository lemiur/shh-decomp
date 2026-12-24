#ifndef AIDATABASE_H
#define AIDATABASE_H

#include "AIXML.h"
#include "AIAttributes.h"
#include "AITools.h"
#include "../GScriptCore/Scripting.h"
#include "StdHash.h"
#include "StdMathVector.h"
#include "StdMemory.h"
#include "../../Slayer/Tools/HavokTools/SurfaceMaterial.h"

struct TAIObjectBase;
struct TAIDB_AttributeSetRecord : public TXMLCustomFieldContainer
{
	TAIDB_AttributeSetRecord() // FUNCTION: SHH 0x1088b2f0
	{
		attribSetID = ~0u;
	}
	unsigned int attribSetID;
	TString attribSetName;
	TAIXMLAttributeSetStanceList stanceList;
	TAIXMLUseSensorsList useSensorList;
	TString charClassName;
	TAIAttributes::TAIAttributes_Data attributeData;
	virtual void CopyFrom(const TAIDB_AttributeSetRecord& record) // FUNCTION: SHH 0x1088b420
	{
		attribSetID = record.attribSetID;
		attribSetName = record.attribSetName;
		attributeData = record.attributeData;
		m_dCustomFields = record.m_dCustomFields;
	}
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // aidatabase.h:454
}; // sizeof 0x2AC
// AI values that hold for the whole game: thresholds, squad size, path heat, interest and aggression names.
struct TAIDB_ConstantsRecord : public TXMLCustomFieldContainer
{
	struct TDBInterestPointType
	{
		TIDString typeName;
		virtual void XML_Serialize(TXMLPropertyFormatter& f);
	};
	struct TDBAggressionLevel
	{
		TIDString aggressionLevelName;
		virtual void XML_Serialize(TXMLPropertyFormatter& f);
	};
	float fPathNodeDistThreshold;
	float fTargetWalkableOptimizeTime;
	float fEasyAIBlockDelayMultiplier;
	float fMoveInCoverArrivalThreshold;
	float fSquadBoundWidth;
	float fSquadBoundHeight;
	float fPathHeatInitial;
	float fPathHeatDecayRate;
	float fDynBlocking_NodeShiftBuffer;
	TArray<TIDString> m_dInterestPointTypes;
	TArray<TIDString> m_dAggressionLevels;
	TAIDB_ConstantsRecord();
	TArray<TAIDB_ConstantsRecord::TDBInterestPointType> dIPList;
	TArray<TAIDB_ConstantsRecord::TDBAggressionLevel> dAggrList;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	const TArray<TIDString>& GetInterestPointTypes();
};
// Settings of one AI action type: cost, probability, required awareness and hint type, aggression range.
struct TAIDB_ActionRecord : public TXMLCustomFieldContainer
{
	EAIActionType eActionType;
	EAIActionType eActionClass;
	float fActionCost;
	float fActionPrecedence;
	bool bInterruptible;
	float fActionProbability;
	EAIAwareness eAwareness;
	float fUpdateRate;
	EAIHintType eHintType;
	bool bHeadTrackTarget;
	bool bFaceTarget;
	bool bRequired;
	TIDString minAggression;
	TIDString maxAggression;
	TString sequenceName;
	TAIDB_ActionRecord(TAIXMLAction& data);
};
// Settings of one stimulus type: the sense it uses, its reach and duration, and how fast it builds up or fades.
struct TAIDB_StimulusRecord : public TXMLCustomFieldContainer
{
	EAIStimulusType eStimulusType;
	EAISenseType eSenseType;
	int bitsRequiredStance;
	float fDistance;
	float fVerticalRadius;
	float fDuration;
	unsigned char nAlarmLevel;
	TVector2 v2ReactionDelay;
	float fStimulationIncreaseRateAlert;
	float fStimulationIncreaseRateSuspicious;
	float fStimulationIncreaseRateUnalert;
	float fStimulationDecreaseRateAlert;
	float fStimulationDecreaseRateSuspicious;
	float fStimulationDecreaseRateUnalert;
	unsigned char nFalseStimulationLimit;
	bool bRequireSourceIsNotSelf;
	bool bRequireSourceIsSelf;
	TAIDB_StimulusRecord(TAIXMLStimulusType& data);
};
// Settings of one sensor type: how often it updates and which stimuli and hints it looks for.
struct TAIDB_SensorRecord : public TXMLCustomFieldContainer
{
	EAISensorType eSensorType;
	EAISensorType eSensorClass;
	float fSensorUpdateRate;
	EAIHintType eHintType;
	TString infoBoundType;
	unsigned int dwStimulusTypes;
	TAIDB_SensorRecord(TAIXMLSensor& data);
};
// Settings of one AI goal type: relevance, recalculation rate, awareness and aggression range, sensors.
struct TAIDB_GoalRecord : public TXMLCustomFieldContainer
{
	EAIGoalType eGoalType;
	EAIGoalType eGoalClass;
	float fIntrinsicRelevance;
	bool bReEvalOnSatisfaction;
	EAIHintType eHintType;
	float fRecalcRateMin;
	float fRecalcRateMax;
	float fActivateChance;
	float fInterruptPriority;
	float fFrequency;
	EAIAwareness eMinAwareness;
	EAIAwareness eMaxAwareness;
	bool bRequired;
	TArray<EAISensorType> dSensorTypes;
	TIDString minAggression;
	TIDString maxAggression;
	TAIDB_GoalRecord(TAIXMLGoal& data);
};
// A named list of AI actions.
struct TAIDB_ActionSetRecord
{
	TAIDB_ActionSetRecord();
	TAIDB_ActionSetRecord(TAIXMLActionSet& data);
	TString actionSetName;
	unsigned int actionSetID;
	TArray<EAIActionType> dActions;
};
// A named list of AI goals.
struct TAIDB_GoalSetRecord
{
	TAIDB_GoalSetRecord();
	TAIDB_GoalSetRecord(TAIXMLGoalSet& data);
	unsigned int goalSetID;
	TArray<EAIGoalType> dGoalTypes;
	TString goalSetName;
};
// Settings of one AI activity type: priority, update rate and timeout.
struct TAIDB_ActivityRecord : public TXMLCustomFieldContainer
{
	TAIDB_ActivityRecord();
	TAIDB_ActivityRecord(TAIXMLActivity& data);
	EAIActivityType eActivity;
	int nPriority;
	float fUpdateRate;
	float fTimeout;
	virtual void InitFromXmlData(TAIXMLActivity& data);
};
// A named list of AI activities.
struct TAIDB_ActivitySetRecord
{
	TAIDB_ActivitySetRecord();
	TAIDB_ActivitySetRecord(TAIXMLActivitySet& data);
	unsigned int activitySetID;
	TString activitySetName;
	TArray<EAIActivityType> dActivities;
	virtual void InitFromXmlData(TAIXMLActivitySet& data);
};
// Nav mesh face and edge flag names and barred character classes, as loaded. Only the face flag names are used.
struct TAIDB_NavMeshFlagsRecord : public TXMLCustomFieldContainer
{
	TAIDB_NavMeshFlagsRecord();
	TArray<TIDString> m_dFaceFlagNames;
	TArray<TIDString> m_dEdgeFlagNames;
	TBitField<64> m_dDisallowCharacterBits;
	TXMLNavmeshFacePropGroup propGroupFaces;
	TXMLNavmeshFacePropGroup propGroupChars;
	TXMLNavmeshEdgePropGroup propGroupEdges;
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool LoadFromGroupList(const TSurfaceEdgePropertyManager::TPropertyGroupList& groupList);
};
// Loads the AI data files of the game and finds their records by type or by name hash.
struct TAIDatabaseMgr
{
protected:
	TAIDatabaseMgr();
	~TAIDatabaseMgr();
	static TAIDatabaseMgr* s_pDBMGR;
public:
	static TAIDatabaseMgr* GetInstance();
	static void Destroy();
	bool LoadAIData();
	bool LoadConstantsData(const char* filename);
	bool LoadActionData(const char* filename);
	bool LoadStimulusData(const char* filename);
	bool LoadSensorData(const char* filename);
	bool LoadActionSetData(const char* filename);
	bool LoadGoalData(const char* filename);
	bool LoadGoalSetData(const char* filename);
	bool LoadAttributeSetData(const char* filename);
	bool LoadActivityData(const char* filename);
	bool LoadActivitySetData(const char* filename);
	bool LoadNavMeshFlagData(const char* filename);
	static void SendRefreshNotifications();
protected:
	bool DeleteAllData();
	static void ResourceCallback(const char* pRootDir, const char* pDirectory, const char* pName, void* pAppData);
	static TArray<TAIObjectBase*> s_dNotifyOnRefresh;
public:
	static void RegisterNotifyOnRefresh(TAIObjectBase* pObjectBase);
	static void UnRegisterNotifyOnRefresh(TAIObjectBase* pObjectBase);
	bool DeleteAllActionData();
	bool DeleteAllStimulusData();
	bool DeleteAllSensorData();
	bool DeleteAllActionSetData();
	bool DeleteAllGoalData();
	bool DeleteAllGoalSetData();
	bool DeleteAllAttributeSetData();
	bool DeleteAllActivityData();
	bool DeleteAllActivitySetData();
	unsigned int GetNumActionRecords() { return m_dActionRecords.Length(); }
	unsigned int GetNumStimulusRecords() { return m_dStimulusRecords.Length(); }
	unsigned int GetNumSensorRecords() { return m_dSensorRecords.Length(); }
	unsigned int GetNumActionSetRecords() { return m_dActionSetRecords.Length(); }
	unsigned int GetNumGoalSetRecords() { return m_dGoalSetRecords.Length(); }
	unsigned int GetNumGoalRecords() { return m_dGoalRecords.Length(); }
	unsigned int GetNumAttributeSetRecords() { return m_dAttributeSetRecords.Length(); }
	unsigned int GetNumActivitySetRecords() { return m_dActivitySetRecords.Length(); }
	unsigned int GetNumActivityRecords() { return m_dActivityRecords.Length(); }
	int GetNumActions();
	int GetNumSensors();
	int GetNumGoals();
	int GetNumCharClasses();
	int GetNumActivities();
protected:
	static bool m_bResourceCallbackCalled;
	int m_nNumActions;
	int m_nNumSensors;
	int m_nNumGoals;
	int m_nNumCharClasses;
	int m_nNumActivities;
	THash<TAIDB_ActionRecord*> m_dActionRecords;
	THash<TAIDB_StimulusRecord*> m_dStimulusRecords;
	THash<TAIDB_SensorRecord*> m_dSensorRecords;
	THash<TAIDB_ActionSetRecord*> m_dActionSetRecords;
	THash<TAIDB_GoalRecord*> m_dGoalRecords;
	THash<TAIDB_GoalSetRecord*> m_dGoalSetRecords;
	THash<TAIDB_AttributeSetRecord*> m_dAttributeSetRecords;
	THash<TAIDB_ActivitySetRecord*> m_dActivitySetRecords;
	THash<TAIDB_ActivityRecord*> m_dActivityRecords;
	bool m_bTablesInitialized;
	TAIDB_ConstantsRecord* m_pConstantsRecord;
	TAIDB_NavMeshFlagsRecord* m_pNavMeshFlagsRecord;
public:
	TAIDB_StimulusRecord* GetStimulusRecord(EAIStimulusType eStimType);
	TAIDB_ActionRecord* GetActionRecord(EAIActionType eAction);
	TAIDB_SensorRecord* GetSensorRecord(EAISensorType eSensorType);
	TAIDB_ActionSetRecord* GetActionSetRecord(unsigned int actionSetID);
	TAIDB_ActionSetRecord* GetActionSetRecord(const char* actionSetName);
	TAIDB_GoalRecord* GetGoalRecord(EAIGoalType eGoalType);
	TAIDB_GoalSetRecord* GetGoalSetRecord(unsigned int goalSetID);
	TAIDB_GoalSetRecord* GetGoalSetRecord(const char* goalSetName);
	TAIDB_AttributeSetRecord* GetAttributeSetRecord(unsigned int attribSetID);
	TAIDB_AttributeSetRecord* GetAttributeSetRecord(const char* attribSetName);
	TAIDB_ActivitySetRecord* GetActivitySetRecord(unsigned int activitySetID);
	TAIDB_ActivitySetRecord* GetActivitySetRecord(const char* activitySetName);
	TAIDB_ActivityRecord* GetActivityRecord(EAIActivityType eActivityType);
	TAIDB_ActivityRecord* GetActivityRecord(const char*);
	TAIDB_ConstantsRecord* GetConstantsRecord();
	TAIDB_NavMeshFlagsRecord* GetNavMeshFlagsRecord();
	struct TAIXMLAttributeSetListCore : public TAIXMLAttributeSetListBase<TAIDB_AttributeSetRecord>
	{
	};

protected:
	template <class T>
	static bool DeserializeRecords(const char* szFilename, const char* szDirName, const char* szRootName, T& xmlData);
};
// Reads or writes the name of an interest point type.
inline void TAIDB_ConstantsRecord::TDBInterestPointType::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x106539b0 // The compiler-generated special member still differs from retail.
{
	f.XML_Attr("Type", typeName);
}
// Reads or writes the name of an aggression level.
inline void TAIDB_ConstantsRecord::TDBAggressionLevel::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10653fc0 // The compiler-generated special member still differs from retail.
{
	f.XML_Attr("Name", aggressionLevelName);
}
// Builds the activity set from its XML form.
inline TAIDB_ActivitySetRecord::TAIDB_ActivitySetRecord(TAIXMLActivitySet& data) // FUNCTION: SHH 0x106303d0
{
	InitFromXmlData(data);
}
// Builds the action's settings from their XML form, turning the names into enum values.
inline TAIDB_ActionRecord::TAIDB_ActionRecord(TAIXMLAction& data) // FUNCTION: SHH 0x10630b70 // Verify the string-to-enum call arguments and frame.
{
	eActionType = TAITools::ActionNameToEnum(*data.typeName);
	eActionClass = TAITools::ActionNameToEnum(*data.className);
	eHintType = TAITools::HintTypeNameToEnum(*data.hintTypeName);
	fActionCost = data.fActionCost;
	fActionPrecedence = data.fActionPrecedence;
	bInterruptible = data.bInterruptible;
	fActionProbability = data.fActionProbability;
	eAwareness = TAITools::AwarenessNameToEnum(*data.awarenessName);
	fUpdateRate = data.fUpdateRate;
	bHeadTrackTarget = data.bHeadTrackTarget;
	bFaceTarget = data.bFaceTarget;
	minAggression = data.minAggressionLevel;
	maxAggression = data.maxAggressionLevel;
	bRequired = data.bRequired;
	m_dCustomFields = data.m_dCustomFields;
}
// Builds the stimulus settings from their XML form, turning the names into enum values.
inline TAIDB_StimulusRecord::TAIDB_StimulusRecord(TAIXMLStimulusType& data) // FUNCTION: SHH 0x10630da0 // Verify the string-to-enum call arguments and frame.
{
	eStimulusType = TAITools::StimulusNameToEnum(*data.stimulusName);
	eSenseType = TAITools::SenseTypeToEnum(*data.senseType);
	fDuration = data.fDuration;
	fDistance = data.fDistance;
	fVerticalRadius = data.fVerticalRadius;
	nAlarmLevel = data.nAlarmLevel;
	v2ReactionDelay.x = data.reactionDelayVec.x;
	v2ReactionDelay.y = data.reactionDelayVec.y;
	fStimulationIncreaseRateAlert = data.fStimulationIncreaseRateAlert;
	fStimulationIncreaseRateSuspicious = data.fStimulationIncreaseRateSuspicious;
	fStimulationIncreaseRateUnalert = data.fStimulationIncreaseRateUnalert;
	fStimulationDecreaseRateAlert = data.fStimulationDecreaseRateAlert;
	fStimulationDecreaseRateSuspicious = data.fStimulationDecreaseRateSuspicious;
	fStimulationDecreaseRateUnalert = data.fStimulationDecreaseRateUnalert;
	nFalseStimulationLimit = data.nFalseStimulationLimit;
	bRequireSourceIsNotSelf = data.bRequireSourceIsNotSelf;
	bRequireSourceIsSelf = data.bRequireSourceIsSelf;
	m_dCustomFields = data.m_dCustomFields;
}
// Builds the sensor settings from their XML form. Unknown stimulus names are skipped.
inline TAIDB_SensorRecord::TAIDB_SensorRecord(TAIXMLSensor& data) // FUNCTION: SHH 0x10630fa0
{
	eSensorType = TAITools::SensorTypeNameToEnum(*data.sensorType);
	eSensorClass = TAITools::SensorTypeNameToEnum(*data.sensorClass);
	eHintType = TAITools::HintTypeNameToEnum(*data.hintType);
	infoBoundType = data.infoBoundType;
	fSensorUpdateRate = data.fSensorUpdateRate;
	m_dCustomFields = data.m_dCustomFields;
	dwStimulusTypes = 0;
	for (int i = 0; i < data.stimulusList.dStimuli.Length(); i++)
	{
		TAIXMLSensorStimulusType& xmlStim = data.stimulusList.dStimuli[i];
		EAIStimulusType eStim = TAITools::StimulusNameToEnum(*xmlStim.stimulusTypeName);
		if (eStim != STIMTYPE_INVALID)
			dwStimulusTypes |= eStim;
	}
}
// Builds the goal's settings from their XML form. Unknown sensor names are skipped.
inline TAIDB_GoalRecord::TAIDB_GoalRecord(TAIXMLGoal& data) // FUNCTION: SHH 0x10630800
{
	eGoalType = TAITools::GoalTypeNameToEnum(*data.goalTypeName);
	eGoalClass = TAITools::GoalTypeNameToEnum(*data.goalClassName);
	eHintType = TAITools::HintTypeNameToEnum(*data.hintTypeName);
	fIntrinsicRelevance = data.fIntrinsicRelevance;
	bReEvalOnSatisfaction = data.bReEvalOnSatisfaction;
	fRecalcRateMin = data.fRecalcRateMin;
	fRecalcRateMax = data.fRecalcRateMax;
	fActivateChance = data.fActivateChance;
	fInterruptPriority = data.fInterruptPriority;
	fFrequency = data.fFrequency;
	eMinAwareness = TAITools::AwarenessNameToEnum(*data.minAwarenessName);
	eMaxAwareness = TAITools::AwarenessNameToEnum(*data.maxAwarenessName);
	bRequired = data.bRequired;
	minAggression = data.minAggressionLevel;
	maxAggression = data.maxAggressionLevel;
	m_dCustomFields = data.m_dCustomFields;
	for (int i = 0; i < data.sensorList.dSensors.Length(); i++)
	{
		TAIXMLUseSensor& entry = data.sensorList.dSensors[i];
		EAISensorType eSensor = TAITools::SensorTypeNameToEnum(*entry.sensorName);
		if (eSensor != SENSORTYPE_INVALID)
			dSensorTypes.Add(eSensor);
	}
}
// Builds the action set from its XML form. Unknown action names are skipped. The ID is left unset.
inline TAIDB_ActionSetRecord::TAIDB_ActionSetRecord(TAIXMLActionSet& data) // FUNCTION: SHH 0x10630530
{
	actionSetName = data.setName;
	for (int i = 0; i < data.actionList.dActionList.Length(); i++)
	{
		TAIXMLActionSetEntry& entry = data.actionList.dActionList[i];
		EAIActionType eAction = TAITools::ActionNameToEnum(*entry.actionType);
		if (eAction != ACTIONTYPE_INVALID)
			dActions.Add(eAction);
	}
}
// Builds the goal set from its XML form. Unknown goal names are skipped. The ID is left unset.
inline TAIDB_GoalSetRecord::TAIDB_GoalSetRecord(TAIXMLGoalSet& data) // FUNCTION: SHH 0x10630650
{
	goalSetName = data.setName;
	for (int i = 0; i < data.goalList.dGoalList.Length(); i++)
	{
		TAIXMLGoalSetEntry& curGoal = data.goalList.dGoalList[i];
		EAIGoalType eGoal = TAITools::GoalTypeNameToEnum(*curGoal.goalName);
		if (eGoal != GOALTYPE_INVALID)
			dGoalTypes.Add(eGoal);
	}
}
// Takes over the set's name and its activities. Unknown activity names are skipped. The ID is left unset.
inline void TAIDB_ActivitySetRecord::InitFromXmlData(TAIXMLActivitySet& data) // FUNCTION: SHH 0x10630460
{
	activitySetName = data.setName;
	for (int i = 0; i < data.activityList.dActivities.Length(); i++)
	{
		TAIXMLActivitySetEntry& entry = data.activityList.dActivities[i];
		EAIActivityType eActivity = TAITools::ActivityNameToEnum(*entry.activityName);
		if (eActivity != ACTIVITYTYPE_INVALID)
			dActivities.Add(eActivity);
	}
}
// Takes over the activity's type, priority, update rate, timeout and custom fields.
inline void TAIDB_ActivityRecord::InitFromXmlData(TAIXMLActivity& data) // FUNCTION: SHH 0x10630770
{
	eActivity = data.eActivity;
	nPriority = data.nPriority;
	fUpdateRate = data.fUpdateRate;
	fTimeout = data.fTimeout;
	m_dCustomFields = data.m_dCustomFields;
}
// Starts without any flag names or barred character classes.
inline TAIDB_NavMeshFlagsRecord::TAIDB_NavMeshFlagsRecord() // FUNCTION: SHH 0x10631160
{
}

// Starts with default thresholds, squad size and path heat values, for anything the XML file leaves out.
inline TAIDB_ConstantsRecord::TAIDB_ConstantsRecord()
	: fPathNodeDistThreshold(30.0f), fTargetWalkableOptimizeTime(8.0f), fEasyAIBlockDelayMultiplier(1.0f),
	  fMoveInCoverArrivalThreshold(6.0f), fSquadBoundWidth(240.0f), fSquadBoundHeight(120.0f),
	  fPathHeatInitial(5.0f), fPathHeatDecayRate(1.0f), fDynBlocking_NodeShiftBuffer(20.0f)
{
}
// Reads or writes an attribute set. After reading, the stance toward any class that is not listed is neutral.
inline void TAIDB_AttributeSetRecord::XML_Serialize(TXMLPropertyFormatter& f)
{
	TXMLCustomFieldContainer::XML_Serialize(f);
	f.XML_Attr("Name", attribSetName);
	f.XML_ChildValue("CharacterClass", charClassName);
	f.XML_ChildValue("SightRadius", attributeData.m_fSightRadius);
	f.XML_ChildValue("HearingRadius", attributeData.m_fHearingRadius);
	f.XML_ChildValue("HintSenseDistance_Cover", attributeData.m_fHintSenseDist_Cover);
	f.XML_ChildValue("HintSenseDistance_InterestPoints", attributeData.m_fHintSenseDist_InterestPoints);
	f.XML_ChildValue("HintSenseDistance_Other", attributeData.m_fHintSenseDist_Other);
	f.XML_ChildValue("UpdateRate", attributeData.m_fUpdateRate);
	f.XML_ChildValue("VerticalDisregardDistance", attributeData.m_fVerticalDisregardDistance);
	f.XML_ChildValue("Accuracy", attributeData.m_fAccuracy);
	f.XML_ChildValue("SightFOV", attributeData.m_fSightFOV);
	f.XML_ChildValue("SightVerticalFOV", attributeData.m_fSightVerticalFOV);
	f.XML_ChildValue("CanJoinSquads", attributeData.m_bCanJoinSquads);
	f.XML_ChildValue("CanLeadSquads", attributeData.m_bCanLeadSquads);
	f.XML_ChildValue("OuterAttackRadius", attributeData.m_fOuterAttackZoneRadius);
	f.XML_ChildValue("InnerAttackRadius", attributeData.m_fInnerAttackZoneRadius);
	f.XML_ChildValue("OuterWaitRadius", attributeData.m_fOuterWaitRadius);
	f.XML_ChildValue("InnerWaitRadius", attributeData.m_fInnerWaitRadius);
	f.XML_ChildValue("EncroachmentAggression", attributeData.m_fEncroachmentAggression);
	f.XML_ChildValue("EnemyRecoveryTime", attributeData.m_fEnemyRecoveryTime);
	f.XML_ChildValue("BlockProbability", attributeData.m_fBlockProbability);
	f.XML_ChildValue("BlockMinCount", attributeData.m_nBlockMinCount);
	f.XML_ChildValue("BlockMaxCount", attributeData.m_nBlockMaxCount);
	f.XML_ChildValue("GuardErosionTime", attributeData.m_fGuardErosionTime);
	f.XML_ChildValue("GuardErosionTimeCap", attributeData.m_fGuardErosionTimeCap);
	f.XML_ChildValue("GuardResetIncrementTime", attributeData.m_fGuardResetIncrementTime);
	f.XML_ChildValue("GuardSequence", attributeData.m_guardSequence);
	f.XML_ChildValue("HitCountBeforeBlowbackMin", attributeData.m_nHitCountBeforeBlowbackMin);
	f.XML_ChildValue("HitCountBeforeBlowbackMax", attributeData.m_nHitCountBeforeBlowbackMax);
	f.XML_ChildValue("BlowbackSequence", attributeData.m_blowbackSequence);
	f.XML_ChildValue("BlockRange", attributeData.m_fBlockRange);
	f.XML_ChildValue("InitialAttackDelay", attributeData.m_fInitialAttackDelay);
	f.XML_ChildValue("MinDistanceForRangedAttacks", attributeData.m_fMinDistForRangedAttacks);
	f.XML_ChildValue("RecentlyVisibleTime", attributeData.m_fTargetRecentlyVisibleTime);
	f.XML_ChildValue("StalkMotionChangeTimeMin", attributeData.m_fStalkMotionChangeTimeMin);
	f.XML_ChildValue("StalkMotionChangeTimeMax", attributeData.m_fStalkMotionChangeTimeMax);
	f.XML_ChildValue("StalkIdlePercentage", attributeData.m_fStalkIdlePercentage);
	f.XML_ChildValue("StalkAttackIdlePercentage", attributeData.m_fStalkAttackIdlePercentage);
	f.XML_ChildValue("SuppressionTime", attributeData.m_fSuppressionTime);
	f.XML_ChildValue("CanBeSuppressed", attributeData.m_bCanBeSuppressed);
	f.XML_ChildValue("CanAttackRanged", attributeData.m_bCanAttackRanged);
	f.XML_ChildValue("AttacksRequireWalkableTrue", attributeData.m_bAttacksRequireWalkable);
	f.XML_ChildValue("CarefulWithRangedAttacks", attributeData.m_bCarefulWithRangedAttacks);
	f.XML_Element("Stances", stanceList);
	f.XML_Element("DefaultSensors", useSensorList);
	f.XML_ChildValue("BiasKill", attributeData.m_fAttackBias_Kill);
	f.XML_ChildValue("DefaultAggressionLevel", attributeData.m_defaultAggressionLevel);
	f.XML_ChildValue("DefaultConfidence", attributeData.m_fDefaultConfidence);
	f.XML_Element("EventConfidenceEffects", attributeData.m_dEventConfidenceEffectList);
	f.XML_Element("MovementControllers", attributeData.m_dMovementControllers);
	f.XML_ChildValue("SplineGen_TanOffsetInchesPerFootPerSecond", attributeData.m_fSplineGen_TanOffsetInchesPerFootPerSecond);
	f.XML_ChildValue("SplineGen_MaxTanDistance", attributeData.m_fSplineGen_MaxTanDistance);
	f.XML_ChildValue("SplineGen_EndTangentLengthFraction", attributeData.m_fSplineGen_EndTangentLengthFraction);
	f.XML_ChildValue("SplineGen_StartTangentLengthFraction", attributeData.m_fSplineGen_StartTangentLengthFraction);
	f.XML_ChildValue("SplineNav_DotCompareForTBoost", attributeData.m_fSplineNav_DotCompareForTBoost);
	f.XML_ChildValue("SplineNav_TBoostBySampleFactor", attributeData.m_fSplineNav_TBoostBySampleFactor);
	f.XML_ChildValue("SplineNav_SampleSizeInchesPerFoot", attributeData.m_fSplineNav_SampleSizeInchesPerFoot);
	f.XML_ChildValue("Nav_NoSplineTurnSpeedMin", attributeData.m_fNav_NoSplineTurnSpeedMin);
	f.XML_ChildValue("Nav_NoSplineTurnSpeedMax", attributeData.m_fNav_NoSplineTurnSpeedMax);
	f.XML_ChildValue("Nav_WithSplineTurnSpeedMin", attributeData.m_fNav_WithSplineTurnSpeedMin);
	f.XML_ChildValue("Nav_WithSplineTurnSpeedMax", attributeData.m_fNav_WithSplineTurnSpeedMax);
	f.XML_ChildValue("Nav_IMSInteractDotCompare", attributeData.m_fNav_IMSInteractDotCompare);
	f.XML_ChildValue("Nav_CharAvoidanceDotCompare", attributeData.m_fNav_CharAvoidanceDotCompare);
	f.XML_ChildValue("Nav_UseSplines", attributeData.m_bNav_UseSplines);
	f.XML_ChildValue("Nav_AllowSplineElapsedMax", attributeData.m_fNav_AllowSplineElapsedMax);
	f.XML_ChildValue("Nav_StringPullIterations", attributeData.m_nNav_StringPullIterations);
	f.XML_ChildValue("AutoDecayAwareness", attributeData.m_bAutoDecayAwareness);
	f.XML_ChildValue("AwarenessDecayTimeWhenAlert", attributeData.m_fAwarenessDecayTimeAlert);
	f.XML_ChildValue("AwarenessDecayTimeWhenSuspicious", attributeData.m_fAwarenessDecayTimeSuspicious);
	if (f.XML_IsReading())
	{
		attributeData.m_eCharClass = TAITools::CharClassNameToEnum(*charClassName);
		attributeData.m_attributeSetName = TIDString(attribSetName);
		for (int iCharType = 0; iCharType < TAITools::GetNumCharacterClasses(); ++iCharType)
		{
			attributeData.m_dCharacterStances[iCharType] = (EAIStance)1;
		}
		for (int iStance = 0; iStance < stanceList.dStances.Length(); ++iStance)
		{
			TAIXMLAttributeSetStanceData& stanceData = stanceList.dStances[iStance];
			EAICharClass charClass = TAITools::CharClassNameToEnum(*stanceData.charClass);
			EAIStance stanceType = TAITools::StanceNameToEnum(*stanceData.stanceValue);
			if (charClass != (EAICharClass)-1 && stanceType != (EAIStance)-1)
			{
				attributeData.m_dCharacterStances[charClass] = stanceType;
			}
		}
		for (int iSensor = 0; iSensor < useSensorList.dSensors.Length(); ++iSensor)
		{
			TAIXMLUseSensor& tmp = useSensorList.dSensors[iSensor];
			EAISensorType eSensor = TAITools::SensorTypeNameToEnum(*tmp.sensorName);
			if (eSensor != (EAISensorType)-1)
			{
				attributeData.m_dDefaultSensors.Add(eSensor);
			}
		}
	}
}
// Reads or writes the constants. Reading also rebuilds the lists of interest point and aggression names.
inline void TAIDB_ConstantsRecord::XML_Serialize(TXMLPropertyFormatter& f)
{
	TXMLCustomFieldContainer::XML_Serialize(f);
	f.XML_ChildValue("PathNodeArrivalThreshold", fPathNodeDistThreshold);
	f.XML_ChildValue("TargetWalkableOptimizeTime", fTargetWalkableOptimizeTime);
	f.XML_ChildValue("EasyAIBlockDelayMultiplier", fEasyAIBlockDelayMultiplier);
	f.XML_ChildValue("MoveInCoverArrivalThreshold", fMoveInCoverArrivalThreshold);
	f.XML_ChildValue("SquadBoundWidth", fSquadBoundWidth);
	f.XML_ChildValue("SquadBoundHeight", fSquadBoundHeight);
	f.XML_ChildValue("PathHeatInitial", fPathHeatInitial);
	f.XML_ChildValue("PathHeatDecayRate", fPathHeatDecayRate);
	f.XML_ChildValue("DynBlocking_NodeShiftBuffer", fDynBlocking_NodeShiftBuffer);
	f.XML_ElementList("InterestPoint", dIPList, INT_MAX);
	f.XML_ElementList("AggressionLevel", dAggrList, INT_MAX);
	if (f.XML_IsReading())
	{
		m_dInterestPointTypes.Clear();
		for (unsigned int i = 0; i < (unsigned int)dIPList.Length(); ++i)
			m_dInterestPointTypes.Add(dIPList.At(i).typeName);
		m_dAggressionLevels.Clear();
		for (unsigned int i = 0; i < (unsigned int)dAggrList.Length(); ++i)
			m_dAggressionLevels.Add(dAggrList.At(i).aggressionLevelName);
	}
}
// Returns the names of the interest point types.
inline const TArray<TIDString>& TAIDB_ConstantsRecord::GetInterestPointTypes()
{
	return m_dInterestPointTypes;
}
// Builds the activity's settings from their XML form.
inline TAIDB_ActivityRecord::TAIDB_ActivityRecord(TAIXMLActivity& data)
{
	InitFromXmlData(data);
}
// Returns the AI database. The first call creates it, still without any data.
inline TAIDatabaseMgr* TAIDatabaseMgr::GetInstance() // FUNCTION: SHH 0x101587e0
{
	if (!s_pDBMGR)
	{
		Mem_PushCategory("AI_AI_MEMCAT_DATABASE", MEMORYGROUP_PROGRAMMING);
		s_pDBMGR = new TAIDatabaseMgr;
		Mem_PopCategory("AI_AI_MEMCAT_DATABASE");
	}
	return s_pDBMGR;
}
// Deletes the AI database, if there is one.
inline void TAIDatabaseMgr::Destroy() // FUNCTION: SHH 0x10606960
{
	if (s_pDBMGR)
		delete s_pDBMGR;
}
// These return how many types of each kind the game had at the last LoadAIData(); unset before that.
inline int TAIDatabaseMgr::GetNumActions() { return m_nNumActions; }
inline int TAIDatabaseMgr::GetNumSensors() { return m_nNumSensors; }
inline int TAIDatabaseMgr::GetNumGoals() { return m_nNumGoals; }
inline int TAIDatabaseMgr::GetNumCharClasses() { return m_nNumCharClasses; }
inline int TAIDatabaseMgr::GetNumActivities() { return m_nNumActivities; }

































































// Reads or writes the face flags, the edge flags and the barred character classes. Reading adds the flag names
// to the existing lists. The barred classes end up in a set of bits that nothing reads, so no class is really
// kept out by it.
inline void TAIDB_NavMeshFlagsRecord::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10667ea0
{
	TXMLCustomFieldContainer::XML_Serialize(f);





	f.XML_Element("NavFacePropGroup", propGroupFaces);
	f.XML_Element("NavFacePropGroupDisallowChars", propGroupChars);
	f.XML_Element("NavEdgePropGroup", propGroupEdges);

	if (f.XML_IsReading())
	{
		for (unsigned int iFlag = 0; iFlag < (unsigned int)propGroupFaces.dFaceFlags.Length(); ++iFlag)
		{
			m_dFaceFlagNames.Add(propGroupFaces.dFaceFlags[iFlag].flagName);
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
	}
}































































































































































































// Returns the AI constants. They must have been loaded: a missing record asserts and gives NULL.
inline TAIDB_ConstantsRecord* TAIDatabaseMgr::GetConstantsRecord() { ASSERTMSG(m_pConstantsRecord, "AIDatabase constants record has not been loaded or found."); return m_pConstantsRecord; } // FUNCTION: SHH 0x101978a0
inline TAIDB_NavMeshFlagsRecord* TAIDatabaseMgr::GetNavMeshFlagsRecord() { ASSERTMSG(m_pNavMeshFlagsRecord, "AIDatabase navmesh record has not been loaded or found."); return m_pNavMeshFlagsRecord; } // FUNCTION: SHH 0x106c68f0


#endif
