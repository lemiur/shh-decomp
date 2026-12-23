#include "AISensorTargetInContainmentRegion.h"
#include "AIWorldState.h"
#include "AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "IContainmentRegion.h"
#include "ICharacter.h"
#include "StdRtti.h"
#include "AIWorkingMemory.h"
#include "IAIHint.h"
#include "GObjects/GO.h"






















// Has nothing to set up; the state is kept in the AI's brain.
TAISensorTargetInContainmentRegion::TAISensorTargetInContainmentRegion() // FUNCTION: SHH 0x10695210
{

}
// Has nothing to release beyond the members.
TAISensorTargetInContainmentRegion::~TAISensorTargetInContainmentRegion() // FUNCTION: SHH 0x10695230
{

}









// Does nothing: there is no containment data to load.
void TAISensorTargetInContainmentRegion::Load() // FUNCTION: SHH 0x10695250
{

}
// Does nothing: there is no containment data to save.
void TAISensorTargetInContainmentRegion::Save() // FUNCTION: SHH 0x10695260
{

}








// Checks whether the target and the AI itself are inside the AI's containment region. Never reports an
// expensive update, because both checks return false.
bool TAISensorTargetInContainmentRegion::UpdateSensor() // FUNCTION: SHH 0x10695270
{


	if (!Parent::UpdateSensor())
	{
		return false;
	}


	bool bExpensive = UpdateTarget();


	bExpensive = bExpensive || UpdateContainment();

	return bExpensive;
}








// Stores in the brain whether the target is inside the containment region, and makes the AI choose a new action
// when that changes. Without a target or a region it counts as inside. Always returns false.
bool TAISensorTargetInContainmentRegion::UpdateTarget() // FUNCTION: SHH 0x106952d0
{
	IContainmentRegion* pRegion = m_pAI->GetBrain()->Get_ContainmentRegion();
	if (!m_pAI->GetBrain()->Get_TargetObject() || !m_pAI->GetBrain()->Get_ContainmentRegion())
	{
		m_pAI->GetBrain()->Set_TargetInContainmentRegion(true);
		return false;
	}







	TVector vTargetPos = m_pAI->GetBrain()->Get_TargetPosition();
	ICharacter* pTarget = rtti_cast<ICharacter>(TAITools::GetObject(m_pAI->GetBrain()->Get_TargetObject()));



	if (!pRegion)
	{
		m_pAI->GetBrain()->Set_TargetInContainmentRegion(true);
		return false;
	}


	// Test the middle of the body rather than the feet.

	vTargetPos += m_pAI->GetOrientationPlane().n * (m_pAI->m_pCharacter->GetPrimaryBoundRadius() * 0.5);




	bool bWasInRegion = m_pAI->GetBrain()->Get_TargetInContainmentRegion();

	bool bInRegion = pRegion->PointInRegion(vTargetPos, 6.0f);



	m_pAI->GetBrain()->Set_TargetInContainmentRegion(bInRegion);

	if (bWasInRegion != bInRegion)
	{
		m_pAI->GetBrain()->Set_SelectAction(true);
	}


	return false;
}







// Sends the AI back when it is outside its containment region and not on its way in, by giving it the task to
// use the region as a hint. A task that already leads to a hint inside the region is kept. Always returns
// false.
bool TAISensorTargetInContainmentRegion::UpdateContainment() // FUNCTION: SHH 0x10695590
{





	IContainmentRegion* pRegion = m_pAI->GetBrain()->Get_ContainmentRegion();
	if (pRegion)
	{


		TVector vPosition = m_pAI->GetPosition();

		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Task, 1.0f);
		factQuery.SetTaskType(TASK_UseHint, 1.0f);



		const TVector& vDest = m_pAI->GetBrain()->Get_DestPos();


		if (!pRegion->PointInRegion(vPosition, 6.0f) &&
			(m_pAI->GetBrain()->Get_NavStatus() == NAV_Unset || !pRegion->PointInRegion(vDest, 6.0f)))
		{




			TAIWMFact* pFactTask = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
			if (pFactTask)
			{

				IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(pFactTask->GetTargetObject(), false));
				if (pHint && pRegion->PointInRegion(pHint->GetHintUsePosition(m_pAI), 6.0f))
				{


					return false;
				}
				else
				{
					m_pAI->GetWorkingMemory()->ClearWMFact(pFactTask);
				}
			}





			pFactTask = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Task);
			pFactTask->SetTaskType(TASK_UseHint, 1.0f);
			pFactTask->SetFactFlags(0, 1.0f);
			pFactTask->SetTargetObject(pRegion->GetID(), 1.0f);
			m_pAI->GetBrain()->Set_SelectAction(true);
		}
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10695a20 ??_ETAISensorTargetInContainmentRegion@@UAEPAXI@Z
