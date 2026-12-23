#include "AISensorInfoBounds.h"
#include "AIWorldState.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "AIAttributes.h"
#include "GObjects/GO.h"
#include "GObjects/IInfoBound.h"
#include "AIWorkingMemory.h"
#include "AIDatabase.h"
























// Remembers the info bounds near the AI, either of the type named in the sensor's settings or, without a name,
// of any type. Bounds that are already known are left alone, and none are forgotten here. Always returns true.
bool TAISensorInfoBounds::UpdateSensor() // FUNCTION: SHH 0x10690fb0
{
	static TArray<IObject*> dInfoBounds;
	dInfoBounds.Reserve(8);
	dInfoBounds.Clear();

	TProximity senseProximity(m_pAI->GetPosition(), m_pAI->GetAttributes()->Get_HintSenseDistance_Other());
	TGO::List_GetNearObject(dInfoBounds, senseProximity, IInfoBound::GetClassScriptDef(), true, (unsigned int)-1, false);





	TAIWMFact* pNewFact = 0;
	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Hint, 1.0f);
	factQuery.SetHintType(m_pSensorRecord->eHintType, 1.0f);

	for (unsigned int iBound = 0; iBound < dInfoBounds.Length(); ++iBound)
	{
		IInfoBound* pInfoBound = static_cast<IInfoBound*>(dInfoBounds.At(iBound));




		if (m_pSensorRecord->infoBoundType.IsEmpty() || StrICmp(g_dInfoBoundDesc[pInfoBound->GetType()], m_pSensorRecord->infoBoundType.GetBufPtr()) == 0)
		{
			factQuery.SetTargetObject(pInfoBound->GetID(), 1.0f);
			if (!m_pAI->GetWorkingMemory()->FindWMFact(factQuery))
			{
				pNewFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Hint);
				if (pNewFact)
				{
					pNewFact->SetHintType(m_pSensorRecord->eHintType, 1.0f);
					pNewFact->SetTargetObject(pInfoBound->GetID(), 1.0f);

					const TVector& vPos = pInfoBound->Mtx_GetPosition();
					pNewFact->SetPos(vPos, 1.0f);
				}
			}
		}
	}

	return true;
}
