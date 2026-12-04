#include "IAmbushHint.h"
#include "GObjects/GOTypes.h"
#include "GObjects/InstanceManager.h"
#include "StdDynArray.hpp"
#include "GObjects/AI.h"
#include "GObjects/TInstRenderData.h"
#include "GObjects/GO.h"
#include "GObjects/ICharacter.h"
#include "AIBrain.h"















INSTANCE_IMPLEMENT(IAmbushHint, ICoverHint) // FUNCTION: SHH 0x106bba10 // FUNCTION: SHH 0x106bba20 // FUNCTION: SHH 0x106bba30 // FUNCTION: SHH 0x106bba40 // FUNCTION: SHH 0x106bba50
INSTANCE_IMPLEMENT(IAmbushBound, IInfoBound) // FUNCTION: SHH 0x106bba90 // FUNCTION: SHH 0x106bbaa0 // FUNCTION: SHH 0x106bbab0 // FUNCTION: SHH 0x106bbac0 // FUNCTION: SHH 0x106bbad0







IAmbushBound::IAmbushBound() // FUNCTION: SHH 0x106bbb10
{
	m_eAmbushEventOnBoundEntry = AMBUSHEVENT_Attack;
}

void IAmbushBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x106bbb80
{
	Parent::Event_Touch(params);

	for (unsigned int i = 0; i < static_cast<unsigned int>(m_dAmbushHints.Length()); i++)
	{
		IAmbushHint* pHint = rtti_cast<IAmbushHint>(m_dAmbushHints[i].GetPtr());
		if (pHint)
			pHint->NotifyBoundEntered(params.m_pObject, static_cast<EAIAmbushEventType>(m_eAmbushEventOnBoundEntry));
	}
}


void IAmbushBound::Prop_Serialize() // FUNCTION: SHH 0x106bbc20
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddInstPtrList("Ambush Hints", m_dAmbushHints, 256, 0)->SetHelpText("The ambush hints to notify upon bound entry.");
}

void IAmbushBound::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // FUNCTION: SHH 0x106bbc70
{
}







void IAmbushBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x106bbc80
{
	for (unsigned int i = 0; i < static_cast<unsigned int>(m_dAmbushHints.Length()); i++)
	{
		dList.Add(new TInstRenderDataLink(this, m_dAmbushHints[i], TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}

	Parent::SlayEd_QueryDrawInfo(dList);
}





const char* IAmbushBound::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106bbe20
{
	return "Cover";
}






IAmbushHint::IAmbushHint() // FUNCTION: SHH 0x106bbe30
{
	m_bNotYetTriggered = true;
	m_eHintType = HINTTYPE_AmbushPoint;
	m_eUrgency = MOVEURGENCY_Run;
	m_fOffset = 12.0f;
	m_bObeyFacing = true;
}
IAmbushHint::~IAmbushHint() // FUNCTION: SHH 0x106bbe90
{
}


void IAmbushHint::Prop_Serialize() // FUNCTION: SHH 0x106bbeb0
{
	Parent::Prop_Serialize();
}

void IAmbushHint::NotifyBoundEntered(IObject* pObject, EAIAmbushEventType eEvent) // FUNCTION: SHH 0x106bbed0
{
	if (m_dCharactersUsingNode.Length() > 0)
	{
		for (unsigned int i = 0; i < static_cast<unsigned int>(m_dCharactersUsingNode.Length()); i++)
		{
			ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_dCharactersUsingNode[i], false));
			if (!pCharacter)
				continue;

			TAI* pAI = pCharacter->GetAI();
			if (pAI && TAITools::ShouldAttack(pAI, pObject->GetID(), true))
			{


				TAIWMFact factQuery;
				factQuery.SetFactType(FACT_Task, 1.0f);
				factQuery.SetTaskType(TASK_Ambush, 1.0f);
				factQuery.SetAmbushEventType(eEvent, 1.0f);



				TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
				if (!pFact)
				{
					pFact = pAI->GetWorkingMemory()->CreateWMFact(FACT_Task);
					pFact->SetTaskType(TASK_Ambush, 1.0f);
					pFact->SetAmbushEventType(eEvent, 1.0f);
					pFact->SetTargetObject(pObject->GetID(), 1.0f);



					m_bNotYetTriggered = false;
					pAI->GetBrain()->Set_InvalidateTarget(true);
					pAI->GetBrain()->Set_SelectAction(true);
				}
			}
		}
	}
}




bool IAmbushHint::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x106bc140
{
	bool bIsValid = Parent::IsTacticallyValid(pAI, pRequest, pResponse, TACTICS_Standard);
	if (!bIsValid)
		return false;

	return true;
}



void IAmbushHint::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106bc180
{
	Parent::HandleDeparture(pAI);


	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTaskType(TASK_Ambush, 1.0f);
	pAI->GetWorkingMemory()->ClearWMFact(factQuery);
}


const char* IAmbushHint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106bc230
{
	return "Cover";
}

// FUNCTION: SHH 0x106bc580 ??_GIAmbushBound@@UAEPAXI@Z
// FUNCTION: SHH 0x106bc610 ??1IInfoBound@@UAE@XZ
// STUB: SHH 0x106bc630 ?GetAllowsStanding@ICoverHint@@UAE_NXZ // The inherited cover flag accessor uses a different comparison sequence.
// FUNCTION: SHH 0x106bc660 ?GetAllowAsFlank@ICoverHint@@UAE_NXZ
// FUNCTION: SHH 0x106bc750 ?IsTypeOf@ICoverHint@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106bc850 ??_GIAmbushHint@@UAEPAXI@Z

// FUNCTION: SHH 0x106bc890 ??0?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@QAE@XZ
template TArray<IInstancePtr<IAmbushHint> >::TArray();
// FUNCTION: SHH 0x106bc910 ??1?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAE@XZ
template TArray<IInstancePtr<IAmbushHint> >::~TArray();
// FUNCTION: SHH 0x106bca40 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAmbushHint> >::OnHeapSwitch();
// FUNCTION: SHH 0x106bca80 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAmbushHint> >::OnHeapReset();
// FUNCTION: SHH 0x106bcc80 ?At@?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@QAEAAU?$IInstancePtr@UIAmbushHint@@@@H@Z
template IInstancePtr<IAmbushHint>& TArray<IInstancePtr<IAmbushHint> >::At(int);
// FUNCTION: SHH 0x106bcc40 ??_E?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106bcb80 ??$Prop_AddInstPtrList@UIAmbushHint@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIAmbushHint@@@@@@FG@Z
// FUNCTION: SHH 0x106bcd70 ??$rtti_cast@UIAmbushHint@@@@YAPAUIAmbushHint@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x106bcde0 ?CreateInstance@?$TScriptDefTemplate@UIAmbushHint@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106bcf60 ?GetTypeInfo@?$TScriptDefTemplate@UIAmbushHint@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106bcf90 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAmbushHint@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106bd130 ??_G?$TScriptDefTemplate@UIAmbushHint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106bd180 ?CreateInstance@?$TScriptDefTemplate@UIAmbushBound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106bd300 ?GetTypeInfo@?$TScriptDefTemplate@UIAmbushBound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106bd330 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAmbushBound@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106bd4d0 ??_E?$TScriptDefTemplate@UIAmbushBound@@@@UAEPAXI@Z
