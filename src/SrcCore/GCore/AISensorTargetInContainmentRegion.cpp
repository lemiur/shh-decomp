#include "AISensorTargetInContainmentRegion.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AITools.h"
#include "IContainmentRegion.h"
#include "GObjects/ICharacter.h"
#include "StdRTTI.h"



























TAISensorTargetInContainmentRegion::TAISensorTargetInContainmentRegion() // FUNCTION: SHH 0x10695210
{

}

TAISensorTargetInContainmentRegion::~TAISensorTargetInContainmentRegion() // FUNCTION: SHH 0x10695230
{

}










void TAISensorTargetInContainmentRegion::Load() // FUNCTION: SHH 0x10695250
{

}

void TAISensorTargetInContainmentRegion::Save() // FUNCTION: SHH 0x10695260
{

}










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










bool TAISensorTargetInContainmentRegion::UpdateContainment() // STUB: SHH 0x10695590
{





	// Recover the update calls and state transitions.
	return false;














































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10695a20 ??_ETAISensorTargetInContainmentRegion@@UAEPAXI@Z
