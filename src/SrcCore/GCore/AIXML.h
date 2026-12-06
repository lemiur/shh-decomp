#ifndef AIXML_H
#define AIXML_H

#include <limits.h>
#include "AIEnumValues.h"
#include "StdDynArray.h"
#include "StdIDString.hpp"
#include "StdMap.h"
#include "StdString.h"
#include "TXMLPropertyFormatter.h"

struct TAIDB_AttributeSetRecord;
























struct TXMLCustomField
{
	enum EFieldType
	{
		FIELDTYPE_Integer = 0,
		FIELDTYPE_Float = 1,
		FIELDTYPE_Boolean = 2,
		FIELDTYPE_String = 3,
	};
	TIDString m_fieldName;
	TXMLCustomField::EFieldType m_eFieldType;
	TString fieldType;
	union
	{
		int m_nFieldValue;
		float m_fFieldValue;
		bool m_bFieldValue;
	};
	TString m_sFieldValue;
	float GetAsFloat() const { ASSERT(m_eFieldType == FIELDTYPE_Float); return m_fFieldValue; }
	int GetAsInteger() const;
	bool GetAsBoolean() const;















	const TString& GetAsString() const { ASSERT(m_eFieldType == FIELDTYPE_String); return m_sFieldValue; }



	void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x106524f0 // The calls and branches agree, but the XML attribute calls leave different inline frame slots.
	{
		f.XML_Attr("Type", fieldType);
		f.XML_Attr("Name", m_fieldName);

		if (StrICmp(fieldType.GetBufPtr(), "Integer") == 0 || StrICmp(fieldType.GetBufPtr(), "Int") == 0)
		{
			if (f.XML_IsReading())
				m_eFieldType = FIELDTYPE_Integer;
			f.XML_Attr("Value", m_nFieldValue);
		}
		else if (StrICmp(fieldType.GetBufPtr(), "Float") == 0)
		{
			if (f.XML_IsReading())
				m_eFieldType = FIELDTYPE_Float;
			f.XML_Attr("Value", m_fFieldValue);
		}
		else if (StrICmp(fieldType.GetBufPtr(), "Bool") == 0 || StrICmp(fieldType.GetBufPtr(), "Boolean") == 0)
		{
			if (f.XML_IsReading())
				m_eFieldType = FIELDTYPE_Boolean;
			f.XML_Attr("Value", m_bFieldValue);
		}
		else if (StrICmp(fieldType.GetBufPtr(), "String") == 0)
		{
			if (f.XML_IsReading())
				m_eFieldType = FIELDTYPE_String;
			f.XML_Attr("Value", m_sFieldValue);
		}
		else
		{





			ASSERTMSG(0, fieldType.GetBufPtr());
		}
	}
};





struct TXMLCustomFieldContainer
{
	TArray<TXMLCustomField> dFields;
	void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x106521e0
	{
		f.XML_ElementList("CustomField", dFields, INT_MAX);
		if (f.XML_IsReading())
		{
			for (unsigned int i = 0; i < dFields.Length(); ++i)
			{
				TXMLCustomField& field = dFields.At(i);
				m_dCustomFields.Add(static_cast<unsigned int>(field.m_fieldName.ToUlong()), field);
			}
		}
	}

	const TXMLCustomField* GetCustomField(const TIDString& fieldName)
	{
		if (m_dCustomFields.Contains(static_cast<unsigned int>(fieldName.ToUlong())))
		{
			const TXMLCustomField* pField = &m_dCustomFields.GetAsRef(static_cast<unsigned int>(fieldName.ToUlong()));
			return pField;
		}
		return 0;
	}
	TMap<unsigned int,TXMLCustomField> m_dCustomFields;
};
















struct TXMLNavmeshFacePropFlag
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("name", flagName);
	}

	TIDString flagName;
};

struct TXMLNavmeshFacePropGroup
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Name", name);
		f.XML_ElementList("NavMeshFaceFlag", dFaceFlags, INT_MAX);
	}

	TString name;
	TArray<TXMLNavmeshFacePropFlag> dFaceFlags;
};

struct TXMLNavmeshEdgePropFlag
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("name", flagName);
	}

	TIDString flagName;
};

struct TXMLNavmeshEdgePropGroup
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("NavMeshEdgeFlag1", dEdgeFlags, INT_MAX);
	}

	TArray<TXMLNavmeshEdgePropFlag> dEdgeFlags;
};













struct TAIXMLVector2
{
	TAIXMLVector2() : x(0.0f), y(0.0f)
	{
	}
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("X", x);
		f.XML_Attr("Y", y);
	}

	bool Init();
	float x;
	float y;
};



















struct TAIXMLStimulusType : public TXMLCustomFieldContainer
{
	TAIXMLStimulusType() // FUNCTION: SHH 0x10665b90
		: fDistance(0.0f), fVerticalRadius(0.0f), fDuration(0.0f), nAlarmLevel(0),
		  fStimulationIncreaseRateAlert(0.0f), fStimulationIncreaseRateSuspicious(0.0f), fStimulationIncreaseRateUnalert(0.0f),
		  fStimulationDecreaseRateAlert(0.0f), fStimulationDecreaseRateSuspicious(0.0f), fStimulationDecreaseRateUnalert(0.0f),
		  nFalseStimulationLimit(0), bRequireSourceIsNotSelf(false), bRequireSourceIsSelf(false)
	{
		stimulusName = "";
		stimulusType = "";
		senseType = "";
	}

	void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10664fb0
	{
		TXMLCustomFieldContainer::XML_Serialize(f);
		f.XML_Attr("Type", stimulusName);
		f.XML_ChildValue("StimulusType", stimulusType);
		f.XML_ChildValue("SenseType", senseType);
		f.XML_ChildValue("Distance", fDistance);
		f.XML_ChildValue("VerticalRadius", fVerticalRadius);
		f.XML_ChildValue("Duration", fDuration);
		f.XML_ChildValue("AlarmLevel", nAlarmLevel);
		f.XML_ChildValue("StimulationIncreaseRateAlert", fStimulationIncreaseRateAlert);
		f.XML_ChildValue("StimulationIncreaseRateSuspicious", fStimulationIncreaseRateSuspicious);
		f.XML_ChildValue("StimulationIncreaseRateUnalert", fStimulationIncreaseRateUnalert);
		f.XML_ChildValue("StimulationDecreaseRateAlert", fStimulationDecreaseRateAlert);
		f.XML_ChildValue("StimulationDecreaseRateSuspicious", fStimulationDecreaseRateSuspicious);
		f.XML_ChildValue("StimulationDecreaseRateUnalert", fStimulationDecreaseRateUnalert);
		f.XML_ChildValue("FalseStimulationLimit", nFalseStimulationLimit);
		f.XML_ChildValue("RequireSourceIsNotSelf", bRequireSourceIsNotSelf);
		f.XML_ChildValue("RequireSourceIsSelf", bRequireSourceIsSelf);
		f.XML_Element("ReactionDelay", reactionDelayVec, 0, "id");
	}

	TString stimulusName;
	TString stimulusType;
	TString senseType;
	float fDistance;
	float fVerticalRadius;
	float fDuration;
	unsigned char nAlarmLevel;
	float fStimulationIncreaseRateAlert;
	float fStimulationIncreaseRateSuspicious;
	float fStimulationIncreaseRateUnalert;
	float fStimulationDecreaseRateAlert;
	float fStimulationDecreaseRateSuspicious;
	float fStimulationDecreaseRateUnalert;
	unsigned char nFalseStimulationLimit;
	bool bRequireSourceIsNotSelf;
	bool bRequireSourceIsSelf;
	bool Init();
	TAIXMLVector2 reactionDelayVec;
};
























struct TAIXMLStimulusList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Stimulus", dStimuli, INT_MAX);
	}

	TArray<TAIXMLStimulusType> dStimuli;
};

















struct TAIXMLAttributeSetStanceData
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("CharacterClass", charClass);
		f.XML_Attr("Value", stanceValue);
	}

	TString charClass;
	TString stanceValue;
};

struct TAIXMLAttributeSetStanceList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Stance", dStances, INT_MAX);
	}
	TArray<TAIXMLAttributeSetStanceData> dStances;
};
































struct TAIXMLAttributeSetList
{
	virtual ~TAIXMLAttributeSetList() {}

	virtual void XML_Serialize(TXMLPropertyFormatter& f) {}
	virtual int GetNumAttribSets() { return 0; }
	virtual TAIDB_AttributeSetRecord* GetRecordByIndex(int) = 0;
};

template <class T>
struct TAIXMLAttributeSetListBase : public TAIXMLAttributeSetList
{
	virtual void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("AttributeSet", dAttributeSets, INT_MAX);
	}
	virtual int GetNumAttribSets() { return dAttributeSets.Length(); }
	virtual TAIDB_AttributeSetRecord* GetRecordByIndex(int iIndex) { return &dAttributeSets.At(iIndex); }

	TArray<T> dAttributeSets;
};

























struct TAIXMLActionSetEntry
{
	TAIXMLActionSetEntry()
	{
		actionType = "";
	}


	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Type", actionType);
	}

	TString actionType;
};









struct TAIXMLActionSetActionList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Action", dActionList, INT_MAX);
	}

	TArray<TAIXMLActionSetEntry> dActionList;
};








struct TAIXMLActionSet
{
	TAIXMLActionSet()
	{
		setName = "";
	}


	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Name", setName);
		f.XML_Element("Actions", actionList, 0, "id");
	}

	TString setName;
	TAIXMLActionSetActionList actionList;
	bool Init();
};












struct TAIXMLActionSetList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("ActionSet", dActionSets, INT_MAX);
	}

	TArray<TAIXMLActionSet> dActionSets;
};

















struct TAIXMLGoalSetEntry
{
	TAIXMLGoalSetEntry()
	{
		goalName = "";
	}


	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Type", goalName);
	}

	TString goalName;
};











struct TAIXMLGoalSetGoalList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Goal", dGoalList, INT_MAX);
	}

	TArray<TAIXMLGoalSetEntry> dGoalList;
};










struct TAIXMLGoalSet
{
	TAIXMLGoalSet()
	{
		setName = "";
	}


	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Name", setName);
		f.XML_Element("Goals", goalList, 0, "id");
	}

	TString setName;
	TAIXMLGoalSetGoalList goalList;
	bool Init();
};













struct TAIXMLGoalSetList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("GoalSet", dGoalSets, INT_MAX);
	}

	TArray<TAIXMLGoalSet> dGoalSets;
};





















struct TAIXMLAction : public TXMLCustomFieldContainer
{
	TAIXMLAction() // FUNCTION: SHH 0x10664340
		: fActionCost(1.0f), fActionPrecedence(1.0f), bInterruptible(false),
		  fActionProbability(1.0f), fUpdateRate(0.0f), bHeadTrackTarget(false), bFaceTarget(false), bRequired(false)
	{
	}

	void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10663fd0
	{
		TXMLCustomFieldContainer::XML_Serialize(f);
		f.XML_Attr("Type", typeName);
		f.XML_Attr("Class", className);
		f.XML_ChildValue("Cost", fActionCost);
		f.XML_ChildValue("Precedence", fActionPrecedence);
		f.XML_ChildValue("Interruptible", bInterruptible);
		f.XML_ChildValue("Probability", fActionProbability);
		f.XML_ChildValue("Awareness", awarenessName);
		f.XML_ChildValue("UpdateRate", fUpdateRate);
		f.XML_ChildValue("HintType", hintTypeName);
		f.XML_ChildValue("HeadTrackTarget", bHeadTrackTarget);
		f.XML_ChildValue("FaceTarget", bFaceTarget);
		f.XML_ChildValue("MinAggression", minAggressionLevel);
		f.XML_ChildValue("MaxAggression", maxAggressionLevel);
		f.XML_ChildValue("Required", bRequired);
	}

	TString typeName;
	TString className;
	TString awarenessName;
	TString hintTypeName;
	float fActionCost;
	float fActionPrecedence;
	bool bInterruptible;
	float fActionProbability;
	float fUpdateRate;
	bool bHeadTrackTarget;
	bool bFaceTarget;
	bool bRequired;
	TIDString minAggressionLevel;
	TIDString maxAggressionLevel;
};












struct TAIXMLActionList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Action", dActions, INT_MAX);
	}

	TArray<TAIXMLAction> dActions;
};


















struct TAIXMLUseSensor
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Name", sensorName);
	}

	TString sensorName;
};












struct TAIXMLUseSensorsList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Sensor", dSensors, INT_MAX);
	}

	TArray<TAIXMLUseSensor> dSensors;
};















struct TAIXMLGoal : public TXMLCustomFieldContainer
{
	TAIXMLGoal() // FUNCTION: SHH 0x10663150
		: fIntrinsicRelevance(1.0f), bReEvalOnSatisfaction(false), fRecalcRateMin(0.0f), fRecalcRateMax(0.0f),
		  fActivateChance(1.0f), fInterruptPriority(1.0f), bRequired(false), fFrequency(0.0f)
	{
	}


	void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10662290
	{
		TXMLCustomFieldContainer::XML_Serialize(f);
		f.XML_Attr("Type", goalTypeName);
		f.XML_Attr("Class", goalClassName);
		f.XML_ChildValue("IntrinsicRelevance", fIntrinsicRelevance);
		f.XML_ChildValue("ReEvalOnSatisfaction", bReEvalOnSatisfaction);
		f.XML_ChildValue("RecalcRateMin", fRecalcRateMin);
		f.XML_ChildValue("RecalcRateMax", fRecalcRateMax);
		f.XML_ChildValue("ActivateChance", fActivateChance);
		f.XML_ChildValue("InterruptPriority", fInterruptPriority);
		f.XML_ChildValue("Frequency", fFrequency);
		f.XML_ChildValue("MinAwareness", minAwarenessName);
		f.XML_ChildValue("MaxAwareness", maxAwarenessName);
		f.XML_ChildValue("HintType", hintTypeName);
		f.XML_ChildValue("MinAggression", minAggressionLevel);
		f.XML_ChildValue("MaxAggression", maxAggressionLevel);
		f.XML_ChildValue("Required", bRequired);
		f.XML_Element("UseSensors", sensorList, 0, "id");
	}

	TString hintTypeName;
	TString goalTypeName;
	TString goalClassName;
	float fIntrinsicRelevance;
	bool bReEvalOnSatisfaction;
	float fRecalcRateMin;
	float fRecalcRateMax;
	float fActivateChance;
	float fInterruptPriority;
	bool bRequired;
	float fFrequency;
	TString minAwarenessName;
	TString maxAwarenessName;
	TAIXMLUseSensorsList sensorList;
	TIDString minAggressionLevel;
	TIDString maxAggressionLevel;
};














struct TAIXMLGoalList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Goal", dGoals, INT_MAX);
	}

	TArray<TAIXMLGoal> dGoals;
};

















struct TAIXMLSensorStimulusType
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Type", stimulusTypeName);
	}

	TString stimulusTypeName;
};












struct TAIXMLSensorStimulusTypeList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Stimulus", dStimuli, INT_MAX);
	}

	TArray<TAIXMLSensorStimulusType> dStimuli;
};









struct TAIXMLSensor : public TXMLCustomFieldContainer
{
	TAIXMLSensor() // FUNCTION: SHH 0x10667550
		: fSensorUpdateRate(0.0f)
	{
	}


	void XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x106667b0 // The formatter element call leaves a different inline frame and temporary.
	{
		TXMLCustomFieldContainer::XML_Serialize(f);
		f.XML_Attr("Type", sensorType);
		f.XML_ChildValue("Class", sensorClass);
		f.XML_ChildValue("UpdateRate", fSensorUpdateRate);
		f.XML_ChildValue("HintType", hintType);
		f.XML_ChildValue("InfoBoundType", infoBoundType);
		f.XML_Element("Stimuli", stimulusList, 0, "id");
	}

	TString sensorType;
	TString sensorClass;
	float fSensorUpdateRate;
	TString hintType;
	TString infoBoundType;
	TAIXMLSensorStimulusTypeList stimulusList;
};












struct TAIXMLSensorList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Sensor", dSensors, INT_MAX);
	}

	TArray<TAIXMLSensor> dSensors;
};


















struct TAIXMLActivitySetEntry
{
	TAIXMLActivitySetEntry()
	{
		activityName = "";
	}


	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Type", activityName);
	}

	TString activityName;
};











struct TAIXMLActivitySetActivityList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Activity", dActivities, INT_MAX);
	}

	TArray<TAIXMLActivitySetEntry> dActivities;
};










struct TAIXMLActivitySet
{
	TAIXMLActivitySet()
	{
		setName = "";
	}


	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_Attr("Name", setName);
		f.XML_Element("Activities", activityList, 0, "id");
	}

	TString setName;
	TAIXMLActivitySetActivityList activityList;
	bool Init();
};













struct TAIXMLActivitySetList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("ActivitySet", dActivitySets, INT_MAX);
	}

	TArray<TAIXMLActivitySet> dActivitySets;
};




















struct TAIXMLActivity : public TXMLCustomFieldContainer
{
	TAIXMLActivity() // FUNCTION: SHH 0x10661840
		: eActivity(ACTIVITYTYPE_INVALID), nPriority(0), fUpdateRate(0.0f), fTimeout(0.0f)
	{
	}

	EAIActivityType eActivity;
	int nPriority;
	float fUpdateRate;
	float fTimeout;
	TString activityTypeName;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};


























struct TAIXMLActivityList
{
	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementList("Activity", dActivities, INT_MAX);
	}

	TArray<TAIXMLActivity> dActivities;
};

#endif
