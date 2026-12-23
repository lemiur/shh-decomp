#include "XMLHeader.h"
#include "AIMovement.h"
#include "StdDynArray.hpp"
#include "AI.h"
#include "GObjects/IObject.h"
#include "GObjects/GO.h"
#include "AIDatabase.h"
#include "IAIHint.h"
#include "TGCoreInterface.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include "StdMathLineSeg.h"
#include "ICharacter.h"
#include "AINavigationMgr_NavMesh.h"
const char* s_moveStateValues[] = { "Unset", "Set", "Done", 0 }; const char* s_faceTypeValues[] = { "None", "Object", "Dir", "Pos", 0 }; const char* s_moveToValues[] = { "None", "Object", "Pos", 0 }; const char* s_urgencyValues[] = {
	"Stopped",
	"None",
	"Fast Walk",
	"Jog",
	"Run",
	NULL
};











































































// Starts without a destination and registers to be told when the AI database is reloaded.
TAIMovement::TAIMovement() : m_pAI(0), m_eState(MOVESTATE_Unset), m_bTrackNodePassing(false), m_bIsOverriden(false), m_bIsDestBypassed(false), m_bInvalidateMovement(false), m_bUsingSpline(false), m_fSpline_DotCompareForTBoost(0.0f), m_fSpline_TBoostBySampleFactor(0.0f), m_fSpline_SampleSizeInchesPerFoot(0.0f), m_fSpline_TanOffsetPerFootPerSecond(0.0f), m_fSpline_EndTangentLengthFraction(0.0f), m_fSpline_StartTangentLengthFraction(0.0f), m_fSpline_MaxTangentDistance(0.0f), m_fStuckTime(0.0f), m_nFramesAboveSplineMax(0) // FUNCTION: SHH 0x10696540
{

	m_vFaceDir.Zero();
	m_vDest.Zero();


	for (unsigned int i = 0; i < 4; ++i)
		m_aDirectionCache[i].Zero();

	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);

}
// Stops listening for reloads of the AI database and deletes the movement controllers.
TAIMovement::~TAIMovement() // FUNCTION: SHH 0x10696800
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);

	DeleteMovementControllers();
}








// Deletes the movement controllers that run before and after the normal movement.
void TAIMovement::DeleteMovementControllers() // FUNCTION: SHH 0x10696890
{
	TAIMovementControllerBase** ppController;
	for (ppController = m_dPostControllers.Begin(); ppController != m_dPostControllers.End(); ++ppController)
	{
		delete *ppController;
	}
	for (ppController = m_dBypassControllers.Begin(); ppController != m_dBypassControllers.End(); ++ppController)
	{
		delete *ppController;
	}
	m_dPostControllers.Clear();
	m_dBypassControllers.Clear();
}








// Sets the AI to move, reads its movement settings and creates its movement controllers. Always returns true.
bool TAIMovement::Initialize(TAI* pAI) // FUNCTION: SHH 0x106969a0
{
	m_pAI = pAI;


	UpdateConstants();
	SetupControllers();
	return true;
}
// Does nothing: the destructor does the cleanup.
void TAIMovement::Terminate() // FUNCTION: SHH 0x106969d0
{

}








// Copies the settings for curved paths from the AI's attributes.
void TAIMovement::UpdateConstants() // FUNCTION: SHH 0x106969e0
{
	m_fSpline_DotCompareForTBoost = m_pAI->GetAttributes()->Get_SplineNav_DotCompareForTBoost();
	m_fSpline_TBoostBySampleFactor = m_pAI->GetAttributes()->Get_SplineNav_TBoostBySampleFactor();
	m_fSpline_SampleSizeInchesPerFoot = m_pAI->GetAttributes()->Get_SplineNav_SampleSizeInchesPerFoot();

	m_fSpline_TanOffsetPerFootPerSecond = m_pAI->GetAttributes()->Get_SplineGen_TanOffsetInchesPerFootPerSecond();
	m_fSpline_EndTangentLengthFraction = m_pAI->GetAttributes()->Get_SplineGen_EndTangentLengthFraction();
	m_fSpline_StartTangentLengthFraction = m_pAI->GetAttributes()->Get_SplineGen_StartTangentLengthFraction();
	m_fSpline_MaxTangentDistance = m_pAI->GetAttributes()->Get_SplineGen_MaxTanDistance();
}
// Reads the settings again and creates new movement controllers after the AI database has been reloaded.
void TAIMovement::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x10696b30
{
	UpdateConstants();
	SetupControllers();
}







// Starts moving to a position, along a curve if that is allowed here and in the AI's attributes. If the
// position differs from the current destination, the old movement is dropped first.
void TAIMovement::SetMovementDest(const TVector& vDest, bool bAllowSplines) // FUNCTION: SHH 0x10696b50
{
	if (vDest != m_vDest)
	{
		ClearMovement();
	}
	m_bInvalidateMovement = false;
	m_eState = MOVESTATE_Set;
	m_vDest = vDest;
	if (bAllowSplines && m_pAI->GetAttributes()->Get_Nav_UseSplines())
	{
		GenerateSpline();
		m_bUsingSpline = true;
	}
	else
	{
		m_bUsingSpline = false;
	}
}













// Forgets the destination and how long the AI has been stuck. The movement counts as unset until a new
// destination is given.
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








// Marks the destination as reached and asks for the next step of the path.
void TAIMovement::SetMovementDone() // FUNCTION: SHH 0x10696ce0
{
	ClearMovement();

	m_eState = MOVESTATE_Done;
	m_pAI->GetBrain()->Set_AdvancePath(true);
}








// Returns true if the AI is within fUnitsThreshold of a position. A small height difference does not count.
bool TAIMovement::IsAtDest(const TVector& vDest, float fUnitsThreshold) // FUNCTION: SHH 0x10696d20
{
	if (TAITools::DistanceWithinThreshold(m_pAI, m_pAI->GetPosition(), vDest, fUnitsThreshold))
	{
		return true;
	}

	return false;
}





// Works out which way the AI moves and faces in this frame. Bypass controllers run first and can replace the
// normal movement and the other controllers; post controllers run after it. When one has taken over, only a
// bypass controller with a higher weight can still act. Once the destination is no longer overridden, the AI
// looks for a new path.
void TAIMovement::CalculateMovement() // FUNCTION: SHH 0x10696d60
{
	if (TAITools::GetLastDelta() > m_pAI->GetAttributes()->Get_Nav_AllowSplineElapsedMax())
		++m_nFramesAboveSplineMax;
	else
		m_nFramesAboveSplineMax = 0;

	bool bBypassStandard = false;
	bool bBypassControllers = false;
	int nBypassWeight = 0;
	bool bOverriden = false;
	bool bBypassDestination = false;
	TAIMovementControllerBase** it;
	for (it = m_dBypassControllers.Begin(); it != m_dBypassControllers.End(); ++it)
	{
		TAIMovementControllerBase* pController = *it;
		if (pController)
		{
			if (bBypassControllers && pController->GetXmlData().m_nBypassWeight <= nBypassWeight)
			{
				pController->NotifyBypassed();
				continue;
			}
			unsigned int dwResult = pController->Evaluate(bBypassControllers);
			if (dwResult != CONTROLLERFLAG_None && dwResult != CONTROLLERFLAG_Pass)
			{
				bBypassControllers |= (dwResult & (CONTROLLERFLAG_BypassAll | CONTROLLERFLAG_BypassControllers)) > 0;
				bBypassStandard = (dwResult & (CONTROLLERFLAG_BypassAll | CONTROLLERFLAG_BypassStandard)) > 0;
				bOverriden = bBypassStandard || bBypassControllers;
				bBypassDestination |= bBypassStandard || ((dwResult & CONTROLLERFLAG_DestinationOverriden) > 0);
				if (bBypassControllers)
					nBypassWeight = pController->GetXmlData().m_nBypassWeight;
			}
		}
	}

	if (!bBypassStandard)
		ConductMovement();

	if (!bBypassControllers)
	{
		nBypassWeight = 0;
		for (TAIMovementControllerBase** ppController = m_dPostControllers.Begin(); ppController != m_dPostControllers.End(); ++ppController)
		{
			TAIMovementControllerBase* pController = *ppController;
			if (pController)
			{
				if (bBypassControllers && pController->GetXmlData().m_nBypassWeight <= nBypassWeight)
				{
					pController->NotifyBypassed();
					continue;
				}
				unsigned int dwResult = pController->Evaluate(bBypassControllers);
				if (dwResult != CONTROLLERFLAG_None && dwResult != CONTROLLERFLAG_Pass)
				{
					bBypassControllers |= (dwResult & (CONTROLLERFLAG_BypassAll | CONTROLLERFLAG_BypassControllers)) > 0;
					bOverriden = bBypassStandard || bBypassControllers;
					bBypassDestination |= (dwResult & CONTROLLERFLAG_DestinationOverriden) > 0;
					if (bBypassControllers)
						nBypassWeight = pController->GetXmlData().m_nBypassWeight;
				}
			}
			if (bBypassControllers)
				break;
		}
	}












































	m_bIsOverriden = bOverriden;
	if (m_bIsDestBypassed && !bBypassDestination)
		m_pAI->GetBrain()->Set_InvalidatePath(true);
	m_bIsDestBypassed = bBypassDestination;

	ConductFacing();

	if (m_pAI->GetBrain()->Get_MovementDir().IsNonZero())
	{
		for (unsigned int iFrame = 0; iFrame < 4; ++iFrame)
		{
			if (iFrame < 3)
			{
				m_aDirectionCache[iFrame] = m_aDirectionCache[iFrame + 1];
			}
			else
			{
				m_aDirectionCache[iFrame] = m_pAI->GetBrain()->Get_MovementDir();
			}




			ASSERT(m_aDirectionCache[ iFrame ].ValidNumbers());
		}
	}
}









// Returns the average of the AI's last four movement directions, as a vector of length 1.
void TAIMovement::CalculateDirectionAverage(TVector& vDir) // FUNCTION: SHH 0x10697240
{
	TVector vAvg(TVector::ZERO);
	for (unsigned int i = 0; i < 4; ++i)
	{
		vAvg += m_aDirectionCache[i];
	}
	vDir = vAvg.Normal();
}







// Sets the movement direction toward the destination. Returns false if there is nowhere to go, or if the
// destination is within 24 units along the ground but too far above or below. An AI that has hardly moved for 2
// seconds drops the movement and looks for a new path.
bool TAIMovement::ConductMovement() // FUNCTION: SHH 0x106972e0
{
	m_pAI->GetBrain()->Set_MovementDir(TVector(0.0f, 0.0f, 0.0f));

	if (IsMoving())
	{
		const TVector& vDest = m_vDest;
		TVector vProjDest = vDest;
		m_pAI->GetOrientationPlane().ProjectPoint(vProjDest);
		float fVertDisregardSq = m_pAI->GetAttributes()->Get_VerticalDisregardDistance();
		fVertDisregardSq *= fVertDisregardSq;
		float fMaxDistSq = 576.0f;
		if ((vProjDest - m_pAI->GetPosition()).LengthSquared() < fMaxDistSq)
		{
			if (((vDest - m_pAI->GetPosition()) * TVector(m_pAI->GetOrientationPlane().n)).LengthSquared() > fVertDisregardSq)
				return false;
		}
	}

	if (!IsBypassed() && !IsMoving())
		return false;
	else
	{
		if (m_bUsingSpline && m_nFramesAboveSplineMax < 10)
			CalculateStickInput_Spline();
		else
			CalculateStickInput_Standard();
	}

	if (!IsBypassed())
	{
		if (m_pAI->GetCharacter()->GetAverageVelocity().Length() < 1.0f)
		{
			m_fStuckTime += TAITools::GetLastDelta();
			if (m_fStuckTime > 2.0)
			{
				ClearMovement();
				m_pAI->GetBrain()->Set_InvalidatePath(true);
			}
		}
		else
		{
			m_fStuckTime = 0.0f;
		}
	}
	return true;
}


















// Does nothing.
void TAIMovement::UpdateMovementStatus() // FUNCTION: SHH 0x10697660
{

}































// Moves the AI in a straight line toward its destination.
void TAIMovement::CalculateStickInput_Standard() // FUNCTION: SHH 0x10697670
{
	const TVector& vDest = m_vDest;
	TVector vAbsoluteDir = vDest - m_pAI->GetPosition();
	m_pAI->GetOrientationPlane().ProjectVector(vAbsoluteDir, vAbsoluteDir);
	vAbsoluteDir.Normalize();
	ASSERTMSG(vAbsoluteDir.ValidNumbers(), "Invalid stick input.");
	m_pAI->GetBrain()->Set_MovementDir(vAbsoluteDir);
}








// Moves the AI along its curve by aiming at a point a little ahead of it. If the AI is not facing that way, the
// point is moved further ahead. The movement ends once the AI is up to 10 percent further from the start than
// the end point is.
void TAIMovement::CalculateStickInput_Spline() // FUNCTION: SHH 0x106977a0
{



	float fSplineLength = (m_movementSpline.GetEndPoint() - m_movementSpline.GetStartPoint()).Length();
	float fSplineLengthSq = fSplineLength * fSplineLength; // never read (R36): the original computes it and keeps the dead store





	float fDistFromStart = (m_movementSpline.GetStartPoint() - m_pAI->GetPosition()).Length();

	float fDistToEndSq = (m_movementSpline.GetEndPoint() - m_pAI->GetPosition()).LengthSquared(); // never read (R36)
	float fT = fDistFromStart / fSplineLength;








	if (fT > 1.0f && MAbs(1.0f - fT) < 0.1f)
	{


		SetMovementDone();

		return;
	}
	TVector vProjStart = m_movementSpline.GetStartPoint();
	TVector vProjEnd = m_movementSpline.GetEndPoint();
	TVector vProjTan1 = m_movementSpline.GetFirstTangentPoint();
	TVector vProjTan2 = m_movementSpline.GetSecondTangentPoint();
	m_pAI->GetOrientationPlane().ProjectPoint(vProjStart);
	m_pAI->GetOrientationPlane().ProjectPoint(vProjEnd);
	m_pAI->GetOrientationPlane().ProjectPoint(vProjTan1);
	m_pAI->GetOrientationPlane().ProjectPoint(vProjTan2);
	TBezierCurve projectedCurve(vProjStart, vProjEnd, vProjTan1, vProjTan2);


	float fClosestT = projectedCurve.GetClosestT(m_pAI->GetPosition(), 0, 0, fT, 50);
	float fSplineLengthFeet = fSplineLength / 12.0f;
	float fFrames = TAITools::GetLastDelta() / 0.01666667f; // never read (R36)
	float fTStep = m_fSpline_SampleSizeInchesPerFoot / fSplineLengthFeet;
	float fNextT = MMin(fClosestT + fTStep, 1.0f);

	TVector vMoveDir;
	TVector vWorldPosDest;
	if (fClosestT == 0.0f && fT > 1.0f)
	{
		vMoveDir = m_vDest - m_pAI->GetPosition();
		m_pAI->GetOrientationPlane().ProjectVector(vMoveDir, vMoveDir);
		vMoveDir.Normalize();
	}
	else
	{
		projectedCurve.GetPointAtT(fNextT, vWorldPosDest);
		vMoveDir = vWorldPosDest - m_pAI->GetPosition();
		m_pAI->GetOrientationPlane().ProjectVector(vMoveDir, vMoveDir);
		vMoveDir.Normalize();

		if ((m_pAI->m_pCharacter->Mtx_GetWorld().rz ^ vMoveDir) < m_fSpline_DotCompareForTBoost)
		{
			fNextT = MMin(fNextT + fTStep * m_fSpline_TBoostBySampleFactor, 1.0f);
			projectedCurve.GetPointAtT(fNextT, vWorldPosDest);
			vMoveDir = vWorldPosDest - m_pAI->GetPosition();
			m_pAI->GetOrientationPlane().ProjectVector(vMoveDir, vMoveDir);
			vMoveDir.Normalize();
		}
	}



	ASSERTMSG(vMoveDir.ValidNumbers(), "Invalid stick input.");
	m_pAI->GetBrain()->Set_MovementDir(vMoveDir);
}








// Sets the direction that the AI should face: a direction, a position, an object or the facing of a hint.
// Returns false if the AI has nothing to face.
bool TAIMovement::ConductFacing() // FUNCTION: SHH 0x106982b0
{
	m_vFaceDir.Zero();
	switch (m_pAI->GetBrain()->Get_FaceType())
	{
	case FACETYPE_Dir:
		FaceDir(m_pAI->GetBrain()->Get_FaceDir());
		break;
	case FACETYPE_Pos:
		FacePos(m_pAI->GetBrain()->Get_FacePos());
		break;
	case FACETYPE_Object:
		FaceObject(m_pAI->GetBrain()->Get_FaceObject());
		break;
	case FACETYPE_HintFacing:
		FaceHintFacing(m_pAI->GetBrain()->Get_FaceObject());
		break;
	case FACETYPE_None:
		return false;
	}
	return true;
}






// Turns the AI toward a position. Always returns true.
bool TAIMovement::FacePos(const TVector& vTargetPos) // FUNCTION: SHH 0x106983d0 // Compare the aligned direction temporary and call.
{


	TVector vDir = vTargetPos - m_pAI->GetPosition();



	return FaceDir(vDir);
}








// Turns the AI toward a direction, flattened onto its ground plane. Always returns true.
bool TAIMovement::FaceDir(const TVector& vDir) // FUNCTION: SHH 0x10698410 // Compare the projection and normalization sequence.
{
	m_vFaceDir = vDir;
	m_pAI->GetOrientationPlane().ProjectVector(m_vFaceDir, m_vFaceDir);
	m_vFaceDir.Normalize();

	return true;
}








// Turns the AI toward an object. Returns false if the object does not exist.
bool TAIMovement::FaceObject(unsigned int hObj) // FUNCTION: SHH 0x10698470 // Compare the aligned position local and failure branch.
{
	TVector vPos;


	if (GetObjectPosition(hObj, vPos))
	{
		return FacePos(vPos);
	}

	return false;
}








// Turns the AI in the direction that a hint faces. Always returns false, even if it worked.
bool TAIMovement::FaceHintFacing(unsigned int hHint) // FUNCTION: SHH 0x106984b0
{
	IAIHint* pHint = (IAIHint*)TGO::GetObject(hHint, false);
	if (pHint)
	{
		TVector vPos = m_pAI->GetPosition();
		TVector vTarget = vPos + (pHint->Facing() * 12.0f);
		FaceDir((vTarget - vPos).Normal());
	}
	return false;
}













// Looks up the position of an object by its ID. Returns false, and leaves vPos alone, if there is no such
// object.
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






// Returns true if the AI has a destination and its navigation status is not unset. A failed or completed
// navigation counts too.
bool TAIMovement::IsMoving() // FUNCTION: SHH 0x106985d0
{

	if (m_eState != MOVESTATE_Set || m_pAI->GetBrain()->Get_NavStatus() == NAV_Unset)
	{
		return false;
	}

	return true;
}

























// Builds the curve from the AI to its destination. It starts in the direction in which the AI has been moving
// and, if the path goes on, ends heading for the next path node. Faster movement makes wider curves. A control
// point that would leave its nav mesh face is usually pulled back to the edge.
void TAIMovement::GenerateSpline() // FUNCTION: SHH 0x10698610
{












	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TTimerManager::PushTimer(__FILE__, __LINE__, "_UpdateNavSpline");





	const TVector& vStart = m_pAI->GetPosition();






	const TVector& vEnd = m_vDest;







	TNMFaceLocater currentFace;
	TNMEdge* pCurrentEdge = 0;

	TNMEdge* pEndEdge = 0;
	const TAIPath& path = m_pAI->GetNavigation()->GetCurrentPath();
	int iPrevStep = path.currentStepIndex - 1;
	int iPrevNode = m_pAI->GetNavigation()->GetPreviousNodeIndex();
	TVector vPathStart;

	if (iPrevNode > 0 && iPrevNode < path.GetLength() - 1)
	{
		vPathStart = path.dPathNodes[iPrevNode + 1].vUsePos;
		TNM_PathNode* pNode1 = path.dPathNodes.At(iPrevNode).pPathNode;
		TNM_PathNode* pNode2 = path.dPathNodes.At(iPrevNode + 1).pPathNode;
		currentFace = GetSharedFace(pNode1, pNode2);
		pCurrentEdge = pNavMesh->GetEdge(pNode1->m_data);
	}
	else
	{
		vPathStart = m_pAI->GetPosition();
		currentFace = m_pAI->GetBrain()->Get_NavMeshFace();
	}
	TVector vToDest = vEnd - vStart;
	float fDist = vToDest.Length();
	float fSpeed = m_pAI->GetCharacter()->GetAverageVelocity().Length();

	float fTanLength = m_fSpline_TanOffsetPerFootPerSecond * fSpeed / 12.0f;

	float fTan1Length = MMin(fTanLength + fDist * m_fSpline_StartTangentLengthFraction, MMin(m_fSpline_MaxTangentDistance, fDist));
	float fTan2Length = MMin(fTanLength + fDist * m_fSpline_EndTangentLengthFraction, MMin(m_fSpline_MaxTangentDistance, fDist));





	const TVector& vFacing = m_pAI->m_pCharacter->Mtx_GetWorld().rz;
	TVector vIntersect;
	TVector vMoveDirAvg;
	m_pAI->GetMovement()->CalculateDirectionAverage(vMoveDirAvg);
	m_pAI->GetOrientationPlane().ProjectVector(vMoveDirAvg, vMoveDirAvg);



	ASSERTMSG(vMoveDirAvg.ValidNumbers(), "Invalid movement.");
	TVector vTan1;
	if (vMoveDirAvg.IsZero())
	{
		vTan1 = vStart;
		ASSERTMSG(vTan1.ValidNumbers(), "Invalid tangent point (1b).");
	}
	else
	{
		vTan1 = vStart + vMoveDirAvg * fTan1Length;

		if (currentFace.IsValid() && FaceUtils_IntersectFaceEdges(vTan1, vStart, currentFace, pCurrentEdge, vIntersect))
		{
			m_pAI->GetOrientationPlane().ProjectPoint(vIntersect);
			vTan1 = vIntersect;
		}








		ASSERTMSG(vTan1.ValidNumbers(), "Invalid tangent point (1c).");
	}








	TVector vTan2;

	if (m_pAI->GetBrain()->Get_NavMode() == NAVMODE_Direct)
	{
		vTan2 = vEnd;
	}
	else if (path.dPathNodes.Length() > 2 && iPrevStep < path.dPathNodes.Length() - 2)
	{






		vTan2 = vEnd + (vEnd - path.dPathNodes[iPrevStep + 2].vUsePos).Normal() * fTan2Length;




		if (iPrevStep >= 0)
		{
			const TAIPathNode& node1 = path.dPathNodes.At(iPrevStep);
			const TAIPathNode& node2 = path.dPathNodes.At(iPrevStep + 1);



			TNMFaceLocater endFace = GetSharedFace(node1.pPathNode, node2.pPathNode);



			TNMEdge* pEdge = pNavMesh->GetEdge(node2.pPathNode->m_data);
			if (FaceUtils_IntersectFaceEdges(vTan2, vEnd, endFace, pEdge, vIntersect))
			{
				m_pAI->GetOrientationPlane().ProjectPoint(vIntersect);
				vTan2 = vIntersect;
			}
		}
	}
	else
	{
		vTan2 = vEnd;
	}


	ASSERTMSG(vTan2.ValidNumbers(), "Invalid tangent point (2).");
	m_movementSpline.Initialize(vStart, vEnd, vTan1, vTan2);

	TTimerManager::PopTimer(__FILE__, __LINE__);
}









// Finds where a line crosses an edge of a nav mesh face, not counting pIgnoreEdge. Returns false if it crosses
// none; otherwise vIntersectPos is the crossing point.
bool TAIMovement::FaceUtils_IntersectFaceEdges(const TVector& vStart, const TVector& vEnd, TNMFaceLocater face, TNMEdge* pIgnoreEdge, TVector& vIntersectPos) // FUNCTION: SHH 0x106994d0
{
	if (!face.IsValid())
		return false;

	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMArea* pArea = pNavMesh->GetArea(face);
	TNMFace* pFace = pNavMesh->GetFace(face);

	TVector vProjStart = vStart;
	TVector vProjEnd = vEnd;

	unsigned int aVertIdxs[3];
	pArea->GetUniqueFaceVerts(face.m_face, aVertIdxs);

	TPlane facePlane(pArea->m_VertList[aVertIdxs[0]], pArea->m_VertList[aVertIdxs[1]], pArea->m_VertList[aVertIdxs[2]]);

	facePlane.ProjectPoint(vProjStart);
	facePlane.ProjectPoint(vProjEnd);

	TLineSegment lineSeg(vProjStart, vProjEnd);

	for (unsigned int i = 0; i < 3; ++i)
	{
		unsigned short edgeIdx = pFace->GetEdgeIdx(i);
		TNMEdge* pEdge = pArea->GetEdge(edgeIdx);
		if (pEdge == pIgnoreEdge)
			continue;

		TLineSegment segEdge(pArea->m_VertList[pEdge->m_nV[0]], pArea->m_VertList[pEdge->m_nV[1]]);
		if (lineSeg.Intersect(segEdge, vIntersectPos))
			return true;
	}

	return false;
}






















// Returns the nav mesh face that the edges of two path nodes have in common, or an invalid face if there is
// none.
TNMFaceLocater TAIMovement::GetSharedFace(TNM_PathNode* pNode1, TNM_PathNode* pNode2) // FUNCTION: SHH 0x10699810
{
	ASSERT(pNode1);
	ASSERT(pNode2);
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMEdge* pEdgeA = pNavMesh->GetEdge(pNode1->m_data);
	TNMEdge* pEdgeB = pNavMesh->GetEdge(pNode2->m_data);
	TNMFaceLocater EdgeAFace1 = pEdgeA->GetAreaFace1();
	TNMFaceLocater EdgeAFace2 = pEdgeA->GetAreaFace2();
	TNMFaceLocater EdgeBFace1 = pEdgeB->GetAreaFace1();
	TNMFaceLocater EdgeBFace2 = pEdgeB->GetAreaFace2();
	TNMFaceLocater result;
	if (EdgeAFace1 == EdgeBFace1 && EdgeAFace1.IsValid() && EdgeBFace1.IsValid()) result = EdgeAFace1;
	else if (EdgeAFace1 == EdgeBFace2 && EdgeAFace1.IsValid() && EdgeBFace2.IsValid()) result = EdgeAFace1;
	else if (EdgeAFace2 == EdgeBFace1 && EdgeAFace2.IsValid() && EdgeBFace1.IsValid()) result = EdgeAFace2;
	else if (EdgeAFace2 == EdgeBFace2 && EdgeAFace2.IsValid() && EdgeBFace2.IsValid()) result = EdgeAFace2;
	return result;
}
// Creates the movement controllers listed in the AI's attributes, in place of the old ones.
void TAIMovement::SetupControllers() // FUNCTION: SHH 0x10699ae0
{
	DeleteMovementControllers();
	const TMovementControllerEntry* pEntry;
	const TArray<TMovementControllerEntry>& dEntries = m_pAI->GetAttributes()->Get_MovementControllers().m_dEntries;
	for (pEntry = dEntries.Begin(); pEntry != dEntries.End(); ++pEntry)
	{
		const TMovementControllerEntry& entry = *pEntry;
		TAIMovementControllerBase* pController = TGCoreInterface::GetGCoreInterface()->AI_AllocateMovementController(entry.m_eController);
		if (pController)
		{
			switch (entry.m_eBehavior)
			{
			case CONTROLLERBEHAVIOR_Post:
				if (pController->Initialize(m_pAI, entry, this))
				{
					m_dPostControllers.Add(pController);
				}
				break;
			case CONTROLLERBEHAVIOR_Bypass:
				if (pController->Initialize(m_pAI, entry, this))
				{
					m_dBypassControllers.Add(pController);
				}
				break;
			default:
				delete pController;
				break;
			}
		}
	}
}























// Returns the AI's movement controller of this type, or NULL if it does not have one.
TAIMovementControllerBase* TAIMovement::GetMovementController(EAIMovementController eController) // FUNCTION: SHH 0x10699c30
{
	TAIMovementControllerBase* pController = 0;
	TAIMovementControllerBase** ppIter;
	for (ppIter = m_dBypassControllers.Begin(); ppIter != m_dBypassControllers.End(); ++ppIter)
	{
		pController = *ppIter;
		if (pController && pController->m_eController == eController)
			return pController;
	}
	for (ppIter = m_dPostControllers.Begin(); ppIter != m_dPostControllers.End(); ++ppIter)
	{
		pController = *ppIter;
		if (pController && pController->m_eController == eController)
			return pController;
	}
	return 0;
}















// Lets every movement controller draw its debug shapes.
void TAIMovement::RenderDebug(TAI* pAI) const // FUNCTION: SHH 0x10699d10
{
	TAIMovementControllerBase* pController = 0;
	TAIMovementControllerBase* const* ppIter;
	for (ppIter = m_dBypassControllers.Begin(); ppIter != m_dBypassControllers.End(); ++ppIter)
	{
		pController = *ppIter;
		if (pController)
			pController->RenderDebug(pAI);
	}
	for (ppIter = m_dPostControllers.Begin(); ppIter != m_dPostControllers.End(); ++ppIter)
	{
		pController = *ppIter;
		if (pController)
			pController->RenderDebug(pAI);
	}
}











// Adds to the debug display whether controllers override the movement or its destination, and the text of every
// controller.
void TAIMovement::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x10699df0
{
	text.Add(TString("Controller is Running: %s", IsOverriden() ? "Yes" : "No"));
	text.Add(TString("Destination is Bypassed: %s", IsBypassed() ? "Yes" : "No"));
	TAIMovementControllerBase* pController = 0;
	TAIMovementControllerBase* const* ppIter;
	for (ppIter = m_dBypassControllers.Begin(); ppIter != m_dBypassControllers.End(); ++ppIter)
	{
		pController = *ppIter;
		if (pController)
			pController->DebugText(text, pAI);
	}
	for (ppIter = m_dPostControllers.Begin(); ppIter != m_dPostControllers.End(); ++ppIter)
	{
		pController = *ppIter;
		if (pController)
			pController->DebugText(text, pAI);
	}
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












// FUNCTION: SHH 0x1069ae50 ??_ETAIMovement@@UAEPAXI@Z
