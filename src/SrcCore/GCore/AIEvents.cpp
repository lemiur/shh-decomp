#include "AIEvents.h"
#include "StdDynArray.hpp"
#include "TProperty.h"
#include <Slayer\standard\TPropertySystem.h>
#include "AITriggers.h"
#include "AIConditions.h"
#include "AIConfidence.h"
#include "StdSequenceOptimizers.hpp"
#include "StdRTTI.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "AIAttributes.h"
#include "GObjects/InstanceManager.h"
// include: c:\slayer\PC
#include "AIConditionMgr.h"
#include "GObjects/GO.h"
#define _AI_NAME_ARRAY_LENGTH(names) (sizeof(names) / sizeof((names)[0]) - 1)

// GLOBAL: SHH 0x118e61b8
const char* s_AIEventNamesCore[] =
{
	"First Threat Detected",
	"First Threat Spotted",
	"Damage Taken",
	"Squad Member Took Damage",
	"Squad Member Died",
	"Suppressed",
	"Heard Enemy",
	"Damaged Enemy",
	"Attacked Enemy via Melee",
	"Weapon Acquired",
	"New Threat Spotted",
	"New Threat Detected",
	"Heard Noise",
	"Every Frame",
	"Can't Path To Enemy",
	0
};

















TAIEvents::TAIEvents() : m_pAI(0) // FUNCTION: SHH 0x105f6ad0
{
	ASSERTMSG(AIEVENT_MAX_CORE == _AI_NAME_ARRAY_LENGTH(s_AIEventNamesCore), "Events enumeration and events name array are out of sync!");


	for (unsigned int i = 0; i < AIEVENT_MAX_CORE; i++)
	{
		m_dEventDefs[i].idsEventName = TIDString(s_AIEventNamesCore[i]);
	}
}









bool TAIEvents::Initialize(TAI* pAI) // FUNCTION: SHH 0x105f6c20
{
	ASSERTMSG(pAI, "Invalid AI ptr sent to AI events.");



	m_pAI = pAI;

	m_dEventDefs[0].szDlgType = "FSE";
	return true;
}








void TAIEvents::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105f6cd0
{


	for (unsigned int i = 0; i < 15; i++)
	{
		pScriptDef->Prop_AddGrpList_(s_AIEventNamesCore[i], m_dEventHandlerArrays[i], 0x100, 0, __FILE__, __LINE__);
	}
}










void TAIEvents::HandleEvent(int eEvent, void* pScriptData) // FUNCTION: SHH 0x105f6d40
{


	ASSERTMSG(eEvent >= 0, "TAIEvents::NotifyEvent(): Invalid event.");
	if (eEvent < 15)
	{

		ApplyConfidenceEffects(m_dEventDefs[eEvent]);



		TriggerObject(m_dEventDefs[eEvent].pTriggerObject);
		TriggerScript(m_dEventDefs[eEvent].sScriptName, pScriptData);
		TriggerDialog(m_dEventDefs[eEvent].szDlgType);



		TArray<TAIEventHandler>& dHandlers = m_dEventHandlerArrays[eEvent];
		for (unsigned int i = 0; i < dHandlers.Length(); i++)
		{
			dHandlers[i].ExecuteIfValid(m_pAI);
		}
	}

	HandleEventSpecial(eEvent, pScriptData);
}










void TAIEvents::ApplyConfidenceEffects(const TAIEventDef& eventDef) // FUNCTION: SHH 0x105f6ec0
{






	const TArray<TEventConfidenceEffect>& dEffects = m_pAI->GetAttributes()->Get_EventConfidenceEffect().m_dConfidenceEffects;

	for (unsigned int i = 0; i < dEffects.Length(); i++)
	{
		const TEventConfidenceEffect& effect = dEffects[i];
		if (effect.m_eventName == eventDef.idsEventName)
			effect.Apply(m_pAI);
	}
}









void TAIEvents::AttachScript(int eEvent, const TIDString& scriptName) // FUNCTION: SHH 0x105f6f50
{
	ASSERTMSG(eEvent >= 0, "TAIEvents::AttachScript(): Invalid event.");
	if (eEvent < 15)
	{
		m_dEventDefs[eEvent].sScriptName = scriptName;
	}
}









void TAIEvents::HandleEventSpecial(int eEvent, void* pScriptData) // FUNCTION: SHH 0x105f7010
{
	IAIHint* pHint = GetDestinationHint();
	bool bClearHint = false;

	switch (eEvent)
	{
	case AIEVENT_FirstThreatDetected:
	case AIEVENT_NewThreatDetected:
		{
			if (pHint && pHint->CancelIfEnemyDetected())
				bClearHint = true;
		}
		break;

	case AIEVENT_FirstThreatSpotted:
	case AIEVENT_NewThreatSpotted:
		{
			if (pHint && pHint->CancelIfEnemySpotted())
				bClearHint = true;
		}
		break;

	case AIEVENT_SquadMemberDied:
		{
			if (pHint && pHint->CancelIfSquadMemberDies())
				bClearHint = true;
		}
		break;

	case AIEVENT_TookDamage:
		{
			if (pHint && pHint->CancelIfAttacked())
				bClearHint = true;
		}
		break;

	case AIEVENT_Suppressed:
		{
			if (pHint && pHint->CancelIfAttacked())
				bClearHint = true;
		}
		break;

	case AIEVENT_HeardEnemy:
		{
			if (pHint && pHint->CancelIfEnemyHeard())
				bClearHint = true;
		}
		break;

	case AIEVENT_HeardNoise:
		{
			TAIStimulusRecord* pStimRecord = (TAIStimulusRecord*)pScriptData;
			if (pStimRecord)
			{
				TEventParams_HearNoise params;
				params.m_location = pStimRecord->m_vStimulusPos;
				params.m_noiseMaker = TGO::GetObject(pStimRecord->m_hStimulusSource, false);
				params.m_eStimType = pStimRecord->m_eStimulusType;
				params.m_volume = 1.0f;
				m_pAI->m_pCharacter->Event_HearNoise(params);
			}
		}
		break;
	}
	if (bClearHint)
	{
		ClearHintTasks();
	}
}









void TAIEvents::TriggerScript(const TIDString& scriptName, void* pScriptData) // FUNCTION: SHH 0x105f7230
{
	if (!scriptName.IsEmpty())
		m_pAI->m_pCharacter->ExecuteScript(scriptName, 0.0f, pScriptData);
}











void TAIEvents::TriggerObject(IObject* pObject) // FUNCTION: SHH 0x105f7290
{
	if (pObject)
		m_pAI->m_pCharacter->SendTrigger(pObject, false);
}











void TAIEvents::TriggerDialog(char* dlgType) // FUNCTION: SHH 0x105f72d0
{
	if (dlgType)
		TAITools::OfferDialog(m_pAI, dlgType);
}











void TAIEvents::ClearHintTasks() // FUNCTION: SHH 0x105f7300
{
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_UseHint, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);
}









IAIHint* TAIEvents::GetDestinationHint() // FUNCTION: SHH 0x105f73b0
{
	IAIHint* pHint = m_pAI->GetBrain()->Get_DestinationHint();
	return pHint;
}









IAIHint* TAIEvents::GetCurrentHint() // FUNCTION: SHH 0x105f73f0
{
	return m_pAI->GetCurrentHint(false);
}

void TAIEvents::UpdateProperties() // FUNCTION: SHH 0x105f7410
{


	for (unsigned int i = 0; i < 15; i++)
	{

		TArray<TAIEventHandler>& dHandlers = m_dEventHandlerArrays[i];

		for (unsigned int j = 0; j < dHandlers.Length(); j++)
			dHandlers.At(j).UpdateProperties();
	}
}











TAIEventHandler::TAIEventHandler() : m_bExecuteOnce(false), m_bExecuted(false) // FUNCTION: SHH 0x105f7490
{

}

void TAIEventHandler::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x105f7500 // Frame 4 bytes larger with the same instructions; the TAIConditionProps default constructor (aiconditions.h:129) is empty here, retail also stores 0 to the trait (see Prop_AddGrpList__<TAIConditionProps> at 0x105f8da0).
{
	pScriptDef->Prop_AddGrpList_("Conditions", m_dConditionProps, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Conditions that must be TRUE for this trigger to fire.");
	pScriptDef->Prop_AddGrpList_("Triggers", m_dTriggers, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Triggers to fire when all conditions are met.");
	pScriptDef->Prop_AddBool("Execute Only Once", m_bExecuteOnce, 0)->SetHelpText("If true, the event handlers will only execute once.");
}

void TAIEventHandler::UpdateProperties() // FUNCTION: SHH 0x105f75b0
{


	for (unsigned int i = 0; i < m_dTriggers.Length(); i++)
	{
		m_dTriggers.At(i).UpdateProperties();
	}
}

void TAIConditionProps::UpdateProps() // FUNCTION: SHH 0x105f9110
{
	if (GetData())
	{
		GetData()->UpdateProps();
	}
}

void TAIEventHandler::ExecuteIfValid(TAI* pAI) // FUNCTION: SHH 0x105f7610
{


	if (m_bExecuteOnce && m_bExecuted)
		return;



	TAIConditionMgr* pConditionMgr = TAIConditionMgr::GetInstance();
	ASSERT(pConditionMgr);

	for (unsigned int i = 0; i < m_dConditionProps.Length(); i++)
	{
		TAIConditionProps& conditionProps = m_dConditionProps[i];
		if (!pConditionMgr->EvaluateCondition(pAI, &conditionProps))
			return;
	}





	for (unsigned int i = 0; i < m_dTriggers.Length(); i++)
	{
		TAITriggerBase& trigger = m_dTriggers[i];
		ASSERT(trigger.GetData());
		if (trigger.GetData())
			trigger.GetData()->Execute(pAI);
	}

	m_bExecuted = true;
}
// FUNCTION: SHH 0x105f8a40 ??$Prop_AddGrpList__@UTAIEventHandler@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAIEventHandler@@@@FG0H@Z
// FUNCTION: SHH 0x105f8da0 ??$Prop_AddGrpList__@UTAIConditionProps@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAIConditionProps@@@@FG0H@Z
// FUNCTION: SHH 0x105f91a0 ??$Prop_AddGrpList__@UTAITriggerBase@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAITriggerBase@@@@FG0H@Z
// FUNCTION: SHH 0x105f7ba0 ?GetInstance@TAIConditionMgr@@SAPAU1@XZ
// Compiler-generated in this object:
// FUNCTION: SHH 0x105f7b30 ??1TAIEventDef@@QAE@XZ
// FUNCTION: SHH 0x105f83e0 ??_G?$TArray@UTAIEventHandler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105f8420 ??_E?$TArray@UTAITriggerBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105f8460 ??_G?$TArray@UTAIConditionProps@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105f9160 ??_GTAIConditionProps@@UAEPAXI@Z
// FUNCTION: SHH 0x105f9530 ??_GTAITriggerBase@@UAEPAXI@Z
// FUNCTION: SHH 0x105f9570 ??1?$TProperty_GroupList@UTAIEventHandler@@@@UAE@XZ
template TProperty_GroupList<TAIEventHandler>::~TProperty_GroupList();
// FUNCTION: SHH 0x105f9590 ??1TAIEventHandler@@QAE@XZ
// FUNCTION: SHH 0x105f9600 ??1?$TProperty_GroupList@UTAIConditionProps@@@@UAE@XZ
template TProperty_GroupList<TAIConditionProps>::~TProperty_GroupList();
// FUNCTION: SHH 0x105f9620 ??1?$TProperty_GroupList@UTAITriggerBase@@@@UAE@XZ
template TProperty_GroupList<TAITriggerBase>::~TProperty_GroupList();
// FUNCTION: SHH 0x105fb810 ??_G?$TProperty_GroupList@UTAIEventHandler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105fb850 ??4TAIEventHandler@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x105fb8b0 ??_G?$TProperty_GroupList@UTAIConditionProps@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105fb8f0 ??_G?$TProperty_GroupList@UTAITriggerBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105fb930 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x105fb970 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x105fb9b0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x105fc920 ??0TAIEventHandler@@QAE@ABU0@@Z

// FUNCTION: SHH 0x105f7ca0 ??0?$TArray@UTAIEventHandler@@@@QAE@XZ
template TArray<TAIEventHandler>::TArray();
// FUNCTION: SHH 0x105f7d20 ??1?$TArray@UTAIEventHandler@@@@UAE@XZ
template TArray<TAIEventHandler>::~TArray();
// FUNCTION: SHH 0x105f7e20 ?OnHeapSwitch@?$TArray@UTAIEventHandler@@@@UAEXXZ
template void TArray<TAIEventHandler>::OnHeapSwitch();
// FUNCTION: SHH 0x105f7e60 ?OnHeapReset@?$TArray@UTAIEventHandler@@@@UAEXXZ
template void TArray<TAIEventHandler>::OnHeapReset();
// FUNCTION: SHH 0x105f7f30 ??0?$TArray@UTAITriggerBase@@@@QAE@XZ
template TArray<TAITriggerBase>::TArray();
// FUNCTION: SHH 0x105f7fb0 ??1?$TArray@UTAITriggerBase@@@@UAE@XZ
template TArray<TAITriggerBase>::~TArray();
// FUNCTION: SHH 0x105f80e0 ?OnHeapSwitch@?$TArray@UTAITriggerBase@@@@UAEXXZ
template void TArray<TAITriggerBase>::OnHeapSwitch();
// FUNCTION: SHH 0x105f8120 ?OnHeapReset@?$TArray@UTAITriggerBase@@@@UAEXXZ
template void TArray<TAITriggerBase>::OnHeapReset();
// FUNCTION: SHH 0x105f8220 ??0?$TArray@UTAIConditionProps@@@@QAE@XZ
template TArray<TAIConditionProps>::TArray();
// FUNCTION: SHH 0x105f82a0 ?OnHeapSwitch@?$TArray@UTAIConditionProps@@@@UAEXXZ
template void TArray<TAIConditionProps>::OnHeapSwitch();
// FUNCTION: SHH 0x105f82e0 ?OnHeapReset@?$TArray@UTAIConditionProps@@@@UAEXXZ
template void TArray<TAIConditionProps>::OnHeapReset();
// FUNCTION: SHH 0x105f84a0 ??1?$TArray@UTAIConditionProps@@@@UAE@XZ
template TArray<TAIConditionProps>::~TArray();
// FUNCTION: SHH 0x105f85d0 ?At@?$TArray@UTEventConfidenceEffect@@@@QBEABUTEventConfidenceEffect@@H@Z
template TEventConfidenceEffect const& TArray<TEventConfidenceEffect>::At(int)const ;
// FUNCTION: SHH 0x105f86c0 ?At@?$TArray@UTAIEventHandler@@@@QAEAAUTAIEventHandler@@H@Z
template TAIEventHandler& TArray<TAIEventHandler>::At(int);
// FUNCTION: SHH 0x105f87b0 ??$Destroy@PAUTAIEventHandler@@@opt@@YAXPAUTAIEventHandler@@0@Z
template void opt::Destroy<TAIEventHandler*>(TAIEventHandler*, TAIEventHandler*);
// FUNCTION: SHH 0x105f8860 ?At@?$TArray@UTAITriggerBase@@@@QAEAAUTAITriggerBase@@H@Z
template TAITriggerBase& TArray<TAITriggerBase>::At(int);
// FUNCTION: SHH 0x105f8950 ?At@?$TArray@UTAIConditionProps@@@@QAEAAUTAIConditionProps@@H@Z
template TAIConditionProps& TArray<TAIConditionProps>::At(int);
// FUNCTION: SHH 0x105f9640 ?GetTypeInfo@?$TProperty_GroupList@UTAIEventHandler@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAIEventHandler>::GetTypeInfo()const ;
// FUNCTION: SHH 0x105f9670 ?IsTypeOf@?$TProperty_GroupList@UTAIEventHandler@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TAIEventHandler>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x105f96f0 ?GetParentTypeInfo@?$TProperty_GroupList@UTAIEventHandler@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAIEventHandler>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x105f9720 ?GetTypeName@?$TProperty_GroupList@UTAIEventHandler@@@@UAEPBDXZ
template char const* TProperty_GroupList<TAIEventHandler>::GetTypeName();
// FUNCTION: SHH 0x105f9740 ?NewProperty@?$TProperty_GroupList@UTAIEventHandler@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TAIEventHandler>::NewProperty()const ;
// FUNCTION: SHH 0x105f9820 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAIEventHandler@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TAIEventHandler>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x105f9850 ?GetValue@?$TProperty_GroupList@UTAIEventHandler@@@@UBEPAUTAIEventHandler@@QAXF@Z
template TAIEventHandler* TProperty_GroupList<TAIEventHandler>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x105f98f0 ?SetValue@?$TProperty_GroupList@UTAIEventHandler@@@@UAEXPAXABQAUTAIEventHandler@@F@Z
template void TProperty_GroupList<TAIEventHandler>::SetValue(void*, TAIEventHandler* const&, short);
// FUNCTION: SHH 0x105f9a20 ?SerializeList@?$TProperty_GroupList@UTAIEventHandler@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TAIEventHandler>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x105f9b90 ?SerializeItem@?$TProperty_GroupList@UTAIEventHandler@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TAIEventHandler>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105f9bf0 ?ConstrainItem@?$TProperty_GroupList@UTAIEventHandler@@@@MAEXPAXF@Z
template void TProperty_GroupList<TAIEventHandler>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x105f9c30 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::NewProperty()const ;
// FUNCTION: SHH 0x105f9ce0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x105f9de0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x105f9e20 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x105f9e60 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x105f9ec0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105f9f40 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::Constrain(void*, short);
// FUNCTION: SHH 0x105f9ff0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAIEventHandler@@@@QAX@Z
template TArray<TAIEventHandler>& TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::GetList(void* const)const ;
// FUNCTION: SHH 0x105fa050 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAIEventHandler@@QAXF@Z
template TAIEventHandler& TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x105fa110 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIEventHandler@@@@UTAIEventHandler@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TAIEventHandler>, TAIEventHandler, TProperty_GroupInterface, TAIEventHandler*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x105fa190 ?GetTypeInfo@?$TProperty_GroupList@UTAIConditionProps@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAIConditionProps>::GetTypeInfo()const ;
// FUNCTION: SHH 0x105fa1c0 ?IsTypeOf@?$TProperty_GroupList@UTAIConditionProps@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TAIConditionProps>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x105fa240 ?GetParentTypeInfo@?$TProperty_GroupList@UTAIConditionProps@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAIConditionProps>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x105fa270 ?GetTypeName@?$TProperty_GroupList@UTAIConditionProps@@@@UAEPBDXZ
template char const* TProperty_GroupList<TAIConditionProps>::GetTypeName();
// FUNCTION: SHH 0x105fa290 ?NewProperty@?$TProperty_GroupList@UTAIConditionProps@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TAIConditionProps>::NewProperty()const ;
// FUNCTION: SHH 0x105fa370 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAIConditionProps@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TAIConditionProps>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x105fa3a0 ?GetValue@?$TProperty_GroupList@UTAIConditionProps@@@@UBEPAUTAIConditionProps@@QAXF@Z
template TAIConditionProps* TProperty_GroupList<TAIConditionProps>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x105fa440 ?SetValue@?$TProperty_GroupList@UTAIConditionProps@@@@UAEXPAXABQAUTAIConditionProps@@F@Z
template void TProperty_GroupList<TAIConditionProps>::SetValue(void*, TAIConditionProps* const&, short);
// FUNCTION: SHH 0x105fa570 ?SerializeList@?$TProperty_GroupList@UTAIConditionProps@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TAIConditionProps>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x105fa6c0 ?SerializeItem@?$TProperty_GroupList@UTAIConditionProps@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TAIConditionProps>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105fa720 ?ConstrainItem@?$TProperty_GroupList@UTAIConditionProps@@@@MAEXPAXF@Z
template void TProperty_GroupList<TAIConditionProps>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x105fa760 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::NewProperty()const ;
// FUNCTION: SHH 0x105fa810 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x105fa8f0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x105fa930 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x105fa970 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x105fa9d0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105faa50 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::Constrain(void*, short);
// FUNCTION: SHH 0x105fab00 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAIConditionProps@@@@QAX@Z
template TArray<TAIConditionProps>& TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::GetList(void* const)const ;
// FUNCTION: SHH 0x105fab60 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAIConditionProps@@QAXF@Z
template TAIConditionProps& TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x105fac20 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionProps@@@@UTAIConditionProps@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TAIConditionProps>, TAIConditionProps, TProperty_GroupInterface, TAIConditionProps*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x105faca0 ?GetTypeInfo@?$TProperty_GroupList@UTAITriggerBase@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAITriggerBase>::GetTypeInfo()const ;
// FUNCTION: SHH 0x105facd0 ?IsTypeOf@?$TProperty_GroupList@UTAITriggerBase@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TAITriggerBase>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x105fad50 ?GetParentTypeInfo@?$TProperty_GroupList@UTAITriggerBase@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAITriggerBase>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x105fad80 ?GetTypeName@?$TProperty_GroupList@UTAITriggerBase@@@@UAEPBDXZ
template char const* TProperty_GroupList<TAITriggerBase>::GetTypeName();
// FUNCTION: SHH 0x105fada0 ?NewProperty@?$TProperty_GroupList@UTAITriggerBase@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TAITriggerBase>::NewProperty()const ;
// FUNCTION: SHH 0x105fae80 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAITriggerBase@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TAITriggerBase>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x105faeb0 ?GetValue@?$TProperty_GroupList@UTAITriggerBase@@@@UBEPAUTAITriggerBase@@QAXF@Z
template TAITriggerBase* TProperty_GroupList<TAITriggerBase>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x105faf50 ?SetValue@?$TProperty_GroupList@UTAITriggerBase@@@@UAEXPAXABQAUTAITriggerBase@@F@Z
template void TProperty_GroupList<TAITriggerBase>::SetValue(void*, TAITriggerBase* const&, short);
// FUNCTION: SHH 0x105fb0c0 ?SerializeList@?$TProperty_GroupList@UTAITriggerBase@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TAITriggerBase>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x105fb220 ?SerializeItem@?$TProperty_GroupList@UTAITriggerBase@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TAITriggerBase>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105fb280 ?ConstrainItem@?$TProperty_GroupList@UTAITriggerBase@@@@MAEXPAXF@Z
template void TProperty_GroupList<TAITriggerBase>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x105fb2c0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::NewProperty()const ;
// FUNCTION: SHH 0x105fb370 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x105fb460 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x105fb4a0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x105fb4e0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x105fb540 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105fb5c0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::Constrain(void*, short);
// FUNCTION: SHH 0x105fb670 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAITriggerBase@@@@QAX@Z
template TArray<TAITriggerBase>& TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::GetList(void* const)const ;
// FUNCTION: SHH 0x105fb6d0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAITriggerBase@@QAXF@Z
template TAITriggerBase& TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x105fb790 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAITriggerBase@@@@UTAITriggerBase@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TAITriggerBase>, TAITriggerBase, TProperty_GroupInterface, TAITriggerBase*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x105fb9f0 ?SetLength@?$TArray@UTAIEventHandler@@@@QAEXHABUTAIEventHandler@@@Z
template void TArray<TAIEventHandler>::SetLength(int, TAIEventHandler const&);
// FUNCTION: SHH 0x105fbb30 ?Add@?$TArray@UTAIEventHandler@@@@QAEHABUTAIEventHandler@@@Z
template int TArray<TAIEventHandler>::Add(TAIEventHandler const&);
// FUNCTION: SHH 0x105fbd70 ?Remove@?$TArray@UTAIEventHandler@@@@QAE_NH@Z
template bool TArray<TAIEventHandler>::Remove(int);
// FUNCTION: SHH 0x105fbde0 ??4?$TArray@UTAITriggerBase@@@@QAEAAU0@ABU0@@Z
template TArray<TAITriggerBase>& TArray<TAITriggerBase>::operator=(TArray<TAITriggerBase> const&);
// FUNCTION: SHH 0x105fbec0 ?SetLength@?$TArray@UTAITriggerBase@@@@QAEXHABUTAITriggerBase@@@Z
template void TArray<TAITriggerBase>::SetLength(int, TAITriggerBase const&);
// FUNCTION: SHH 0x105fc030 ?Add@?$TArray@UTAITriggerBase@@@@QAEHABUTAITriggerBase@@@Z
template int TArray<TAITriggerBase>::Add(TAITriggerBase const&);
// FUNCTION: SHH 0x105fc2c0 ?Remove@?$TArray@UTAITriggerBase@@@@QAE_NH@Z
template bool TArray<TAITriggerBase>::Remove(int);
// FUNCTION: SHH 0x105fc330 ??4?$TArray@UTAIConditionProps@@@@QAEAAU0@ABU0@@Z
template TArray<TAIConditionProps>& TArray<TAIConditionProps>::operator=(TArray<TAIConditionProps> const&);
// FUNCTION: SHH 0x105fc410 ?SetLength@?$TArray@UTAIConditionProps@@@@QAEXHABUTAIConditionProps@@@Z
template void TArray<TAIConditionProps>::SetLength(int, TAIConditionProps const&);
// FUNCTION: SHH 0x105fc550 ?Add@?$TArray@UTAIConditionProps@@@@QAEHABUTAIConditionProps@@@Z
template int TArray<TAIConditionProps>::Add(TAIConditionProps const&);
// FUNCTION: SHH 0x105fc760 ?Remove@?$TArray@UTAIConditionProps@@@@QAE_NH@Z
template bool TArray<TAIConditionProps>::Remove(int);
// FUNCTION: SHH 0x105fc7d0 ??$rtti_cast@U?$TProperty_GroupList@UTAIEventHandler@@@@@@YAPAU?$TProperty_GroupList@UTAIEventHandler@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TAIEventHandler>* rtti_cast<TProperty_GroupList<TAIEventHandler> >(TRTTI*);
// FUNCTION: SHH 0x105fc840 ??$rtti_cast@U?$TProperty_GroupList@UTAIConditionProps@@@@@@YAPAU?$TProperty_GroupList@UTAIConditionProps@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TAIConditionProps>* rtti_cast<TProperty_GroupList<TAIConditionProps> >(TRTTI*);
// FUNCTION: SHH 0x105fc8b0 ??$rtti_cast@U?$TProperty_GroupList@UTAITriggerBase@@@@@@YAPAU?$TProperty_GroupList@UTAITriggerBase@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TAITriggerBase>* rtti_cast<TProperty_GroupList<TAITriggerBase> >(TRTTI*);
// FUNCTION: SHH 0x105fc9d0 ?Erase@?$TArray@UTAIEventHandler@@@@QAEXPAUTAIEventHandler@@0@Z
template void TArray<TAIEventHandler>::Erase(TAIEventHandler*, TAIEventHandler*);
// FUNCTION: SHH 0x105fcac0 ?Expand@?$TArray@UTAIEventHandler@@@@AAEXH@Z
template void TArray<TAIEventHandler>::Expand(int);
// FUNCTION: SHH 0x105fcb60 ?MoveToNewBuffer@?$TArray@UTAIEventHandler@@@@AAEXXZ
template void TArray<TAIEventHandler>::MoveToNewBuffer();
// FUNCTION: SHH 0x105fcbe0 ??0?$TArray@UTAITriggerBase@@@@QAE@ABU0@@Z
template TArray<TAITriggerBase>::TArray(TArray<TAITriggerBase> const&);
// FUNCTION: SHH 0x105fccb0 ?Reset@?$TArray@UTAITriggerBase@@@@QAEXXZ
template void TArray<TAITriggerBase>::Reset();
// FUNCTION: SHH 0x105fcda0 ?Add@?$TArray@UTAITriggerBase@@@@QAEXABU1@@Z
template void TArray<TAITriggerBase>::Add(TArray<TAITriggerBase> const&);
// FUNCTION: SHH 0x105fce30 ?Erase@?$TArray@UTAITriggerBase@@@@QAEXPAUTAITriggerBase@@0@Z
template void TArray<TAITriggerBase>::Erase(TAITriggerBase*, TAITriggerBase*);
// FUNCTION: SHH 0x105fcfa0 ?Expand@?$TArray@UTAITriggerBase@@@@AAEXH@Z
template void TArray<TAITriggerBase>::Expand(int);
// FUNCTION: SHH 0x105fd040 ?MoveToNewBuffer@?$TArray@UTAITriggerBase@@@@AAEXXZ
template void TArray<TAITriggerBase>::MoveToNewBuffer();
// FUNCTION: SHH 0x105fd100 ??0?$TArray@UTAIConditionProps@@@@QAE@ABU0@@Z
template TArray<TAIConditionProps>::TArray(TArray<TAIConditionProps> const&);
// FUNCTION: SHH 0x105fd1d0 ?Reset@?$TArray@UTAIConditionProps@@@@QAEXXZ
template void TArray<TAIConditionProps>::Reset();
// FUNCTION: SHH 0x105fd2c0 ?Add@?$TArray@UTAIConditionProps@@@@QAEXABU1@@Z
template void TArray<TAIConditionProps>::Add(TArray<TAIConditionProps> const&);
// FUNCTION: SHH 0x105fd350 ?Erase@?$TArray@UTAIConditionProps@@@@QAEXPAUTAIConditionProps@@0@Z
template void TArray<TAIConditionProps>::Erase(TAIConditionProps*, TAIConditionProps*);
// FUNCTION: SHH 0x105fd490 ?Expand@?$TArray@UTAIConditionProps@@@@AAEXH@Z
template void TArray<TAIConditionProps>::Expand(int);
// FUNCTION: SHH 0x105fd530 ?MoveToNewBuffer@?$TArray@UTAIConditionProps@@@@AAEXXZ
template void TArray<TAIConditionProps>::MoveToNewBuffer();
// FUNCTION: SHH 0x105fd5b0 ?SetAllocLength@?$TArray@UTAIEventHandler@@@@QAEXH@Z
template void TArray<TAIEventHandler>::SetAllocLength(int);
// FUNCTION: SHH 0x105fd720 ?Allocate@?$TArray@UTAIEventHandler@@@@CAPAUTAIEventHandler@@H@Z
template TAIEventHandler* TArray<TAIEventHandler>::Allocate(int);
// FUNCTION: SHH 0x105fd830 ?SetAllocLength@?$TArray@UTAITriggerBase@@@@QAEXH@Z
template void TArray<TAITriggerBase>::SetAllocLength(int);
// FUNCTION: SHH 0x105fd9d0 ?Allocate@?$TArray@UTAITriggerBase@@@@CAPAUTAITriggerBase@@H@Z
template TAITriggerBase* TArray<TAITriggerBase>::Allocate(int);
// FUNCTION: SHH 0x105fda20 ??$Add@PBUTAITriggerBase@@@?$TArray@UTAITriggerBase@@@@QAEXPBUTAITriggerBase@@0@Z
template void TArray<TAITriggerBase>::Add<TAITriggerBase const*>(TAITriggerBase const*, TAITriggerBase const*);
// FUNCTION: SHH 0x105fda60 ?SetAllocLength@?$TArray@UTAIConditionProps@@@@QAEXH@Z
template void TArray<TAIConditionProps>::SetAllocLength(int);
// FUNCTION: SHH 0x105fdbc0 ?Allocate@?$TArray@UTAIConditionProps@@@@CAPAUTAIConditionProps@@H@Z
template TAIConditionProps* TArray<TAIConditionProps>::Allocate(int);
// FUNCTION: SHH 0x105fdc10 ??$Add@PBUTAIConditionProps@@@?$TArray@UTAIConditionProps@@@@QAEXPBUTAIConditionProps@@0@Z
template void TArray<TAIConditionProps>::Add<TAIConditionProps const*>(TAIConditionProps const*, TAIConditionProps const*);

// FUNCTION: SHH 0x105fd770 ??$UninitializedCopy@PAUTAIEventHandler@@PAU1@@opt@@YAXPAUTAIEventHandler@@00@Z
// FUNCTION: SHH 0x105fdc50 ??$UninitializedCopy@PAUTAIConditionProps@@PAU1@@opt@@YAXPAUTAIConditionProps@@00@Z
// FUNCTION: SHH 0x105fdd00 ??$Move@PAUTAITriggerBase@@PAU1@@opt@@YAXPAUTAITriggerBase@@00@Z
// FUNCTION: SHH 0x105fdd80 ??$Move@PAUTAIConditionProps@@PAU1@@opt@@YAXPAUTAIConditionProps@@00@Z
// FUNCTION: SHH 0x105fde40 ??$MoveOpt@PAUTAIEventHandler@@PAU1@@detail@opt@@YAXPAUTAIEventHandler@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x105fdf30 ??$placement_new@UTAITriggerBase@@U1@@@YAPAUTAITriggerBase@@PAXABU0@@Z
