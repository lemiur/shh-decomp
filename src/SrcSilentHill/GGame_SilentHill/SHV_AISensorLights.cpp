// include: c:\slayer\pc\srccore\gcore
// include: c:\slayer\PC
#include "Slayer\standard\StdMap.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_AISensorLights.h"
#include "AI.h"
#include "AIAttributes.h"
#include "AIBrain.h"
#include "AIDatabase.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "GO.h"
#include "ICharacter.h"
#include "IDynamicLight.h"
#include "SHV_AIEnumValues.h"
#include "SHV_IAlex.h"
#include "StdDynArray.hpp"
#include "StdMathPlane.h"





















// Starts with all times at 0. InitSensor() reads the intervals from the AI database.
TAISensorLights::TAISensorLights() // FUNCTION: SHH 0x10dfa700
{
	m_fLastUpdateTime = 0.0f;
	m_fTimeFlashlightOff = 0.0f; m_fFlashlightKnowledgeDecayTime = 0.0f; m_fAllLightsInterval = 0.0f;
}
TAISensorLights::~TAISensorLights() // FUNCTION: SHH 0x10dfa760
{

}









// Reads how often the AI looks for lights, and how long it remembers the player's flashlight once it is off.
void TAISensorLights::InitSensor(EAISensorType eSensorType, TAI* pAI) // FUNCTION: SHH 0x10dfa780
{
	Parent::InitSensor(eSensorType, pAI);

	TAIDB_SensorRecord* pSensorDB = TAIDatabaseMgr::GetInstance()->GetSensorRecord(eSensorType);
	if (pSensorDB)
	{


		const TXMLCustomField* pField = pSensorDB->GetCustomField(TIDStringLiteral("AllLightsInterval"));
		if (pField)
			m_fAllLightsInterval = pField->GetAsFloat();


		const TXMLCustomField* pFieldDecayTime = pSensorDB->GetCustomField(TIDStringLiteral("FlashlightDecayTime"));
		if (pFieldDecayTime)
			m_fFlashlightKnowledgeDecayTime = pFieldDecayTime->GetAsFloat();
	}
}







// Makes the AI notice the player's flashlight while it is on and in view, and forget it some time after it was
// turned off. At a set interval, also looks for other lights nearby. Does nothing unless the player is Alex.
bool TAISensorLights::UpdateSensor() // FUNCTION: SHH 0x10dfa930
{



	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	if (!pAlex)
		return false;

	TAIWMFact factLightQuery;
	factLightQuery.SetFactType(FACT_Disturbance, 1.0f);
	factLightQuery.SetKnowledgeType(static_cast<EAIMemoryFactKnowledge>(KNOWLEDGE_FlashLight), 1.0f);
	factLightQuery.SetTargetObject(pAlex->GetID(), 1.0f);

	TVector vMyEyePos = TGO::GetEyeLocation(m_pAI->GetCharacter());

	if (pAlex && pAlex->m_LightFlashlight.m_bOn)
	{



		TVector vAlexEyePos = TGO::GetEyeLocation(pAlex);
		if (TAITools::TargetVisibleFrom(m_pAI, &vMyEyePos, &vAlexEyePos, 0, 0))
		{

			TAIWMFact* pLightFact = m_pAI->GetWorkingMemory()->FindWMFact(factLightQuery);
			if (!pLightFact)
			{
				pLightFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Disturbance);
			}
			if (pLightFact)
			{
				pLightFact->SetKnowledgeType(static_cast<EAIMemoryFactKnowledge>(KNOWLEDGE_FlashLight), 1.0f);
				pLightFact->SetTargetObject(pAlex->GetID(), 1.0f);
				pLightFact->SetPos(pAlex->Mtx_GetPosition(), 1.0f);
				pLightFact->SetUpdateTime(TAITools::GetElapsedTime());


				pLightFact->SetStimulus(STIMTYPE_INVALID, -1, 1.0f);

				pLightFact->SetRadius(48.0f, 1.0f);

				if (m_pAI->GetBrain()->Get_TargetObject() != pAlex->GetID())
				{



					m_pAI->GetBrain()->Set_Awareness(AWARE_Alert);



					m_pAI->GetBrain()->Set_InvalidateTarget(true);
				}
			}
		}


		m_fTimeFlashlightOff = 0.0f;
	}
	else
	{
		m_fTimeFlashlightOff += TAITools::GetLastDelta();
		if (m_fTimeFlashlightOff > m_fFlashlightKnowledgeDecayTime)
		{
			m_pAI->GetWorkingMemory()->ClearWMFact(factLightQuery);
		}
	}





	if (m_fLastUpdateTime + m_fAllLightsInterval < TAITools::GetElapsedTime())
	{
		m_fLastUpdateTime = TAITools::GetElapsedTime();



		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Disturbance, 1.0f);
		factQuery.SetKnowledgeType(static_cast<EAIMemoryFactKnowledge>(KNOWLEDGE_EnvironmentalLight), 1.0f);
		m_pAI->GetWorkingMemory()->ClearWMFacts(factQuery);




		float fLightSenseDist = m_pAI->GetAttributes()->Get_SightRadius();

		TAIDB_AttributeSetRecord* pAttribsDB = TAIDatabaseMgr::GetInstance()->GetAttributeSetRecord(m_pAI->GetAttributes()->Get_AttributeSetID());
		if (pAttribsDB)
		{
			const TXMLCustomField* pField = pAttribsDB->GetCustomField(TIDStringLiteral("LightSenseDistance"));
			if (pField)
			{
				fLightSenseDist = pField->GetAsFloat();
			}
		}





		TArray<IObject*> dListTemp;
		dListTemp.Reserve(8);

		TProximity sightProximity(m_pAI->GetPosition(), fLightSenseDist);
		TGO::List_GetNearObject(dListTemp, sightProximity, IDynamicLight::GetClassScriptDef(), true, 0xFFFFFFFF, false);

		FilterLights(dListTemp);



		CreateLightMemoryFacts(dListTemp);

		dListTemp.Reset();
	}


	return true;
}








// Removes lights that are switched off and lights that the AI can't see from the list.
void TAISensorLights::FilterLights(TArray<IObject *>& dList) // FUNCTION: SHH 0x10dfaf70
{
	TVector vMyEyePos = TGO::GetEyeLocation(m_pAI->GetCharacter());

	IObject** it = dList.Begin();
	for (; it != dList.End(); ++it)
	{
		IDynamicLight* pLight = static_cast<IDynamicLight*>(*it);
		if (pLight)
		{
			if ((pLight->managerFlags & MANAGERFLAG_UNK8) == 0)
			{
				dList.Erase(it--);

			}
			else
			{


				const TVector& vLightPos = pLight->Mtx_GetPosition();
				if (!TAITools::TargetVisibleFrom(m_pAI, &vMyEyePos, &vLightPos, 0, 0))
				{
					dList.Erase(it--);

				}
			}
		}
	}
}







// Stores each light as a disturbance in the AI's memory, less certain the farther away it is. Each one makes
// the AI alert and lets it choose a new target.
void TAISensorLights::CreateLightMemoryFacts(const TArray<IObject *>& dList) // FUNCTION: SHH 0x10dfb090
{
	IDynamicLight* pLight = 0;
	float fMaxDistSq = 0.0f;
	float fDistSq = 0.0f;



	IObject* const* it = dList.Begin();
	for (; it != dList.End(); ++it)
	{
		pLight = static_cast<IDynamicLight*>(*it);
		fDistSq = (pLight->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();
		if (fDistSq > fMaxDistSq)
		{
			fMaxDistSq = fDistSq;
		}
	}



	for (it = dList.Begin(); it != dList.End(); ++it)
	{
		pLight = static_cast<IDynamicLight*>(*it);
		fDistSq = (pLight->Mtx_GetPosition() - m_pAI->GetPosition()).LengthSquared();

		TAIWMFact* pLightFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Disturbance);
		if (pLightFact)
		{
			pLightFact->SetKnowledgeType(static_cast<EAIMemoryFactKnowledge>(KNOWLEDGE_EnvironmentalLight), 1.0f);
			pLightFact->SetTargetObject(pLight->GetID(), 1.0f);

			TVector vLightNavPos(pLight->Mtx_GetPosition());
			TVector vDeltaToLight = vLightNavPos - m_pAI->GetPosition();
			TVector vVertComponent = vDeltaToLight * TVector(m_pAI->GetOrientationPlane().n);
			if (vVertComponent.LengthSquared() < 180.0 * 180.0)
			{
				m_pAI->GetOrientationPlane().ProjectPoint(vLightNavPos);
			}

			pLightFact->SetPos(vLightNavPos, (fMaxDistSq - fDistSq) / fMaxDistSq);


			pLightFact->SetUpdateTime(TAITools::GetElapsedTime());
			pLightFact->SetStimulus(STIMTYPE_INVALID, -1, 1.0f);


			m_pAI->GetBrain()->Set_Awareness(AWARE_Alert);




			m_pAI->GetBrain()->Set_InvalidateTarget(true);
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dfb770 ??_ETAISensorLights@@UAEPAXI@Z
