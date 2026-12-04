#include "AIMovement.h"
#include "StdDynArray.hpp"
#include "GObjects/AI.h"
#include "GObjects/IObject.h"
#include "GObjects/GO.h"
#include "AIDatabase.h"




























































































TAIMovement::TAIMovement() : m_pAI(0), m_eState(MOVESTATE_Unset), m_bTrackNodePassing(false), m_bIsOverriden(false), m_bIsDestBypassed(false), m_bInvalidateMovement(false), m_bUsingSpline(false), m_fSpline_DotCompareForTBoost(0.0f), m_fSpline_TBoostBySampleFactor(0.0f), m_fSpline_SampleSizeInchesPerFoot(0.0f), m_fSpline_TanOffsetPerFootPerSecond(0.0f), m_fSpline_EndTangentLengthFraction(0.0f), m_fSpline_StartTangentLengthFraction(0.0f), m_fSpline_MaxTangentDistance(0.0f), m_fStuckTime(0.0f), m_nFramesAboveSplineMax(0) // FUNCTION: SHH 0x10696540
{

	m_vFaceDir.Zero();
	m_vDest.Zero();


	for (unsigned int i = 0; i < 4; ++i)
		m_aDirectionCache[i].Zero();

	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);

}

TAIMovement::~TAIMovement() // FUNCTION: SHH 0x10696800
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);

	DeleteMovementControllers();
}
































bool TAIMovement::Initialize(TAI* pAI) // FUNCTION: SHH 0x106969a0
{
	m_pAI = pAI;


	UpdateConstants();
	SetupControllers();
	return true;
}

void TAIMovement::Terminate() // FUNCTION: SHH 0x106969d0
{

}





















void TAIMovement::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10696b30
{
	UpdateConstants();
	SetupControllers();
}











































void TAIMovement::ClearMovement() // FUNCTION: SHH 0x10696c50
{
	m_vDest.Set(0.0f, 0.0f, 0.0f);
	m_eState = MOVESTATE_Unset;
	m_bTrackNodePassing = false;
	m_fPrevDelta = 0.0f;
	m_bInvalidateMovement = false;
	m_fStuckTime = 0.0f;
	m_bUsingSpline = false;
}









void TAIMovement::SetMovementDone() // FUNCTION: SHH 0x10696ce0
{
	ClearMovement();

	m_eState = MOVESTATE_Done;
	m_pAI->GetBrain()->Set_AdvancePath(true);
}









bool TAIMovement::IsAtDest(const TVector& vDest, float fUnitsThreshold) // FUNCTION: SHH 0x10696d20
{
	if (TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), vDest, fUnitsThreshold))
	{
		return true;
	}

	return false;
}

















































































































































































































































void TAIMovement::UpdateMovementStatus() // FUNCTION: SHH 0x10697660
{

}










































































































































































bool TAIMovement::FacePos(const TVector& vTargetPos) // FUNCTION: SHH 0x106983d0 // Compare the aligned direction temporary and call.
{


	TVector vDir = vTargetPos - m_pAI->GetPosition();



	return FaceDir(vDir);
}









bool TAIMovement::FaceDir(const TVector& vDir) // FUNCTION: SHH 0x10698410 // Compare the projection and normalization sequence.
{
	m_vFaceDir = vDir;
	m_pAI->GetOrientationPlane().ProjectVector(m_vFaceDir, m_vFaceDir);
	m_vFaceDir.Normalize();

	return true;
}









bool TAIMovement::FaceObject(unsigned int hObj) // FUNCTION: SHH 0x10698470 // Compare the aligned position local and failure branch.
{
	TVector vPos;


	if (GetObjectPosition(hObj, vPos))
	{
		return FacePos(vPos);
	}

	return false;
}


































bool TAIMovement::GetObjectPosition(unsigned int hObject, TVector& vPos) // FUNCTION: SHH 0x10698580 // Verify the lookup and inlined position copy.
{
	IObject* pObject = TGO::GetObject(hObject, false);
	if (pObject)
	{

		vPos = pObject->Mtx_GetPosition();
		return true;
	}

	return false;
}








bool TAIMovement::IsMoving() // FUNCTION: SHH 0x106985d0
{

	if (m_eState != MOVESTATE_Set || m_pAI->GetBrain()->Get_NavStatus() == NAV_Unset)
	{
		return false;
	}

	return true;
}



// FUNCTION: SHH 0x1069b000 ??0?$TArray@PAUTAIMovementControllerBase@@@@QAE@XZ
// FUNCTION: SHH 0x1069b080 ??1?$TArray@PAUTAIMovementControllerBase@@@@UAE@XZ
// FUNCTION: SHH 0x1069b170 ?Clear@?$TArray@PAUTAIMovementControllerBase@@@@QAEXXZ
// FUNCTION: SHH 0x1069b1f0 ?OnHeapSwitch@?$TArray@PAUTAIMovementControllerBase@@@@UAEXXZ
// FUNCTION: SHH 0x1069b230 ?OnHeapReset@?$TArray@PAUTAIMovementControllerBase@@@@UAEXXZ
// FUNCTION: SHH 0x1069b2f0 ?Add@?$TArray@PAUTAIMovementControllerBase@@@@QAEHABQAUTAIMovementControllerBase@@@Z
// FUNCTION: SHH 0x1069b450 ??_G?$TArray@PAUTAIMovementControllerBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1069b490 ?Expand@?$TArray@PAUTAIMovementControllerBase@@@@AAEXH@Z
// FUNCTION: SHH 0x1069b530 ?MoveToNewBuffer@?$TArray@PAUTAIMovementControllerBase@@@@AAEXXZ
// FUNCTION: SHH 0x1069b5e0 ?SetAllocLength@?$TArray@PAUTAIMovementControllerBase@@@@QAEXH@Z
// FUNCTION: SHH 0x1069b790 ?Allocate@?$TArray@PAUTAIMovementControllerBase@@@@CAPAPAUTAIMovementControllerBase@@H@Z
// FUNCTION: SHH 0x1069b7e0 ?Erase@?$TArray@PAUTAIMovementControllerBase@@@@QAEXPAPAUTAIMovementControllerBase@@0@Z

template TArray<TAIMovementControllerBase*>::TArray();
template TArray<TAIMovementControllerBase*>::~TArray();
template void TArray<TAIMovementControllerBase*>::Clear();
template void TArray<TAIMovementControllerBase*>::OnHeapSwitch();
template void TArray<TAIMovementControllerBase*>::OnHeapReset();
template int TArray<TAIMovementControllerBase*>::Add(TAIMovementControllerBase* const&);
template void TArray<TAIMovementControllerBase*>::Expand(int);
template void TArray<TAIMovementControllerBase*>::MoveToNewBuffer();
template void TArray<TAIMovementControllerBase*>::SetAllocLength(int);
template TAIMovementControllerBase** TArray<TAIMovementControllerBase*>::Allocate(int);
template void TArray<TAIMovementControllerBase*>::Erase(TAIMovementControllerBase**, TAIMovementControllerBase**);
// FUNCTION: SHH 0x1069ae50 ??_ETAIMovement@@UAEPAXI@Z
