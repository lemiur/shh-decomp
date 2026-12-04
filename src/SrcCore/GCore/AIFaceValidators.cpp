#include "AIFaceValidators.h"
#include "GObjects/AI.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "GObjects/IInteractiveMesh.h"
#include "GObjects/TNavMeshOccupier.h"
































bool TAIFaceValidator_MustBeOnPoly::Validate(TAI* pAI, TNMFaceLocater faceLocator) // FUNCTION: SHH 0x105e3ad0
{
	if (!faceLocator.IsValid())
		return false;

	if (pAI->GetBrain()->Get_NavMeshFace() != faceLocator)
		return false;

	return true;


}









bool TAIFaceValidator_NotBlocked::ValidateSimple(TAI* pAI, const TNMFaceLocater& sharedFace, float fMinMass, bool bAllowIfCurrentFace) // STUB: SHH 0x105e3b50 // Resolve the compiled control flow around the face blocker list and collision mass checks.
{
	int iBlocker = 0;
	bool bBlocked = false;
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (bAllowIfCurrentFace && pAI->GetBrain()->Get_NavMeshFace() == sharedFace)
		return true;
	if (!TAIFaceValidator_NotDisabled::Validate(pAI, sharedFace, false))
		return false;
	TNMFace* pFace = pNavMesh->GetFace(sharedFace);
	enum { FACE_BLOCKER_MASK = 3, INTERACTIVE_MESH_FLAG = 0x4000 };
	if (pFace && (pFace->GetFaceFlags() & FACE_BLOCKER_MASK))
	{
		TNMFaceLocater face = sharedFace;
		for (;;)
		{
			IObject* pBlocker = pNavMesh->GetBlocker(face, (unsigned char)iBlocker);
			++iBlocker;
			if (!pBlocker)
				break;
			if (!(pBlocker->managerFlags & MANAGERFLAG_UNK100))
			{
				if (pBlocker->managerFlags & INTERACTIVE_MESH_FLAG)
				{
					IInteractiveMesh* pIMS = rtti_cast<IInteractiveMesh>(pBlocker);
					if (pIMS && pIMS->CanNPCCurrentlyUseIMS(pAI))
						continue;
				}
				if (fMinMass == 0.0f || TNavMeshOccupier::GetObjectMass(pBlocker) >= fMinMass)
				{
					bBlocked = true;
					break;
				}
			}
		}
	}
	if (bBlocked)
		return false;
	return true;




























}



bool TAIFaceValidator_NotBlocked::ValidateWithCollision(TAI* pAI, const TVector& vFrom, const TVector& vTo, const TNMFaceLocater& sharedFace, float fRadius, float fMinMass, bool bAllowIfCurrentFace) // STUB: SHH 0x105e3cb0
{




	// Requires the collision sweep and nav-mesh blocker checks.
	return false;








































}









bool TAIFaceValidator_NotDisabled::Validate(TAI* pAI, const TNMFaceLocater& face, bool bAllowIfCurrentFace) // FUNCTION: SHH 0x105e4360
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();



	if (bAllowIfCurrentFace && pAI->GetBrain()->Get_NavMeshFace() == face)

		return true;



	TNMFace* pFace = pNavMesh->GetFace(face);
	if (!pFace)
		return false;



	enum { FACE_DISABLED = 4 };
	if (pFace->GetFaceFlags() & FACE_DISABLED)
		return false;

	return true;


}









bool TAIFaceValidator_Safe::Validate(TAI* pAI, const TVector& vFrom, const TVector& vTo, float& fPenaltyCostMultiplier) // STUB: SHH 0x105e43e0
{




	// Requires the path danger and penalty calculations.
	return false;








































}










bool TAIFaceValidator_ValidForStraightPathing::Validate(TAI* pAI, const TNMFaceLocater& face, const TVector& vStart, const TVector& vEnd) // STUB: SHH 0x105e45c0
{




	// Requires the straight-path face attribute checks.
	return false;

























































}









bool TAIFaceValidator_ValidForPathing::Validate(TAI* pAI, const TNMFaceLocater& face, bool bIgnoreDisabled) // STUB: SHH 0x105e48e0
{




	// Requires the face-attribute and movement capability checks.
	return false;




































}
